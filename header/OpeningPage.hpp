#ifndef OPENINGPAGE_HPP
#define OPENINGPAGE_HPP

#include <string>
#include "Account.hpp"
#include "Dashboard.hpp"

using namespace std;

class OpeningPage {
private:
    Account my_user;
    int main_status;

public:
    OpeningPage();

    bool create_user_account(const string& user_name, const string& user_email, const string& user_password);
    bool login_user(const string& user_email, const string& user_password);
    bool delete_user_account(const string& user_email);

    void run_cli(); // Interactive terminal prompt for create account / login
    Dashboard open_dashboard() const;

    const Account& get_user() const;
    int get_main() const;
};

#endif // OPENINGPAGE_HPP