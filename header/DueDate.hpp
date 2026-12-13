#ifndef DUEDATE_HPP
#define DUEDATE_HPP

#include <string>

using namespace std;

class DueDate {
private:
    int due_date; // Format: YYYYMMDD (e.g., 20261130), 0 means unset

public:
    DueDate();
    explicit DueDate(int yyyymmdd);

    void add_duedate(int yyyymmdd);
    void drop_duedate();
    bool has_duedate() const;
    int get_duedate() const;
    string get_duedate_string() const;
};

#endif // DUEDATE_HPP