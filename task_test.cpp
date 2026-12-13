#include <iostream>
#include "Task.hpp"
using namespace std;

int main(){
    Task t("Finish project", 1);
    cout << t.get_duedate_string() << endl;   

    Date d;
    d.year = 2026;
    d.month = 12;
    d.day = 5;
    t.add_duedate(d);
    cout << t.get_duedate_string() << endl;   

    t.drop_duedate();
    cout << t.has_duedate() << endl;   
    
    Task a("Homework 1", 1);
    Task b("Homework 1", 1);
    Date due;
    due.year = 2026;
    due.month = 12;
    due.day = 5;
    a.add_duedate(due);
    b.add_duedate(due);
    cout<< a.same_as(b) <<endl;

    b.drop_duedate();
    cout<< a.same_as(b)<<endl;

    return 0;
}

