#ifndef DASHBOARD_HPP
#define DASHBOARD_HPP

#include <string>
#include <vector>
#include "Task.hpp"
#include "Folder.hpp"

using namespace std;

class Dashboard {
public:
    // Mutator functions
    void set_title(string user_title);
    void set_subtitle(string user_subtitle);
    void add_p_text(string user_text);

    void add_task(string user_task, int rank);
    void add_task(const Task& task);
    void remove_task(string user_task);

    void add_folder(const string& folder_name);
    void create_folder(const string& folder_name);
    void remove_folder(const string& folder_name);

    // Accessor functions
    string get_title() const;
    string get_subtitle() const;
    const vector<string>& get_p_texts() const;
    const vector<Task>& get_tasks() const;
    vector<Task>& get_tasks();
    vector<Folder>& get_folders();
    const vector<Folder>& get_folders() const;

private:
    string title;
    string subtitle;
    vector<string> p_texts;
    vector<Task> tasks;
    vector<Folder> folders;
};

#endif // DASHBOARD_HPP