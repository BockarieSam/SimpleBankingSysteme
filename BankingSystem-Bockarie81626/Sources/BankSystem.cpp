#include "BankSystem.h"

// Reads users.txt and rebuilds the in-memory list of users.
// Called once when the program starts.
void BankSystem::loadUsers() {
    users.clear();

    ifstream file(usersFile);
    if (!file)
        return;   // file doesn't exist yet (e.g. first run) - nothing to load

    User temp;
    // Keep asking User::loadFromFile for "the next user" until it
    // tells us there isn't one (it returns false at end of file).
    while (User::loadFromFile(file, temp))
        users.push_back(temp);
}

// Rewrites users.txt from scratch using whatever is currently in memory.
// We call this every time something changes (deposit, withdraw, signup,
// block, etc.) so the file is always up to date.
void BankSystem::saveUsers() {
    ofstream file(usersFile);

    for (auto &u : users)
        u.save(file);
}

void BankSystem::loadAdmins() {
    admins.clear();

    ifstream file(adminFile);
    if (!file)
        return;

    Admin temp;
    while (Admin::loadFromFile(file, temp))
        admins.push_back(temp);
}

void BankSystem::saveAdmins() {
    ofstream file(adminFile);

    for (auto &a : admins)
        a.save(file);
}

// If there are no admin accounts at all (admin.txt missing or empty),
// create one default admin so the program is never "locked out".
void BankSystem::ensureDefaultAdmin() {
    if (admins.empty()) {
        admins.push_back(Admin("admin", "admin123"));
        saveAdmins();

        cout << "[First run] A default admin account was created.\n"
             << "            Username: admin   Password: admin123\n"
             << "            Please change this password after logging in.\n\n";
    }
}

// Goes through every existing user and checks if any of them already
// has this username.
bool BankSystem::usernameExists(const string &name) const {
    for (auto &u : users) {
        if (u.getUsername() == name)
            return true;
    }
    return false;
}

// Asks the person for new account details, checks they make sense,
// then creates the account and immediately saves it to disk.
void BankSystem::signup() {
    string u, p, confirm, pi;

    cout << "Choose a username: ";
    cin >> u;

    if (usernameExists(u)) {
        cout << "That username is already taken. Try logging in instead.\n";
        return;
    }

    cout << "Choose a password: ";
    cin >> p;

    cout << "Confirm password: ";
    cin >> confirm;

    if (p != confirm) {
        cout << "Passwords do not match. Signup cancelled.\n";
        return;
    }

    cout << "Choose a 4-digit PIN: ";
    cin >> pi;

    users.push_back(User(u, p, pi));
    saveUsers();

    cout << "Account created successfully! You can now log in.\n";
}

// Asks for username + password and checks them against every stored
// user. Returns a pointer to the matching user so the App class can
// keep using it for the rest of that login session.
User* BankSystem::login() {
    string u, p;

    cout << "Username: ";
    cin >> u;

    cout << "Password: ";
    cin >> p;

    for (auto &user : users) {
        if (user.getUsername() == u && user.login(p)) {
            if (!user.isActive()) {
                cout << "This account has been blocked by an administrator.\n";
                return nullptr;
            }
            return &user;   // success - hand back a pointer to this exact account
        }
    }

    cout << "Invalid username or password.\n";
    return nullptr;
}

// Same idea as login(), but for admin accounts.
Admin* BankSystem::adminLogin() {
    string u, p;

    cout << "Admin Username: ";
    cin >> u;

    cout << "Admin Password: ";
    cin >> p;

    for (auto &admin : admins) {
        if (admin.getUsername() == u && admin.login(p))
            return &admin;
    }

    cout << "Invalid admin credentials.\n";
    return nullptr;
}

// Looks through the list of users and returns a pointer to the one
// with this username, or nullptr if nobody matches.
// Used for transfers ("who am I sending money to?") and by the admin
// menu ("which account do I want to look up/block/delete?").
User* BankSystem::searchUser(const string &name) {
    for (auto &u : users) {
        if (u.getUsername() == name)
            return &u;
    }
    return nullptr;
}

// Prints a simple table of every user: name, balance, blocked status,
// and how many transactions they have.
void BankSystem::listAllUsers() const {
    cout << "\n--------------------------------------------------------------\n";
    cout << " USERNAME            BALANCE         STATUS        TXN COUNT\n";
    cout << "--------------------------------------------------------------\n";

    if (users.empty())
        cout << "No registered users yet.\n";

    for (auto &u : users) {
        cout.width(20);
        cout << left << u.getUsername();
        cout.width(16);
        cout << left << u.getBalance();
        cout.width(14);
        cout << left << (u.isActive() ? "Active" : "Blocked");
        cout << u.getTransactionCount() << "\n";
    }

    cout << "--------------------------------------------------------------\n";
}

// Adds up every user's balance to get the total amount of money the
// bank is currently holding.
double BankSystem::totalBankBalance() const {
    double total = 0;
    for (auto &u : users)
        total += u.getBalance();
    return total;
}

bool BankSystem::blockUser(const string &name) {
    User *u = searchUser(name);
    if (!u) return false;        // no such user - nothing to do

    u->setActive(false);
    saveUsers();                 // remember this change on disk
    return true;
}

bool BankSystem::unblockUser(const string &name) {
    User *u = searchUser(name);
    if (!u) return false;

    u->setActive(true);
    saveUsers();
    return true;
}

// Removes a user completely. We search for the user's position in
// the list "by hand" (a simple loop with an index) so it's easy to
// follow, then erase that position.
bool BankSystem::deleteUser(const string &name) {
    for (size_t i = 0; i < users.size(); i++) {
        if (users[i].getUsername() == name) {
            users.erase(users.begin() + i);
            saveUsers();
            return true;
        }
    }
    return false;   // no user with that name was found
}

bool BankSystem::resetUserPassword(const string &name, const string &newPass) {
    User *u = searchUser(name);
    if (!u) return false;

    u->adminResetPassword(newPass);
    saveUsers();
    return true;
}
