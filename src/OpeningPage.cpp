#include "OpeningPage.hpp"
#include <iostream>
#include <limits>

using namespace std;

OpeningPage::OpeningPage() : my_user(), main_status(0) {}

bool OpeningPage::create_user_account(const string& user_name, const string& user_email, const string& user_password) {
    bool ok = my_user.add_account(user_name, user_email, user_password);
    main_status = ok ? 1 : -1;
    return ok;
}

bool OpeningPage::login_user(const string& user_email, const string& user_password) {
    bool ok = my_user.login(user_email, user_password);
    main_status = ok ? 1 : -1;
    return ok;
}

bool OpeningPage::delete_user_account(const string& user_email) {
    bool deleted = my_user.delete_account(user_email);
    if (deleted && !my_user.is_logged_in()) {
        main_status = 0;
    }
    return deleted;
}

void OpeningPage::run_cli() {
    int choice = 0;
    cout << "=== Digital Planner: Opening Page ===\n";
    cout << "1. Create New Account\n";
    cout << "2. Log In\n";
    cout << "Choose an option: ";

    if (!(cin >> choice)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        main_status = -1;
        cout << "Invalid input.\n";
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string name, email, password;
    if (choice == 1) {
        cout << "Name: ";
        getline(cin, name);
        cout << "Email: ";
        getline(cin, email);
        cout << "Password: ";
        getline(cin, password);

        if (create_user_account(name, email, password)) {
            cout << "Account created! Welcome, " << my_user.get_name() << ".\n";
        } else {
            cout << "Could not create account (missing fields or duplicate email).\n";
        }
    } else if (choice == 2) {
        cout << "Email: ";
        getline(cin, email);
        cout << "Password: ";
        getline(cin, password);

        if (login_user(email, password)) {
            cout << "Logged in! Welcome back, " << my_user.get_name() << ".\n";
        } else {
            cout << "Login failed. Check your email and password.\n";
        }
    } else {
        main_status = -1;
        cout << "Unknown option.\n";
    }
}

Dashboard OpeningPage::open_dashboard() const {
    Dashboard dash;
    if (my_user.is_logged_in()) {
        dash.set_title(my_user.get_name() + "'s Planner");
        dash.set_subtitle(my_user.get_email());
    } else {
        dash.set_title("Guest Planner");
        dash.set_subtitle("Not signed in");
    }
    return dash;
}

const Account& OpeningPage::get_user() const {
    return my_user;
}

int OpeningPage::get_main() const {
    return main_status;
}