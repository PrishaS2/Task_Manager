#include <chrono>
#include <filesystem>
#include <set>
#include <string>

#include <gtest/gtest.h>

#include "UserStorage.hpp"

namespace {

class TemporaryDirectory {
public:
    TemporaryDirectory() {
        const auto token = std::chrono::steady_clock::now().time_since_epoch().count();
        path = std::filesystem::temp_directory_path() /
            ("task-manager-folder-delete-" + std::to_string(token));
        std::filesystem::create_directories(path);
    }

    ~TemporaryDirectory() {
        std::error_code error;
        std::filesystem::remove_all(path, error);
    }

    const std::filesystem::path& get() const {
        return path;
    }

private:
    std::filesystem::path path;
};

std::set<std::string> task_topics(const nlohmann::json& dashboard) {
    std::set<std::string> topics;
    for (const auto& task : dashboard.at("tasks")) {
        topics.insert(task.at("topic").get<std::string>());
    }
    return topics;
}

void expect_personal_folder_deleted(const nlohmann::json& dashboard) {
    ASSERT_EQ(dashboard.at("folders").size(), 1u);
    EXPECT_EQ(dashboard.at("folders")[0].at("name"), "School");
    ASSERT_EQ(dashboard.at("folders")[0].at("categories").size(), 1u);
    EXPECT_EQ(dashboard.at("folders")[0].at("categories")[0].at("name"), "CS");
    EXPECT_EQ(task_topics(dashboard),
              (std::set<std::string>{"Finish assignment", "Unassigned task"}));
}

} // namespace

TEST(UserStorageIntegrationTest, FolderDeletionRemovesContentsAndPersists) {
    TemporaryDirectory directory;
    const auto token = std::chrono::steady_clock::now().time_since_epoch().count();
    const std::string email = "folder-delete-" + std::to_string(token) + "@example.com";
    std::string error;

    {
        UserStorage storage(directory.get().string());
        ASSERT_TRUE(storage.register_user("Folder Test", email, "test-password", error)) << error;
        ASSERT_TRUE(storage.login_user(email, "test-password", error)) << error;
        ASSERT_TRUE(storage.add_category(email, "Personal", "Errands", "#ab1234", error)) << error;
        ASSERT_TRUE(storage.add_category(email, "School", "CS", "#1234ab", error)) << error;

        Task personal_task("Wash clothes");
        personal_task.set_folder_name("Personal");
        personal_task.set_category_name("Errands");
        ASSERT_TRUE(storage.add_task(email, personal_task, error)) << error;

        Task school_task("Finish assignment");
        school_task.set_folder_name("School");
        school_task.set_category_name("CS");
        ASSERT_TRUE(storage.add_task(email, school_task, error)) << error;
        ASSERT_TRUE(storage.add_task(email, Task("Unassigned task"), error)) << error;

        ASSERT_TRUE(storage.remove_folder(email, "Personal", error)) << error;
        nlohmann::json dashboard;
        ASSERT_TRUE(storage.get_dashboard(email, dashboard, error)) << error;
        expect_personal_folder_deleted(dashboard);
    }

    {
        UserStorage restored_storage(directory.get().string());
        ASSERT_TRUE(restored_storage.login_user(email, "test-password", error)) << error;
        nlohmann::json dashboard;
        ASSERT_TRUE(restored_storage.get_dashboard(email, dashboard, error)) << error;
        expect_personal_folder_deleted(dashboard);
    }
}
