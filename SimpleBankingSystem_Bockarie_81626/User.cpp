#include "User.h"

/// Default constructor - initializes balance to 0
User::User() : balance(0) {}

/// Constructor with initialization of username, password, PIN, and balance
User::User(string u, string p, string pi)
    : username(u), password(p), pin(pi), balance(0) {}

/// Returns the username of this user
string User::getUsername() const {
    return username;
}

/// Verifies if the provided password matches the stored password
bool User::login(string p) const {
    return password == p;
}

/// Verifies if the provided PIN matches the stored PIN
bool User::verifyPin(string p) const {
    return pin == p;
}

/// Returns the current account balance
double User::getBalance() const {
    return balance;
}

/// Deposits money into the account and records the transaction
void User::deposit(double amt) {
    balance += amt;
    transactions.push_back(Transaction("Deposit", amt));
}

/// Attempts to withdraw money from the account
/// Checks if sufficient funds are available before processing
bool User::withdraw(double amt) {
    if (amt > balance)
        return false;  // Insufficient funds

    balance -= amt;
    transactions.push_back(Transaction("Withdraw", amt));

    return true;  // Withdrawal successful
}

/// Transfers money to another user
/// Updates both users' balances and records transactions for both parties
bool User::transfer(User &to, double amt) {
    if (amt > balance)
        return false;  // Insufficient funds

    // Deduct from sender, add to recipient
    balance -= amt;
    to.balance += amt;

    // Record transaction for both users
    transactions.push_back(Transaction("TransferOut", amt));
    to.transactions.push_back(Transaction("TransferIn", amt));

    return true;  // Transfer successful
}

/// Displays all transactions for this user in console
void User::showTransactions() const {
    cout << "\n--- Transactions ---\n";

    // Iterate through all transactions and print them
    for (auto &t : transactions) {
        cout << t.type << " : " << t.amount << endl;
    }
}

/// Saves user data to a file in the format: username password pin balance
void User::save(ofstream &file) const {
    file << username << " "
         << password << " "
         << pin << " "
         << balance << "\n";
}
