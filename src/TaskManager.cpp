#include "TaskManager.hpp"
#include <iostream>
#include <limits>

using namespace std;

TaskManager::TaskManager() : opening_page() {}

void TaskManager::clear_input_line() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int TaskManager::read_int(const string& prompt) {
    int value = 0;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            clear_input_line();
            return value;
        }
        cout << "Please enter a valid number.\n";
        cin.clear();
        clear_input_line();
    }
}

string TaskManager::read_line(const string& prompt) {
    string line;
    cout << prompt;
    getline(cin, line);
    return line;
}

Task TaskManager::prompt_for_task() {
    string topic = read_line("Task topic: ");
    int rank = read_int("Task rank (e.g., 1 = high, 2 = medium, 3 = low): ");
    Task t(topic, rank);

    string note = read_line("Optional note (press Enter to skip): ");
    if (!note.empty()) {
        t.add_note(note);
    }

    int has_due = read_int("Add a due date? (1 = Yes, 0 = No): ");
    if (has_due == 1) {
        int yyyymmdd = read_int("Due date as YYYYMMDD (e.g., 20261130): ");
        t.get_duedate_obj().add_duedate(yyyymmdd);
    }

    int dur_choice = read_int("Duration (1 = 15m, 2 = 30m, 3 = 60m, 4 = 120m, 0 = Skip): ");
    if (dur_choice >= 1 && dur_choice <= 4) {
        t.get_time_obj().pick_duration(dur_choice);
    }

    return t;
}

void TaskManager::handle_dashboard_menu(Dashboard& dash) {
    string custom_title = read_line("Dashboard title (press Enter to keep default): ");
    if (!custom_title.empty()) {
        dash.set_title(custom_title);
    }

    bool running = true;
    while (running) {
        cout << "\n=== " << dash.get_title() << " ===\n";
        if (!dash.get_subtitle().empty()) {
            cout << dash.get_subtitle() << "\n";
        }
        cout << "1. Add standalone task\n";
        cout << "2. View standalone tasks\n";
        cout << "3. Create folder\n";
        cout << "4. Add category to a folder\n";
        cout << "5. View folders\n";
        cout << "6. Delete\n";
        cout << "7. Exit\n";

        int choice = read_int("Choose an option: ");

        switch (choice) {
            case 1: {
                Task t = prompt_for_task();
                dash.add_task(t.get_topic(), t.get_time_obj().get_rank());
                Task& stored = const_cast<Task&>(dash.get_tasks().back());
                if (!t.get_note().empty()) {
                    stored.add_note(t.get_note());
                }
                if (t.get_duedate_obj().has_duedate()) {
                    stored.get_duedate_obj().add_duedate(t.get_duedate_obj().get_duedate());
                }
                if (t.get_time_obj().get_duration() > 0) {
                    int dur = t.get_time_obj().get_duration();
                    int code = (dur == 15) ? 1 : (dur == 30) ? 2 : (dur == 60) ? 3 : (dur == 120) ? 4 : 0;
                    stored.get_time_obj().pick_duration(code);
                }
                cout << "Added task: " << stored.get_topic() << "\n";
                break;
            }
            case 2: {
                const auto tasks = tasks_due_sorted(dash.get_tasks());
                if (tasks.empty()) {
                    cout << "No standalone tasks yet.\n";
                } else {
                    for (size_t i = 0; i < tasks.size(); ++i) {
                        const Task& t = tasks[i];
                        cout << (i + 1) << ". " << t.get_topic()
                             << " | Due: " << t.get_duedate_obj().get_duedate_string()
                             << " | Priority: " << t.get_time_obj().calc_priority()
                             << " | Duration: " << t.get_time_obj().get_duration_label();
                        if (!t.get_note().empty()) {
                            cout << " | Note: " << t.get_note();
                        }
                        cout << "\n";
                    }
                }
                break;
            }
            case 3: {
                string folder_name = read_line("New folder name: ");
                if (!folder_name.empty()) {
                    dash.add_folder(folder_name);
                    cout << "Created folder: " << folder_name << "\n";
                }
                break;
            }
            case 4: {
                auto& folders = dash.get_folders();
                if (folders.empty()) {
                    cout << "Create a folder first.\n";
                    break;
                }
                for (size_t i = 0; i < folders.size(); ++i) {
                    cout << (i + 1) << ". " << folders[i].get_name() << "\n";
                }
                int idx = read_int("Select folder number: ") - 1;
                cout << endl;
                if (idx >= 0 && idx < static_cast<int>(folders.size())) {
                    string cat_name = read_line("Category name: ");
                    int task_count = read_int("Initial task count in category: ");
                    if (!cat_name.empty()) {
                        folders[idx].add_category(cat_name, task_count);
                        cout << "Added category '" << cat_name << "' to " << folders[idx].get_name() << ".\n";
                    }
                } else {
                    cout << "Invalid folder selection.\n";
                }
                break;
            }
            case 5: {
                const auto& folders = dash.get_folders();
                if (folders.empty()) {
                    cout << "No folders yet.\n";
                } else {
                    for (const Folder& f : folders) {
                        f.display_folder();
                    }
                    int choice = TaskManager::read_int(
                        "Do you want to open a folder? (1 = Yes, 0 = No): ");
                    if (choice != 0 && choice != 1) {
                        cout << "Invalid choice" << endl;
                        break;
                    }
                    if (choice == 1) {
                        for (size_t i = 0; i < folders.size(); ++i) {
                            cout << (i + 1) << ". " << folders[i].get_name() << "\n";
                        }
                        int num = TaskManager::read_int(
                        "Select folder number to open: ");
                        // input validation
                        if (num < 1 || num > folders.size()) {
                            cout << "Invalid folder number" << endl;
                            break;
                        }
                        // open selected folder
                        const Folder& selectedFolder = folders.at(num - 1);
                        cout << "Opening... " << endl;
                        selectedFolder.display_folder();
                        cout << "Categories inside " << selectedFolder.get_name() << ": " << endl;
                        selectedFolder.display_categories();
                    } else {
                        break;
                    }
                }
                break;
            }
            case 6: {
                cout << "Enter a valid number for what you want to delete:" << endl;
                cout << "1: Delete task" << endl;
                cout << "2: Delete folder" << endl;
                cout << "3: Delete category" << endl;

                int input = read_int("Choose an option: ");

                if (input == 1) {
                    string topic = read_line("Enter which topic the selected task belongs to: ");
                    dash.remove_task(topic);
                    cout << "The task has been successfully deleted!" << endl;
                }
                else if (input == 2) {
                    string folder = read_line("Enter the folder you want to delete: ");
                    dash.remove_folder(folder);
                    cout << "The folder has been successfully deleted!" << endl;
                }
                else if (input == 3) {
                    auto& folders = dash.get_folders();
                    if (folders.empty()) {
                        cout << "No folders exist" << endl;
                        break;
                    }
                    // allow user to see and select the folder which contains the category
                    for (int i = 0; i < folders.size(); i++) {
                        cout << i+1 << ": " << folders[i].get_name() << endl;
                    }

                    int folder = read_int("Choose the folder which contaons the category you want to delete: ");

                    if (folder < 1 || folder > folders.size()) {
                        cout << "Invalid folder" << endl;
                        break;
                    }
                    // choose category
                    Folder& folder_name = folders[folder - 1];
                    folder_name.display_categories();
                    string category = read_line("Choose the category you want to delete: ");
                    folder_name.drop_category(category);
                    cout << "The category has been successfully deleted!" << endl;
                }
                else {
                    cout << "Invalid input" << endl;
                }


                break;
            }

            case 7:
                running = false;
                break;
            default:
                cout << "Unknown option.\n";
                break;
        }
    }
}

int TaskManager::run() {
    while (!opening_page.get_user().is_logged_in()) {
        opening_page.run_cli();
        if (!opening_page.get_user().is_logged_in()) {
            int retry = read_int("Try again? (1 = Yes, 0 = Exit): ");
            if (retry != 1) {
                return 0;
            }
        }
    }

    Dashboard dash = opening_page.open_dashboard();
    handle_dashboard_menu(dash);
    return 0;
}