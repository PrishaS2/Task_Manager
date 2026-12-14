#ifndef TASK_HPP
#define TASK_HPP

#include <string>
#include <vector>
#include "DueDate.hpp"
#include "Time.hpp"

using namespace std;

class Task {
private:
    string topic;
    string note;
    string folder_name;
    string category_name;
    vector<Task> sub_tasks;
    DueDate due_date;
    Time time_info;

public:
    Task(const string& topic = string(), int rank = 0);

    string get_topic() const;
    void set_topic(const string& new_topic);
    const string& get_folder_name() const;
    void set_folder_name(const string& folder_name);
    const string& get_category_name() const;
    void set_category_name(const string& category_name);

    void add_note(const string& n);
    void drop_note();
    string get_note() const;

    void add_subtask(const Task& t);
    void drop_subtask(int index);
    const vector<Task>& get_subtasks() const;

    DueDate& get_duedate_obj();
    const DueDate& get_duedate_obj() const;

    Time& get_time_obj();
    const Time& get_time_obj() const;

    bool same_as(const Task& other) const;
};

int remove_duplicates(vector<Task>& tasks);
bool all_have_duedate(const vector<Task>& tasks);
vector<Task> tasks_due_sorted(const vector<Task>& tasks);
void assign_ranks(vector<Task>& tasks);

#endif // TASK_HPP
