#include <iostream>
#include <vector>
#include <algorithm>

#include "Categories.hpp"

using namespace std;

Categories::Categories() {
    categories.reserve(10);
}

void Categories::addCategory(const string& category) {
    categories.push_back(category);
}

int Categories::removeCategory(const string& category) {
    int index = -1;
    for (int i = 0; i < categories.size(); i++) {
        if (categories[i] == category) {
            categories.erase(categories.begin() + i);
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
