#include "Task.hpp"
#include <algorithm>

Task::Task(const string& topic, int rank)
    : topic(topic), note(""), time_info(rank) {}

string Task::get_topic() const {
    return topic;
}

void Task::set_topic(const string& new_topic) {
    topic = new_topic;
}

const string& Task::get_folder_name() const {
    return folder_name;
}

void Task::set_folder_name(const string& new_folder_name) {
    folder_name = new_folder_name;
}

const string& Task::get_category_name() const {
    return category_name;
}

void Task::set_category_name(const string& new_category_name) {
    category_name = new_category_name;
}

void Task::add_note(const string& n) {
    note = n;
}

void Task::drop_note() {
    note.clear();
}

string Task::get_note() const {
    return note;
}

void Task::add_subtask(const Task& t) {
    sub_tasks.push_back(t);
}

void Task::drop_subtask(int index) {
    if (index >= 0 && index < static_cast<int>(sub_tasks.size())) {
        sub_tasks.erase(sub_tasks.begin() + index);
    }
}

const vector<Task>& Task::get_subtasks() const {
    return sub_tasks;
}

DueDate& Task::get_duedate_obj() {
    return due_date;
}

const DueDate& Task::get_duedate_obj() const {
    return due_date;
}

Time& Task::get_time_obj() {
    return time_info;
}

const Time& Task::get_time_obj() const {
    return time_info;
}

bool Task::same_as(const Task& other) const {
    return topic == other.topic &&
           due_date.get_duedate() == other.due_date.get_duedate() &&
           time_info.get_rank() == other.time_info.get_rank();
}

int remove_duplicates(vector<Task>& tasks) {
    int removed = 0;
    for (int i = 0; i < static_cast<int>(tasks.size()); i++) {
        int j = i + 1;
        while (j < static_cast<int>(tasks.size())) {
            if (tasks.at(i).same_as(tasks.at(j))) {
                tasks.erase(tasks.begin() + j);
                removed++;
            } else {
                j++;
            }
        }
    }
    return removed;
}

bool all_have_duedate(const vector<Task>& tasks) {
    for (int i = 0; i < static_cast<int>(tasks.size()); i++) {
        if (!tasks.at(i).get_duedate_obj().has_duedate()) {
            return false;
        }
    }
    return true;
}
vector<Task> tasks_due_sorted(const vector<Task>& tasks) {
    vector<Task> result;
    for (int i = 0; i < static_cast<int>(tasks.size()); i++) {
        if (tasks.at(i).get_duedate_obj().has_duedate()) {
            result.push_back(tasks.at(i));
        }
    }
    sort(result.begin(), result.end(), [](const Task& a, const Task& b) {
        return a.get_duedate_obj().get_duedate() < b.get_duedate_obj().get_duedate();
    });
    return result;
}
void assign_ranks(vector<Task>& tasks) {
    vector<int> order;
    for (int i = 0; i < static_cast<int>(tasks.size()); i++) {
        order.push_back(i);
    }

    sort(order.begin(), order.end(), [&tasks](int a, int b) {
        const Task& ta = tasks.at(a);
        const Task& tb = tasks.at(b);
        bool a_has = ta.get_duedate_obj().has_duedate();
        bool b_has = tb.get_duedate_obj().has_duedate();

        if (a_has != b_has) {
            return a_has;   // tasks with a due date come first
        }
        if (a_has && b_has) {
            const auto& da = ta.get_duedate_obj().get_duedate();
            const auto& db = tb.get_duedate_obj().get_duedate();
            if (da < db) return true;
            if (db < da) return false;
        }

        int dur_a = ta.get_time_obj().get_duration();
        int dur_b = tb.get_time_obj().get_duration();
        if (dur_a != dur_b) return dur_a < dur_b;   // shorter task first

        return ta.get_topic() < tb.get_topic();     // final tie-breaker
    });

    for (int r = 0; r < static_cast<int>(order.size()); r++) {
        tasks.at(order.at(r)).get_time_obj().set_rank(r + 1);
    }
}
