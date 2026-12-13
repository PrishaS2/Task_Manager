#ifndef TIME_HPP
#define TIME_HPP

#include <string>

using namespace std;

class Time {
private:
    int rank;
    int duration_minutes;

public:
    explicit Time(int rank = 0, int duration_minutes = 0);

    int get_rank() const;
    void set_rank(int new_rank);

    int calc_priority() const;
    void pick_duration(int choice);
    int get_duration() const;
    string get_duration_label() const;
};

#endif // TIME_HPP