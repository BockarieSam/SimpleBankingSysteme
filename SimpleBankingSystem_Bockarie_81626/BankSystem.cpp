#include "BankSystem.h"

/// Load all users from the users.txt file
/// File format: username password pin balance
void BankSystem::loadUsers() {
    ifstream file("users.txt");

    string u, p, pi;  // Username, password, PIN
    double b;         // Balance

    // Read each line containing user data
    while (file >> u >> p >> pi >> b) {
        User user(u, p, pi);
        users.push_back(user);
    }
}

/// Save all users to the users.txt file
void BankSystem::saveUsers() {
    ofstream file("users.txt");

    // Write each user's data to the file
    for (auto &u : users)
        u.save(file);
}

/// Register a new user account with provided credentials
void BankSystem::signup() {
    string u, p, pi;  // Username, password, PIN

    cout << "Username: ";
    cin >> u;

    cout << "Password: ";
    cin >> p;

    cout << "PIN: ";
    cin >> pi;

    // Create new user and add to users vector
    users.push_back(User(u, p, pi));

    // Persist the new user to file
    saveUsers();

    cout << "Account created!\n";
}

/// Authenticate a user with username and password
User* BankSystem::login() {
    string u, p;  // Username and password

    cout << "Username: ";
    cin >> u;

    cout << "Password: ";
    cin >> p;

    // Search for user with matching username and password
    for (auto &user : users) {
        if (user.getUsername() == u && user.login(p))
            return &user;  // Return pointer to authenticated user
    }

    cout << "Invalid login\n";

    return nullptr;  // Authentication failed
}

/// Search for a user by username
User* BankSystem::searchUser(const string &name) {
    // Use find_if algorithm to locate user with matching username
    auto it = find_if(users.begin(), users.end(),
        [&](User &u) {
            return u.getUsername() == name;
        });

    // Return pointer to user if found
    if (it != users.end())
        return &(*it);

    return nullptr;  // User not found
}
