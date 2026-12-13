#ifndef TASKMANAGER_HPP
#define TASKMANAGER_HPP

#include <string>
#include "OpeningPage.hpp"
#include "Task.hpp"

class TaskManager {
private:
    OpeningPage opening_page;

    void clear_input_line();
    int read_int(const std::string& prompt);
    std::string read_line(const std::string& prompt);
    Task prompt_for_task();
    void handle_dashboard_menu(Dashboard& dash);

public:
    TaskManager();
    int run();
};

#endif // TASKMANAGER_HPP