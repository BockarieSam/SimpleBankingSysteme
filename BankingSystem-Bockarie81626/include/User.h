#ifndef USER_H
#define USER_H

#include <iostream>
#include <vector>
#include <fstream>
#include "Transaction.h"

using namespace std;

// A User represents one customer's bank account: their login details,
// their current balance, whether an admin has blocked them, and the
// full list of things that have happened to the account (Transactions).
class User {
private:
    string username;
    string password;
    string pin;                       // a short PIN, double-checked before money moves
    double balance;
    bool active;                      // false = this account has been blocked by an admin
    vector<Transaction> transactions; // history of deposits/withdrawals/transfers

public:
    User();                            // makes an "empty" user (used when reading from file)
    User(string u, string p, string pi);

    //simple getters: just read a value, never change anything
    string getUsername() const;
    double getBalance() const;
    bool isActive() const;
    int getTransactionCount() const;

    // ----- checking credentials -----
    bool login(string p) const;       // true if password matches
    bool verifyPin(string p) const;   // true if PIN matches

    // ----- moving money -----
    void deposit(double amt);
    bool withdraw(double amt);            // false if there isn't enough money
    bool transfer(User &to, double amt);  // moves money from this user to "to"

    // ----- changing account settings -----
    void changePassword(const string &newPass);
    void changePin(const string &newPin);
    // used by the admin to block/unblock
    void setActive(bool status);
    void adminResetPassword(const string &newPass);

    // ----- viewing history -----
    void showTransactions() const;                 // prints history to the screen
    void saveStatement(const string &filename) const; // writes history to a .txt file

    // ----- saving / loading from users.txt -----
    // Writes everything about this user as one line, followed by one
    // extra line per transaction. This is what makes the BALANCE and
    // the full HISTORY survive closing and reopening the program -
    // not just the username/password.
    void save(ofstream &file) const;

    // Reads one complete user record (account info + balance +
    // transaction history) from the file into outUser.
    // Returns false once there's nothing left to read.
    static bool loadFromFile(ifstream &file, User &outUser);
};

#endif
