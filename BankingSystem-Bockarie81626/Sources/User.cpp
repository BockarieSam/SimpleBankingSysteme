#include "User.h"

// "Empty" user - only used briefly while loading users from the file.
User::User() : balance(0), active(true) {}

// A brand-new account always starts at balance 0 and active (not blocked).
User::User(string u, string p, string pi)
    : username(u), password(p), pin(pi), balance(0), active(true) {}

string User::getUsername() const {
    return username;
}

double User::getBalance() const {
    return balance;
}

bool User::isActive() const {
    return active;
}

int User::getTransactionCount() const {
    return (int)transactions.size();
}

bool User::login(string p) const {
    return password == p;
}

bool User::verifyPin(string p) const {
    return pin == p;
}

// Adding money is simple: increase the balance and remember
//it happened.
void User::deposit(double amt) {
    balance += amt;
    transactions.push_back(Transaction("Deposit", amt, Transaction::getCurrentTimestamp()));
}

// Taking money out only works if there's enough in the account.
bool User::withdraw(double amt) {
    if (amt > balance)
        return false;   // not enough money - tell the caller it failed

    balance -= amt;
    transactions.push_back(Transaction("Withdraw", amt, Transaction::getCurrentTimestamp()));

    return true;        // success
}

// Moving money to another account: take it from "this" user and give
// it to "to". Both users get a transaction recorded so each of them
// can see it in their own history.
bool User::transfer(User &to, double amt) {
    if (amt > balance)
        return false;

    balance -= amt;
    to.balance += amt;

    // Use the SAME timestamp for both sides, since it's really one event
    // happening at one moment, just seen from two different accounts.
    string ts = Transaction::getCurrentTimestamp();
    transactions.push_back(Transaction("TransferOut->" + to.username, amt, ts));
    to.transactions.push_back(Transaction("TransferIn<-" + username, amt, ts));

    return true;
}

void User::changePassword(const string &newPass) {
    password = newPass;
}

void User::changePin(const string &newPin) {
    pin = newPin;
}

// Used by the BankSystem when an admin blocks/unblocks this account.
void User::setActive(bool status) {
    active = status;
}

// Used by an admin to reset a user's password without needing to
// know the old one (a normal user has to prove they know the old
// password first - see App::changePassword).
void User::adminResetPassword(const string &newPass) {
    password = newPass;
}

// Prints every past transaction to the screen, oldest first.
void User::showTransactions() const {
    cout << "\n--------------- TRANSACTION HISTORY ---------------\n";

    if (transactions.empty()) {
        cout << "No transactions yet.\n";
    } else {
        for (auto &t : transactions)
            cout << t.toString() << endl;
    }

    cout << "-----------------------------------------------------\n";
}

// Writes the same information as showTransactions(), but to a .txt
// file instead of the screen, so the user can keep a copy.
void User::saveStatement(const string &filename) const {
    ofstream out(filename);

    out << "ACCOUNT STATEMENT\n";
    out << "Username : " << username << "\n";
    out << "Balance  : " << balance << "\n";
    out << "-----------------------------------------------------\n";

    for (auto &t : transactions)
        out << t.toString() << "\n";

    out << "-----------------------------------------------------\n";
    out << "Generated on " << Transaction::getCurrentTimestamp() << "\n";
}

// Writes this user's full record as plain text:
//   line 1: username password pin balance active transactionCount
//   then one line per transaction: type amount timestamp
//
// Storing balance/active/transactionCount here (not just username,
// password and pin) is exactly what lets the program "remember"
// how much money is in the account the next time it's opened.
void User::save(ofstream &file) const {
    file << username << " "
         << password << " "
         << pin << " "
         << balance << " "
         << (active ? 1 : 0) << " "
         << transactions.size() << "\n";

    for (auto &t : transactions)
        // If a transaction somehow has no timestamp, write "-" instead
        // of leaving it blank, so the file format always has exactly
        // 3 words per transaction line.
        file << t.type << " " << t.amount << " "
             << (t.timestamp.empty() ? "-" : t.timestamp) << "\n";
}

// Reads one user record back out of the file, in exactly the same
// order it was written in by save() above.
bool User::loadFromFile(ifstream &file, User &outUser) {
    string u, p, pi;
    double bal;
    int act, tcount;

    // Try to read the first line's 6 values. If the file has nothing
    // left (we reached the end), this becomes false and we stop.
    if (!(file >> u >> p >> pi >> bal >> act >> tcount))
        return false;

    outUser = User(u, p, pi);
    outUser.balance = bal;
    outUser.active = (act != 0);
    outUser.transactions.clear();

    // Now read exactly "tcount" transaction lines that belong to this user.
    for (int i = 0; i < tcount; i++) {
        string type, ts;
        double amt;
        file >> type >> amt >> ts;
        outUser.transactions.push_back(Transaction(type, amt, ts));
    }

    return true;
}
