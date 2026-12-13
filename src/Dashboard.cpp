#include "Dashboard.hpp"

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
    for (unsigned i = 0; i < folders.size(); ++i) {
        if (folders.at(i).get_name() == folder_name) {
            folders.erase(folders.begin() + i);
            return;
        }
    }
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

vector<Folder>& Dashboard::get_folders() {
    return folders;
}

const vector<Folder>& Dashboard::get_folders() const {
    return folders;
}