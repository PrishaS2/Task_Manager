#include "DueDate.hpp"

DueDate::DueDate() : due_date(0) {}

DueDate::DueDate(int yyyymmdd) : due_date(0) {
    add_duedate(yyyymmdd);
}

void DueDate::add_duedate(int yyyymmdd) {
    due_date = yyyymmdd;
}

void DueDate::drop_duedate() {
    due_date = 0;
}

bool DueDate::has_duedate() const {
    return due_date != 0;
}

int DueDate::get_duedate() const {
    return due_date;
}

string DueDate::get_duedate_string() const {
    if (!has_duedate()) {
        return "No due date";
    }

    int year = due_date / 10000;
    int month = (due_date / 100) % 100;
    int day = due_date % 100;

    const string months[] = {
        "Jan", "Feb", "Mar", "Apr", "May", "Jun",
        "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
    };

    if (month < 1 || month > 12 || day < 1 || day > 31) {
        return "Invalid date";
    }

    return months[month - 1] + " " + to_string(day) + ", " + to_string(year);
}