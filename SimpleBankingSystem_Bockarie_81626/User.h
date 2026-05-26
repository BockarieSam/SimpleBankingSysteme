#ifndef USER_H
#define USER_H

#include <iostream>
#include <vector>
#include <fstream>
#include "Transaction.h"

using namespace std;

/**
 * @class User
 * @brief Represents a bank user account with authentication and balance management
 * 
 * The User class manages user account information including:
 * - Authentication (username, password, PIN)
 * - Account balance and transactions
 * - Deposit, withdrawal, and transfer operations
 */
class User {
private:
    string username;       ///< User's unique username
    string password;       ///< User's password for login authentication
    string pin;            ///< User's PIN for transaction verification
    double balance;        ///< Current account balance
    vector<Transaction> transactions; ///< History of all transactions

public:
    /// Default constructor - initializes balance to 0
    User();
    
    /// Constructor with parameters
    /// @param u Username
    /// @param p Password
    /// @param pi PIN
    User(string u, string p, string pi);

    /// Get the username of the user
    /// @return Username string
    string getUsername() const;

    /// Authenticate user with password
    /// @param p Password to verify
    /// @return true if password matches, false otherwise
    bool login(string p) const;
    
    /// Verify PIN for transaction authorization
    /// @param p PIN to verify
    /// @return true if PIN matches, false otherwise
    bool verifyPin(string p) const;

    /// Get current account balance
    /// @return Current balance amount
    double getBalance() const;

    /// Deposit money into the account
    /// @param amt Amount to deposit (must be positive)
    void deposit(double amt);

    /// Withdraw money from the account
    /// @param amt Amount to withdraw
    /// @return true if withdrawal successful, false if insufficient funds
    bool withdraw(double amt);

    /// Transfer money to another user
    /// @param to Reference to recipient user
    /// @param amt Amount to transfer
    /// @return true if transfer successful, false if insufficient funds
    bool transfer(User &to, double amt);

    /// Display all transactions for this user
    void showTransactions() const;

    /// Save user data to file stream
    /// @param file Output file stream to write user data
    void save(ofstream &file) const;
};

#endif
