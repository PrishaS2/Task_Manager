#include "Account.hpp"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <sstream>

using namespace std;

namespace {

bool is_local_char(unsigned char ch) {
    return isalnum(ch) || ch == '.' || ch == '_' || ch == '%' || ch == '+' || ch == '-';
}

bool is_valid_domain_label(const string& label) {
    if (label.empty() || label.size() > 63) {
        return false;
    }
    if (label.front() == '-' || label.back() == '-') {
        return false;
    }
    for (unsigned char ch : label) {
        if (!isalnum(ch) && ch != '-') {
            return false;
        }
    }
    return true;
}

} // namespace

bool Account::is_valid_email(const string& candidate_email) {
    if (candidate_email.empty() || candidate_email.size() > 254) {
        return false;
    }
    for (unsigned char ch : candidate_email) {
        if (isspace(ch)) {
            return false;
        }
    }

    size_t at_pos = candidate_email.find('@');
    if (at_pos == string::npos || candidate_email.find('@', at_pos + 1) != string::npos) {
        return false;
    }

    string local = candidate_email.substr(0, at_pos);
    string domain = candidate_email.substr(at_pos + 1);

    if (local.empty() || local.size() > 64) {
        return false;
    }
    if (local.front() == '.' || local.back() == '.' || local.find("..") != string::npos) {
        return false;
    }
    for (unsigned char ch : local) {
        if (!is_local_char(ch)) {
            return false;
        }
    }

    if (domain.empty() || domain.front() == '.' || domain.back() == '.' || domain.find("..") != string::npos) {
        return false;
    }

    size_t last_dot = domain.rfind('.');
    if (last_dot == string::npos) {
        return false;
    }

    size_t start = 0;
    while (start <= domain.size()) {
        size_t dot = domain.find('.', start);
        string label = (dot == string::npos) ? domain.substr(start) : domain.substr(start, dot - start);
        if (!is_valid_domain_label(label)) {
            return false;
        }
        if (dot == string::npos) {
            break;
        }
        start = dot + 1;
    }

    string tld = domain.substr(last_dot + 1);
    if (tld.size() < 2) {
        return false;
    }
    for (unsigned char ch : tld) {
        if (!isalpha(ch)) {
            return false;
        }
    }

    return true;
}

Account::Account() : name(""), email(""), password("") {
    load_from_file();
}

Account::Account(const string& user_name, const string& user_email, const string& user_password)
    : name(user_name), email(user_email), password(user_password) {
    load_from_file();
}

Account::Account(const string& file_path)
    : name(""), email(""), password(""), storage_file(file_path) {
    load_from_file();
}

void Account::load_from_file() {
    accounts.clear();
    ifstream in(storage_file);
    if (!in.is_open()) {
        return;
    }

    string line;
    while (getline(in, line)) {
        if (line.empty()) {
            continue;
        }
        istringstream iss(line);
        string stored_name, stored_email, stored_password;
        if (iss >> quoted(stored_name) >> quoted(stored_email) >> quoted(stored_password)) {
            if (!stored_email.empty() && !stored_password.empty()) {
                accounts.push_back(AccountRecord{stored_name, stored_email, stored_password});
            }
        }
    }
}

void Account::save_to_file() const {
    ofstream out(storage_file, ios::trunc);
    if (!out.is_open()) {
        return;
    }

    for (const AccountRecord& acc : accounts) {
        out << quoted(acc.name) << ' '
            << quoted(acc.email) << ' '
            << quoted(acc.password) << '\n';
    }
}

bool Account::add_account(const string& user_name, const string& user_email, const string& user_password) {
    if (user_email.empty() || user_password.empty() || !is_valid_email(user_email)) {
        return false;
    }

    for (const AccountRecord& acc : accounts) {
        if (acc.email == user_email) {
            return false;
        }
    }

    accounts.push_back(AccountRecord{user_name, user_email, user_password});
    name = user_name;
    email = user_email;
    password = user_password;
    save_to_file();
    return true;
}

bool Account::delete_account(const string& target_email) {
    auto it = remove_if(accounts.begin(), accounts.end(),
                        [&](const AccountRecord& acc) { return acc.email == target_email; });
    if (it == accounts.end()) {
        return false;
    }

    accounts.erase(it, accounts.end());
    if (email == target_email) {
        name.clear();
        email.clear();
        password.clear();
    }
    save_to_file();
    return true;
}

bool Account::login(const string& target_email, const string& target_password) {
    for (const AccountRecord& acc : accounts) {
        if (acc.email == target_email && acc.password == target_password) {
            name = acc.name;
            email = acc.email;
            password = acc.password;
            return true;
        }
    }
    return false;
}

int Account::main() {
    return is_logged_in() ? 0 : 1;
}

const string& Account::get_name() const {
    return name;
}

const string& Account::get_email() const {
    return email;
}

bool Account::is_logged_in() const {
    return !email.empty();
}