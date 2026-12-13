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
        void addCategory(const string& category);
        int removeCategory(const string& category);
        void displayCategories() const;

    private:
        vector<string> categories;
        vector<Task> tasks; // creates a list of task objects with the property due dates
};

#endif // CATEGORIES_HPP