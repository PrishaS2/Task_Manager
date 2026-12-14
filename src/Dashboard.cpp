#include "Dashboard.hpp"
#include <algorithm>

using namespace std;

// Mutator implementations
void Dashboard::set_title(string user_title) {
    title = user_title;
}

void Dashboard::set_subtitle(string user_subtitle) {
    subtitle = user_subtitle;
}

void Dashboard::add_p_text(string user_text) {
    p_texts.push_back(user_text);
}

void Dashboard::add_task(string user_task, int rank) {
    Task new_task(user_task, rank);
    tasks.push_back(new_task);
}

void Dashboard::add_task(const Task& task) {
    tasks.push_back(task);
}

void Dashboard::remove_task(string user_task) {
    for (unsigned i = 0; i < tasks.size(); ++i) {
        if (tasks.at(i).get_topic() == user_task) {
            tasks.erase(tasks.begin() + i);
            return;
        }
    }
}

void Dashboard::add_folder(const string& folder_name) {
    folders.emplace_back(folder_name);
}

void Dashboard::create_folder(const string& folder_name) {
    add_folder(folder_name);
}

void Dashboard::remove_folder(const string& folder_name) {
    auto folder = find_if(folders.begin(), folders.end(), [&](const Folder& item) {
        return item.get_name() == folder_name;
    });
    if (folder == folders.end()) {
        return;
    }

    folders.erase(folder);
    tasks.erase(remove_if(tasks.begin(), tasks.end(), [&](const Task& task) {
        return task.get_folder_name() == folder_name;
    }), tasks.end());
    assign_ranks(tasks);
}

string Dashboard::get_title() const {
    return title;
}

string Dashboard::get_subtitle() const {
    return subtitle;
}

const vector<string>& Dashboard::get_p_texts() const {
    return p_texts;
}

const vector<Task>& Dashboard::get_tasks() const {
    return tasks;
}

vector<Task>& Dashboard::get_tasks() {
    return tasks;
}

vector<Folder>& Dashboard::get_folders() {
    return folders;
}

const vector<Folder>& Dashboard::get_folders() const {
    return folders;
}