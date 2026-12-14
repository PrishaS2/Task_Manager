#ifndef ACCOUNT_HPP
#define ACCOUNT_HPP

#include <string>
#include <vector>

struct AccountRecord {
    std::string name;
    std::string email;
    std::string password;
};

class Account {
private:
    std::string name;
    std::string email;
    std::string password;
    std::vector<AccountRecord> accounts;
    std::string storage_file = "accounts.dat";

    void load_from_file();
    bool save_to_file(std::string* error = nullptr) const;

public:
    Account();
    Account(const std::string& user_name, const std::string& user_email, const std::string& user_password);
    explicit Account(const std::string& file_path);

    static bool is_valid_email(const std::string& candidate_email);

    bool add_account(const std::string& user_name, const std::string& user_email,
                     const std::string& user_password, std::string* error = nullptr);
    bool delete_account(const std::string& target_email, std::string* error = nullptr);
    bool login(const std::string& target_email, const std::string& target_password);
    int main();

    const std::string& get_name() const;
    const std::string& get_email() const;
    bool is_logged_in() const;
};

#endif // ACCOUNT_HPP