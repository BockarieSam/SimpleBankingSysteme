#ifndef APP_H
#define APP_H

#include "BankSystem.h"

// App is the "front of the bank" - everything the person actually
// sees and types. It shows menus, reads what the user typed, and
// then asks BankSystem to do the real work (find a user, move money,
// block an account, etc). App never edits the text files directly.
class App
{
private:
    BankSystem bank;               // the "back office" that knows about all accounts
    User *currentUser = nullptr;   // who is currently logged in as a normal user (if anyone)
    Admin *currentAdmin = nullptr; // who is currently logged in as an admin (if anyone)

    // ----- small reusable helpers, used all over the menus below -----
    static double readAmount(const string &label); // keeps asking until a valid positive number is typed
    static string readLine(const string &label);   // prints a label, then reads one word of text
    static void clearInput();                      // recovers from bad/invalid keyboard input
    static void pause();                           // "press ENTER to continue" (not currently used by every menu, but available)

public:
    App(); // loads admin.txt and users.txt as soon as the program starts

    void run(); // the very first menu: signup / login / admin login / exit

    // ----- things a logged-in regular user can do -----
    void userMenu();
    void deposit();
    void withdraw();
    void transfer();
    void showBalance();
    void changePassword();
    void changePin();
    void downloadStatement();

    // ----- things a logged-in admin can do -----
    void adminMenu();
    void adminViewAllUsers();
    void adminTotalBalance();
    void adminSearchUser();
    void adminBlockUser();
    void adminUnblockUser();
    void adminDeleteUser();
    void adminResetPassword();
};

#endif
