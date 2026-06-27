#ifndef ADMIN_H
#define ADMIN_H

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// An Admin is a staff account that can manage regular Users:
// view them all, block/unblock them, delete them, reset passwords,
// and see the total amount of money in the whole bank.
// Admins are completely separate from regular Users and are stored
// in their own file, admin.txt.
class Admin {
private:
    string username;
    string password;

public:
    Admin();                       // makes an "empty" admin (used when reading from file)
    Admin(string u, string p);     // makes a real admin with a username/password

    string getUsername() const;
    bool login(string p) const;    // true if the given password matches
    void changePassword(const string &newPass);

    // Writes "username password" as one line into the given file.
    void save(ofstream &file) const;

    // Reads one "username password" line from the file into outAdmin.
    // Returns false once there is nothing left to read (end of file).
    static bool loadFromFile(ifstream &file, Admin &outAdmin);
};

#endif
