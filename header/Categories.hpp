#ifndef CATEGORIES_HPP
#define CATEGORIES_HPP

#include <iostream>
#include <vector>
#include <string>
#include "Task.hpp"
using namespace std;

class Categories {
    public:
        Categories();
        void addCategory(const string& category, const string& color = "#6c8cff");
        int removeCategory(const string& category);
        void displayCategories() const;
        const vector<string>& get_category_names() const;
        const vector<string>& get_category_colors() const;
        string get_category_color(const string& category) const;

    private:
        vector<string> categories;
        vector<string> colors;
        vector<Task> tasks; // creates a list of task objects with the property due dates
};

#endif // CATEGORIES_HPP