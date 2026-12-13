#include "Time.hpp"

Time::Time(int rank, int duration_minutes)
    : rank(rank), duration_minutes(duration_minutes) {}

int Time::get_rank() const {
    return rank;
}

void Time::set_rank(int new_rank) {
    rank = new_rank;
}

int Time::calc_priority() const {
    // Higher rank or shorter duration can boost urgency; adjust weights to match your rubric
    if (rank <= 1) return 3; // High priority
    if (rank == 2) return 2; // Medium priority
    return 1;                // Low priority
}

void Time::pick_duration(int choice) {
    switch (choice) {
        case 1: duration_minutes = 15; break;
        case 2: duration_minutes = 30; break;
        case 3: duration_minutes = 60; break;
        case 4: duration_minutes = 120; break;
        default: duration_minutes = 0; break;
    }
}

int Time::get_duration() const {
    return duration_minutes;
}

string Time::get_duration_label() const {
    if (duration_minutes <= 0) return "Unscheduled";
    return to_string(duration_minutes) + " min";
}