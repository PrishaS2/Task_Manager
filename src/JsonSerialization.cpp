#include "JsonSerialization.hpp"

using nlohmann::json;

void to_json(json& json, const DueDate& due_date) {
    json = due_date.get_duedate();
}

void from_json(const json& json, DueDate& due_date) {
    due_date.add_duedate(json.get<int>());
}

void to_json(json& json, const Time& time) {
    json = {
        {"rank", time.get_rank()},
        {"duration_minutes", time.get_duration()}
    };
}

void from_json(const json& json, Time& time) {
    time = Time(json.value("rank", 0), json.value("duration_minutes", 0));
}

void to_json(json& json, const Task& task) {
    json = {
        {"topic", task.get_topic()},
        {"note", task.get_note()},
        {"folder_name", task.get_folder_name()},
        {"category_name", task.get_category_name()},
        {"sub_tasks", task.get_subtasks()},
        {"due_date", task.get_duedate_obj()},
        {"time_info", task.get_time_obj()}
    };
}

void from_json(const json& json, Task& task) {
    task = Task(json.value("topic", string()), 0);
    task.set_folder_name(json.value("folder_name", string()));
    task.set_category_name(json.value("category_name", string()));
    task.add_note(json.value("note", string()));

    if (json.contains("due_date")) {
        task.get_duedate_obj().add_duedate(json.at("due_date").get<int>());
    }

    if (json.contains("time_info")) {
        task.get_time_obj() = json.at("time_info").get<Time>();
    }

    if (json.contains("sub_tasks")) {
        for (const Task& subtask : json.at("sub_tasks").get<vector<Task>>()) {
            task.add_subtask(subtask);
        }
    }
}

void to_json(json& json, const Categories& categories) {
    json = nlohmann::json::array();
    const vector<string>& names = categories.get_category_names();
    const vector<string>& colors = categories.get_category_colors();
    for (size_t i = 0; i < names.size(); ++i) {
        json.push_back({
            {"name", names[i]},
            {"color", colors[i]}
        });
    }
}

void from_json(const json& json, Categories& categories) {
    categories = Categories();
    for (const auto& category : json) {
        if (category.is_string()) {
            categories.addCategory(category.get<string>());
        } else {
            categories.addCategory(
                category.value("name", string()),
                category.value("color", string("#6c8cff")));
        }
    }
}

void to_json(json& json, const Folder& folder) {
    json = {
        {"name", folder.get_name()},
        {"categories", folder.get_categories()},
        {"category_task_counts", folder.get_category_task_counts()},
        {"num_of_tasks", folder.get_num_of_tasks()}
    };
}

void from_json(const json& json, Folder& folder) {
    folder = Folder(json.value("name", string("General")));
    if (!json.contains("categories")) {
        return;
    }

    Categories categories = json.at("categories").get<Categories>();
    const vector<string>& names = categories.get_category_names();
    const vector<string>& colors = categories.get_category_colors();
    vector<int> counts = json.value("category_task_counts", vector<int>());
    for (size_t i = 0; i < names.size(); ++i) {
        const int count = i < counts.size() ? counts[i] : 0;
        folder.add_category(names[i], count, colors[i]);
    }
}

void to_json(json& json, const Dashboard& dashboard) {
    json = {
        {"title", dashboard.get_title()},
        {"subtitle", dashboard.get_subtitle()},
        {"p_texts", dashboard.get_p_texts()},
        {"tasks", dashboard.get_tasks()},
        {"folders", dashboard.get_folders()}
    };
}

void from_json(const json& json, Dashboard& dashboard) {
    dashboard = Dashboard();
    dashboard.set_title(json.value("title", string()));
    dashboard.set_subtitle(json.value("subtitle", string()));
    for (const string& text : json.value("p_texts", vector<string>())) {
        dashboard.add_p_text(text);
    }
    for (const Task& task : json.value("tasks", vector<Task>())) {
        dashboard.add_task(task);
    }
    for (const Folder& folder : json.value("folders", vector<Folder>())) {
        dashboard.add_folder(folder.get_name());
        Folder& stored = dashboard.get_folders().back();
        for (size_t i = 0; i < folder.get_category_names().size(); ++i) {
            const string& name = folder.get_category_names()[i];
            const int count = i < folder.get_category_task_counts().size()
                ? folder.get_category_task_counts()[i]
                : 0;
            stored.add_category(name, count, folder.get_category_color(name));
        }
    }
}
