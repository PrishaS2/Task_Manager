#include "UserStorage.hpp"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>

#include "JsonSerialization.hpp"

using nlohmann::json;

namespace {

bool has_category(const Folder& folder, const std::string& name) {
    const auto& names = folder.get_category_names();
    return std::find(names.begin(), names.end(), name) != names.end();
}

void update_task_ranks(Dashboard& dashboard) {
    assign_ranks(dashboard.get_tasks());
}

} // namespace

UserStorage::UserStorage(const std::string& directory)
    : data_directory(directory),
      accounts((std::filesystem::path(directory) / "accounts.dat").string()) {}

std::string UserStorage::dashboard_path(const std::string& email) const {
    std::ostringstream sanitized;
    sanitized << std::uppercase << std::hex;
    for (unsigned char ch : email) {
        if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
            (ch >= '0' && ch <= '9')) {
            sanitized << static_cast<char>(ch);
        } else {
            sanitized << '_' << std::setw(2) << std::setfill('0')
                      << static_cast<unsigned int>(ch);
        }
    }
    return (std::filesystem::path(data_directory) /
            ("data_" + sanitized.str() + ".json")).string();
}

bool UserStorage::load_dashboard(const std::string& email, Dashboard& dashboard,
                                std::string& error) const {
    const std::string path = dashboard_path(email);
    if (!std::filesystem::exists(path)) {
        return true;
    }

    std::ifstream input(path);
    if (!input.is_open()) {
        error = "Could not open dashboard data file.";
        return false;
    }

    json contents;
    try {
        input >> contents;
        dashboard = contents.get<Dashboard>();
    } catch (const json::exception& exception) {
        error = std::string("Could not read dashboard data: ") + exception.what();
        return false;
    }
    return true;
}

bool UserStorage::save_dashboard(const std::string& email, const Dashboard& dashboard,
                                 std::string& error) const {
    const std::string path = dashboard_path(email);
    const std::string temporary_path = path + ".tmp";
    std::ofstream output(temporary_path, std::ios::trunc);
    if (!output.is_open()) {
        error = "Could not open dashboard data file for writing.";
        return false;
    }

    try {
        output << json(dashboard).dump(2) << '\n';
    } catch (const json::exception& exception) {
        error = std::string("Could not serialize dashboard data: ") + exception.what();
        output.close();
        std::error_code ignored;
        std::filesystem::remove(temporary_path, ignored);
        return false;
    }

    output.flush();
    if (!output.good()) {
        error = "Could not write dashboard data file.";
        output.close();
        std::error_code ignored;
        std::filesystem::remove(temporary_path, ignored);
        return false;
    }
    output.close();

    std::error_code rename_error;
    std::filesystem::rename(temporary_path, path, rename_error);
    if (rename_error) {
        error = "Could not replace dashboard data file: " + rename_error.message();
        std::error_code ignored;
        std::filesystem::remove(temporary_path, ignored);
        return false;
    }
    return true;
}

bool UserStorage::persist_or_restore(const std::string& email, Dashboard& dashboard,
                                     const Dashboard& original,
                                     std::string& error) const {
    if (save_dashboard(email, dashboard, error)) {
        return true;
    }
    dashboard = original;
    return false;
}

Dashboard* UserStorage::find_dashboard(const std::string& email, std::string& error) {
    auto it = dashboards.find(email);
    if (it == dashboards.end()) {
        error = "Log in before accessing the dashboard.";
        return nullptr;
    }
    return &it->second;
}

bool UserStorage::register_user(const std::string& name, const std::string& email,
                                const std::string& password, std::string& error) {
    std::lock_guard<std::mutex> lock(mutex);
    if (!Account::is_valid_email(email)) {
        error = "Enter a valid email address.";
        return false;
    }
    if (password.empty()) {
        error = "Password cannot be empty.";
        return false;
    }
    if (!accounts.add_account(name, email, password, &error)) {
        return false;
    }
    return true;
}

bool UserStorage::login_user(const std::string& email, const std::string& password,
                             std::string& error) {
    std::lock_guard<std::mutex> lock(mutex);
    if (!accounts.login(email, password)) {
        error = "Invalid email or password.";
        return false;
    }

    Dashboard dashboard;
    if (!load_dashboard(email, dashboard, error)) {
        return false;
    }
    if (dashboard.get_title().empty()) {
        dashboard.set_title(accounts.get_name() + "'s Planner");
        dashboard.set_subtitle(email);
    }
    if (dashboard.get_folders().empty()) {
        dashboard.add_folder("School");
        dashboard.add_folder("Personal");
    }
    dashboards[email] = dashboard;
    if (!save_dashboard(email, dashboards[email], error)) {
        dashboards.erase(email);
        return false;
    }
    return true;
}

bool UserStorage::get_dashboard(const std::string& email, json& result,
                                std::string& error) {
    std::lock_guard<std::mutex> lock(mutex);
    Dashboard* dashboard = find_dashboard(email, error);
    if (dashboard == nullptr) {
        return false;
    }

    std::vector<Task> tasks = dashboard->get_tasks();
    assign_ranks(tasks);
    std::vector<Task> sorted = tasks_due_sorted(tasks);
    for (const Task& task : tasks) {
        if (!task.get_duedate_obj().has_duedate()) {
            sorted.push_back(task);
        }
    }

    result = *dashboard;
    result["tasks"] = sorted;
    return true;
}

bool UserStorage::add_task(const std::string& email, const Task& task,
                           std::string& error) {
    std::lock_guard<std::mutex> lock(mutex);
    Dashboard* dashboard = find_dashboard(email, error);
    if (dashboard == nullptr) {
        return false;
    }
    Dashboard original = *dashboard;
    if (!task.get_folder_name().empty()) {
        auto& folders = dashboard->get_folders();
        auto folder = std::find_if(folders.begin(), folders.end(), [&](const Folder& item) {
            return item.get_name() == task.get_folder_name();
        });
        if (folder == folders.end()) {
            error = "The selected folder does not exist.";
            return false;
        }
        if (!task.get_category_name().empty() &&
            !has_category(*folder, task.get_category_name())) {
            error = "The selected category does not exist in that folder.";
            return false;
        }
        if (!task.get_category_name().empty()) {
            folder->add_task_to_category(task.get_category_name());
        }
    } else if (!task.get_category_name().empty()) {
        error = "A folder is required when assigning a category.";
        return false;
    }

    dashboard->add_task(task);
    update_task_ranks(*dashboard);
    return persist_or_restore(email, *dashboard, original, error);
}

bool UserStorage::add_subtask(const std::string& email,
                              const std::string& parent_topic,
                              const std::string& subtask_topic,
                              std::string& error) {
    std::lock_guard<std::mutex> lock(mutex);
    Dashboard* dashboard = find_dashboard(email, error);
    if (dashboard == nullptr) {
        return false;
    }
    Dashboard original = *dashboard;
    auto& tasks = dashboard->get_tasks();
    auto parent = std::find_if(tasks.begin(), tasks.end(), [&](const Task& task) {
        return task.get_topic() == parent_topic;
    });
    if (parent == tasks.end()) {
        error = "The parent task does not exist.";
        return false;
    }
    if (subtask_topic.empty()) {
        error = "Subtask topic cannot be empty.";
        return false;
    }
    parent->add_subtask(Task(subtask_topic));
    return persist_or_restore(email, *dashboard, original, error);
}

bool UserStorage::set_task_note(const std::string& email, const std::string& topic,
                                const std::string& note, std::string& error) {
    std::lock_guard<std::mutex> lock(mutex);
    Dashboard* dashboard = find_dashboard(email, error);
    if (dashboard == nullptr) {
        return false;
    }
    Dashboard original = *dashboard;
    auto& tasks = dashboard->get_tasks();
    auto task = std::find_if(tasks.begin(), tasks.end(), [&](const Task& item) {
        return item.get_topic() == topic;
    });
    if (task == tasks.end()) {
        error = "The task does not exist.";
        return false;
    }
    if (note.empty()) {
        task->drop_note();
    } else {
        task->add_note(note);
    }
    return persist_or_restore(email, *dashboard, original, error);
}

bool UserStorage::remove_task(const std::string& email, const std::string& topic,
                              std::string& error) {
    std::lock_guard<std::mutex> lock(mutex);
    Dashboard* dashboard = find_dashboard(email, error);
    if (dashboard == nullptr) {
        return false;
    }
    Dashboard original = *dashboard;
    auto& tasks = dashboard->get_tasks();
    auto task = std::find_if(tasks.begin(), tasks.end(), [&](const Task& item) {
        return item.get_topic() == topic;
    });
    if (task == tasks.end()) {
        error = "The task does not exist.";
        return false;
    }
    if (!task->get_folder_name().empty() && !task->get_category_name().empty()) {
        for (Folder& folder : dashboard->get_folders()) {
            if (folder.get_name() == task->get_folder_name() &&
                has_category(folder, task->get_category_name())) {
                folder.add_task_to_category(task->get_category_name(), -1);
                break;
            }
        }
    }
    tasks.erase(task);
    update_task_ranks(*dashboard);
    return persist_or_restore(email, *dashboard, original, error);
}

bool UserStorage::add_folder(const std::string& email, const std::string& name,
                             std::string& error) {
    std::lock_guard<std::mutex> lock(mutex);
    Dashboard* dashboard = find_dashboard(email, error);
    if (dashboard == nullptr) {
        return false;
    }
    Dashboard original = *dashboard;
    if (name.empty()) {
        error = "Folder name cannot be empty.";
        return false;
    }
    for (const Folder& folder : dashboard->get_folders()) {
        if (folder.get_name() == name) {
            error = "A folder with that name already exists.";
            return false;
        }
    }
    dashboard->add_folder(name);
    return persist_or_restore(email, *dashboard, original, error);
}

bool UserStorage::remove_folder(const std::string& email, const std::string& name,
                                std::string& error) {
    std::lock_guard<std::mutex> lock(mutex);
    Dashboard* dashboard = find_dashboard(email, error);
    if (dashboard == nullptr) {
        return false;
    }
    Dashboard original = *dashboard;
    auto& folders = dashboard->get_folders();
    auto folder = std::find_if(folders.begin(), folders.end(), [&](const Folder& item) {
        return item.get_name() == name;
    });
    if (folder == folders.end()) {
        error = "The folder does not exist.";
        return false;
    }
    dashboard->remove_folder(name);
    update_task_ranks(*dashboard);
    return persist_or_restore(email, *dashboard, original, error);
}

bool UserStorage::add_category(const std::string& email,
                               const std::string& folder_name,
                               const std::string& category_name,
                               const std::string& color, std::string& error) {
    std::lock_guard<std::mutex> lock(mutex);
    Dashboard* dashboard = find_dashboard(email, error);
    if (dashboard == nullptr) {
        return false;
    }
    Dashboard original = *dashboard;
    auto& folders = dashboard->get_folders();
    auto folder = std::find_if(folders.begin(), folders.end(), [&](const Folder& item) {
        return item.get_name() == folder_name;
    });
    if (folder == folders.end()) {
        error = "The folder does not exist.";
        return false;
    }
    if (category_name.empty()) {
        error = "Category name cannot be empty.";
        return false;
    }
    if (has_category(*folder, category_name)) {
        error = "A category with that name already exists in this folder.";
        return false;
    }
    folder->add_category(category_name, 0, color.empty() ? "#6c8cff" : color);
    return persist_or_restore(email, *dashboard, original, error);
}

bool UserStorage::remove_category(const std::string& email,
                                  const std::string& folder_name,
                                  const std::string& category_name,
                                  std::string& error) {
    std::lock_guard<std::mutex> lock(mutex);
    Dashboard* dashboard = find_dashboard(email, error);
    if (dashboard == nullptr) {
        return false;
    }
    Dashboard original = *dashboard;
    auto& folders = dashboard->get_folders();
    auto folder = std::find_if(folders.begin(), folders.end(), [&](const Folder& item) {
        return item.get_name() == folder_name;
    });
    if (folder == folders.end() || !has_category(*folder, category_name)) {
        error = "The folder or category does not exist.";
        return false;
    }
    folder->drop_category(category_name);
    for (Task& task : dashboard->get_tasks()) {
        if (task.get_folder_name() == folder_name &&
            task.get_category_name() == category_name) {
            task.set_category_name("");
        }
    }
    return persist_or_restore(email, *dashboard, original, error);
}
