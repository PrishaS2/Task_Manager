#include <iostream>
#include <vector>
#include <algorithm>

#include "Categories.hpp"

using namespace std;

Categories::Categories() {
    categories.reserve(10);
}

void Categories::addCategory(const string& category, const string& color) {
    categories.push_back(category);
    colors.push_back(color);
}

int Categories::removeCategory(const string& category) {
    int index = -1;
    for (int i = 0; i < categories.size(); i++) {
        if (categories[i] == category) {
            categories.erase(categories.begin() + i);
            colors.erase(colors.begin() + i);
            index = i;
            break;
        }
    }
    return index;
}

void Categories::displayCategories() const {
    for (const auto& category : categories) {
        cout << category << endl;
    }
}

const vector<string>& Categories::get_category_names() const {
    return categories;
}

const vector<string>& Categories::get_category_colors() const {
    return colors;
}

string Categories::get_category_color(const string& category) const {
    for (size_t i = 0; i < categories.size(); ++i) {
        if (categories[i] == category) {
            return colors[i];
        }
    }
    return "";
}
