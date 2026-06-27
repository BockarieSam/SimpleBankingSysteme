#ifndef BANKSYSTEM_H
#define BANKSYSTEM_H

#include <vector>
#include <algorithm>
#include <string>
#include "User.h"
#include "Admin.h"

using namespace std;

// BankSystem is the "manager" class. It keeps the list of every User
// and every Admin in memory, and knows how to load/save them from/to
// the two text files (users.txt and admin.txt). The App class (the
// menus) talks to BankSystem whenever it needs to find, create, or
// change an account - it never touches the text files directly.
class BankSystem {
private:
    vector<User> users;
    vector<Admin> admins;

    const string usersFile = "users.txt";
    const string adminFile = "admin.txt";

public:
    // ----- loading/saving the two data files -----
    void loadUsers();
    void saveUsers();
    void loadAdmins();
    void saveAdmins();

    // If admin.txt is empty (e.g. very first time the program runs),
    // this creates one default admin so there's always a way to log
    // in as an administrator.
    void ensureDefaultAdmin();

    // ----- account creation / login -----
    bool usernameExists(const string &name) const;
    void signup();
    User* login();
    Admin* adminLogin();

    // Finds a user by username, or returns nullptr if not found.
    User* searchUser(const string &name);

    // ----- things only an admin is allowed to do -----
    void listAllUsers() const;
    double totalBankBalance() const;
    bool blockUser(const string &name);
    bool unblockUser(const string &name);
    bool deleteUser(const string &name);
    bool resetUserPassword(const string &name, const string &newPass);
};

#endif
