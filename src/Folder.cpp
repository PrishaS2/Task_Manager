#include "Folder.hpp"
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

void Folder::add_category(const string& category_name, int initial_tasks) {
    categories.addCategory(category_name);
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
    // Adds a new category entry if not yet tracked; otherwise increments total
    if (category_task_counts.empty()) {
        categories.addCategory(category_name);
        category_task_counts.push_back(count);
    } else {
        category_task_counts.front() += count;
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

void Folder::display_folder() const {
    cout << "Folder: " << name << " (Total Tasks: " << numOfTasks << ")\n";
}

void Folder::display_categories() const {
    categories.displayCategories();
}