#ifndef BANKSYSTEM_H
#define BANKSYSTEM_H

#include <vector>
#include <algorithm>
#include "User.h"

using namespace std;

/**
 * @class BankSystem
 * @brief Manages bank operations including user registration, login, and user management
 *
 * The BankSystem class provides:
 * - User account creation (signup)
 * - User authentication (login)
 * - User search functionality
 * - Persistent storage of user data
 */
class BankSystem {
private:
    vector<User> users;  ///< Vector storing all registered users

public:
    /// Load all users from persistent storage (users.txt file)
    void loadUsers();

    /// Save all users to persistent storage
    void saveUsers();

    /// Register a new user account
    void signup();

    /// Authenticate and login a user
    /// @return Pointer to authenticated User object, or nullptr if login fails
    User* login();

    /// Search for a user by username
    /// @param name Username to search for
    /// @return Pointer to User if found, nullptr otherwise
    User* searchUser(const string &name);
};

#endif
