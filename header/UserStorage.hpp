#ifndef USER_STORAGE_HPP
#define USER_STORAGE_HPP

#include <map>
#include <mutex>
#include <string>

#include <nlohmann/json.hpp>

#include "Account.hpp"
#include "Dashboard.hpp"

class UserStorage {
public:
    explicit UserStorage(const std::string& data_directory = ".");

    bool register_user(const std::string& name, const std::string& email,
                       const std::string& password, std::string& error);
    bool login_user(const std::string& email, const std::string& password,
                    std::string& error);
    bool get_dashboard(const std::string& email, nlohmann::json& result,
                       std::string& error);

    bool add_task(const std::string& email, const Task& task, std::string& error);
    bool add_subtask(const std::string& email, const std::string& parent_topic,
                     const std::string& subtask_topic, std::string& error);
    bool set_task_note(const std::string& email, const std::string& topic,
                       const std::string& note, std::string& error);
    bool remove_task(const std::string& email, const std::string& topic,
                     std::string& error);
    bool add_folder(const std::string& email, const std::string& name,
                    std::string& error);
    bool remove_folder(const std::string& email, const std::string& name,
                       std::string& error);
    bool add_category(const std::string& email, const std::string& folder_name,
                      const std::string& category_name, const std::string& color,
                      std::string& error);
    bool remove_category(const std::string& email, const std::string& folder_name,
                         const std::string& category_name, std::string& error);

private:
    std::string data_directory;
    std::mutex mutex;
    Account accounts;
    std::map<std::string, Dashboard> dashboards;

    std::string dashboard_path(const std::string& email) const;
    bool load_dashboard(const std::string& email, Dashboard& dashboard,
                        std::string& error) const;
    bool save_dashboard(const std::string& email, const Dashboard& dashboard,
                        std::string& error) const;
    bool persist_or_restore(const std::string& email, Dashboard& dashboard,
                            const Dashboard& original, std::string& error) const;
    Dashboard* find_dashboard(const std::string& email, std::string& error);
};

#endif
