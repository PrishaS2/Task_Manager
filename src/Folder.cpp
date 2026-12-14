#include "Folder.hpp"
#include <algorithm>
#include <iostream>

using namespace std;

Folder::Folder(const string& folder_name)
    : name(folder_name), numOfTasks(0) {}

string Folder::get_name() const {
    return name;
}

void Folder::set_name(const string& folder_name) {
    name = folder_name;
}

void Folder::add_category(const string& category_name, int initial_tasks, const string& color) {
    categories.addCategory(category_name, color);
    category_task_counts.push_back(initial_tasks >= 0 ? initial_tasks : 0);
    compute_total_task();
}

void Folder::drop_category(const string& category_name) {
    int index = categories.removeCategory(category_name);
    if (!category_task_counts.empty() && index >= 0 && index < category_task_counts.size()) {
        category_task_counts.erase(category_task_counts.begin() + index);
    }
    compute_total_task();
}

void Folder::add_task_to_category(const string& category_name, int count) {
    const vector<string>& names = categories.get_category_names();
    for (size_t i = 0; i < names.size(); ++i) {
        if (names[i] == category_name) {
            category_task_counts[i] = max(0, category_task_counts[i] + count);
            compute_total_task();
            return;
        }
    }

    if (count > 0) {
        add_category(category_name, count);
    }
    compute_total_task();
}

int Folder::compute_total_task() {
    int total = 0;
    for (int count : category_task_counts) {
        total += count;
    }
    numOfTasks = total;
    return numOfTasks;
}

int Folder::get_num_of_tasks() const {
    return numOfTasks;
}

const Categories& Folder::get_categories() const {
    return categories;
}

const vector<string>& Folder::get_category_names() const {
    return categories.get_category_names();
}

const vector<int>& Folder::get_category_task_counts() const {
    return category_task_counts;
}

string Folder::get_category_color(const string& category_name) const {
    return categories.get_category_color(category_name);
}

void Folder::display_folder() const {
    cout << "Folder: " << name << " (Total Tasks: " << numOfTasks << ")\n";
}

void Folder::display_categories() const {
    categories.displayCategories();
}