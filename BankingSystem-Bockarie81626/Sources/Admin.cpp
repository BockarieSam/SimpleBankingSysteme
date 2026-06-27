#include "Admin.h"

// "Empty" admin - only used as a temporary placeholder while loading
// admins from the file one at a time.
Admin::Admin() {}

Admin::Admin(string u, string p) : username(u), password(p) {}

string Admin::getUsername() const {
    return username;
}

// Simply checks if the typed password matches the stored one.
bool Admin::login(string p) const {
    return password == p;
}

void Admin::changePassword(const string &newPass) {
    password = newPass;
}

// Saves this admin as one line: "username password"
void Admin::save(ofstream &file) const {
    file << username << " " << password << "\n";
}

// Reads one admin record from the file.
// The >> operator automatically skips whitespace/newlines and stops
// reading as soon as it hits the next space, so this naturally reads
// "username" then "password" as two separate words.
bool Admin::loadFromFile(ifstream &file, Admin &outAdmin) {
    string u, p;

    // If there's nothing left to read, (file >> u >> p) becomes false
    // and we return false to tell the caller "no more admins".
    if (!(file >> u >> p))
        return false;

    outAdmin = Admin(u, p);
    return true;
}
