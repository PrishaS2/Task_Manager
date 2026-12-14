#ifndef FOLDER_HPP
#define FOLDER_HPP

#include <string>
#include <vector>
#include "Categories.hpp"

using namespace std;

class Folder {
private:
    string name;
    Categories categories;
    vector<int> category_task_counts; // Parallel count per category in Categories
    int numOfTasks;

public:
    explicit Folder(const string& folder_name = "General");

    string get_name() const;
    void set_name(const string& folder_name);

    void add_category(const string& category_name, int initial_tasks = 0,
                      const string& color = "#6c8cff");
    void drop_category(const string& category_name);
    void add_task_to_category(const string& category_name, int count = 1);

    int compute_total_task();
    int get_num_of_tasks() const;

    const Categories& get_categories() const;
    const vector<string>& get_category_names() const;
    const vector<int>& get_category_task_counts() const;
    string get_category_color(const string& category_name) const;
    void display_folder() const;
    void display_categories() const;
};

#endif // FOLDER_HPP