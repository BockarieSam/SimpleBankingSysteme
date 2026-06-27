#include "App.h"
#include <limits>

// When the program starts: load admins first (creating a default one
// if needed), then load all the regular users.
App::App()
{
    bank.loadAdmins();
    bank.ensureDefaultAdmin();
    bank.loadUsers();
}

// If the user typed something that wasn't a number where we expected
// one (e.g. letters instead of digits), cin gets stuck in a "failed"
// state. This resets it and throws away whatever bad text was typed,
// so the program can safely ask again instead of looping forever.
void App::clearInput()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void App::pause()
{
    cout << "\nPress ENTER to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

// Repeatedly asks for a number until the person enters something that
// is both a valid number AND greater than 0 (you can't deposit -50).
double App::readAmount(const string &label)
{
    double amt;

    while (true)
    {
        cout << label;
        if (cin >> amt && amt > 0)
            return amt;

        cout << "Please enter a valid positive number.\n";
        clearInput();
    }
}

// Prints a label, then reads one word of input (no spaces allowed,
// same rule as the rest of this program's text file format).
string App::readLine(const string &label)
{
    string s;
    cout << label;
    cin >> s;
    return s;
}

// ===================================================================
//  MAIN MENU - shown before anyone has logged in
// ===================================================================
void App::run()
{
    int choice;

    do
    {
        cout << "\n=================================================\n"
             << "              WELCOME TO SAM BANK\n"
             << "=================================================\n";
        cout << "1. Signup\n";
        cout << "2. User Login\n";
        cout << "3. Admin Login\n";
        cout << "4. Exit\n";
        cout << "Select an option: ";

        if (!(cin >> choice))
        {
            clearInput();
            continue; // go back to the top of the loop and show the menu again
        }

        if (choice == 1)
        {
            bank.signup();
        }
        else if (choice == 2)
        {
            currentUser = bank.login();
            if (currentUser)
                userMenu(); // only enter the user's menu if login actually worked
        }
        else if (choice == 3)
        {
            currentAdmin = bank.adminLogin();
            if (currentAdmin)
                adminMenu();
        }
        else if (choice != 4)
        {
            cout << "Invalid option.\n";
        }

    } while (choice != 4); // keep looping until the person picks "Exit"

    cout << "\nThank you for banking with SAM BANK. Goodbye!\n";
}

// ===================================================================
//  USER SIDE - everything a logged-in customer can do
// ===================================================================

void App::userMenu()
{
    int c;

    do
    {
        cout << "\n----------------- USER MENU -----------------\n"
             << "Logged in as: " << currentUser->getUsername() << "\n"
             << "-----------------------------------------------\n"
             << "1. Deposit\n"
             << "2. Withdraw\n"
             << "3. Transfer\n"
             << "4. Check Balance\n"
             << "5. Transaction History\n"
             << "6. Change Password\n"
             << "7. Change PIN\n"
             << "8. Download Statement (.txt)\n"
             << "9. Logout\n"
             << "Select an option: ";

        if (!(cin >> c))
        {
            clearInput();
            continue;
        }

        // A switch is just a tidy way of writing many "if c == ..." checks.
        switch (c)
        {
        case 1:
            deposit();
            break;
        case 2:
            withdraw();
            break;
        case 3:
            transfer();
            break;
        case 4:
            showBalance();
            break;
        case 5:
            currentUser->showTransactions();
            break;
        case 6:
            changePassword();
            break;
        case 7:
            changePin();
            break;
        case 8:
            downloadStatement();
            break;
        case 9:
            cout << "Logging out...\n";
            break;
        default:
            cout << "Invalid option.\n";
            break;
        }

    } while (c != 9); // 9 = Logout, so keep showing the menu until then

    currentUser = nullptr; // nobody is logged in anymore
}

void App::deposit()
{
    double amt = readAmount("Amount to deposit: ");
    string pin = readLine("PIN: ");

    // The PIN is an extra safety check before any money actually moves,
    // separate from the password used to log in.
    if (!currentUser->verifyPin(pin))
    {
        cout << "Invalid PIN.\n";
        return;
    }

    currentUser->deposit(amt);
    bank.saveUsers(); // write the new balance to users.txt right away
    cout << "Deposited " << amt << " successfully. New balance: "
         << currentUser->getBalance() << "\n";
}

void App::withdraw()
{
    double amt = readAmount("Amount to withdraw: ");
    string pin = readLine("PIN: ");

    if (!currentUser->verifyPin(pin))
    {
        cout << "Invalid PIN.\n";
        return;
    }

    if (currentUser->withdraw(amt))
    {
        bank.saveUsers();
        cout << "Withdrawal successful. New balance: "
             << currentUser->getBalance() << "\n";
    }
    else
    {
        cout << "Insufficient funds.\n";
    }
}

void App::transfer()
{
    string name = readLine("Recipient username: ");

    if (name == currentUser->getUsername())
    {
        cout << "You cannot transfer money to yourself.\n";
        return;
    }

    User *to = bank.searchUser(name);
    if (!to)
    {
        cout << "Recipient not found.\n";
        return;
    }

    double amt = readAmount("Amount to transfer: ");
    string pin = readLine("PIN: ");

    if (!currentUser->verifyPin(pin))
    {
        cout << "Invalid PIN.\n";
        return;
    }

    if (currentUser->transfer(*to, amt))
    {
        bank.saveUsers();
        cout << "Transfer successful. New balance: "
             << currentUser->getBalance() << "\n";
    }
    else
    {
        cout << "Insufficient funds.\n";
    }
}

void App::showBalance()
{
    cout << "Current balance: " << currentUser->getBalance() << "\n";
}

// Changing a password requires proving you know the CURRENT one first
// (unlike an admin reset, which doesn't need it - see adminResetPassword).
void App::changePassword()
{
    string oldPass = readLine("Current password: ");

    if (!currentUser->login(oldPass))
    {
        cout << "Incorrect current password.\n";
        return;
    }

    string newPass = readLine("New password: ");
    string confirm = readLine("Confirm new password: ");

    if (newPass != confirm)
    {
        cout << "Passwords do not match.\n";
        return;
    }

    currentUser->changePassword(newPass);
    bank.saveUsers();
    cout << "Password updated successfully.\n";
}

void App::changePin()
{
    string pin = readLine("Current PIN: ");

    if (!currentUser->verifyPin(pin))
    {
        cout << "Incorrect PIN.\n";
        return;
    }

    string newPin = readLine("New PIN: ");
    currentUser->changePin(newPin);
    bank.saveUsers();
    cout << "PIN updated successfully.\n";
}

// Saves a copy of this user's statement into the output/ folder,
// named after their username so multiple users don't overwrite
// each other's files.
void App::downloadStatement()
{
    string filename = "output/" + currentUser->getUsername() + "_statement.txt";
    currentUser->saveStatement(filename);
    cout << "Statement saved to " << filename << "\n";
}

// ===================================================================
//  ADMIN SIDE - account management tools for bank staff
// ===================================================================

void App::adminMenu()
{
    int c;

    do
    {
        cout << "\n----------------- ADMIN MENU -----------------\n"
             << "Logged in as admin: " << currentAdmin->getUsername() << "\n"
             << "------------------------------------------------\n"
             << "1. View All Users\n"
             << "2. Total Bank Balance\n"
             << "3. Search User\n"
             << "4. Block User\n"
             << "5. Unblock User\n"
             << "6. Delete User\n"
             << "7. Reset User Password\n"
             << "8. Logout\n"
             << "Select an option: ";

        if (!(cin >> c))
        {
            clearInput();
            continue;
        }

        switch (c)
        {
        case 1:
            adminViewAllUsers();
            break;
        case 2:
            adminTotalBalance();
            break;
        case 3:
            adminSearchUser();
            break;
        case 4:
            adminBlockUser();
            break;
        case 5:
            adminUnblockUser();
            break;
        case 6:
            adminDeleteUser();
            break;
        case 7:
            adminResetPassword();
            break;
        case 8:
            cout << "Logging out...\n";
            break;
        default:
            cout << "Invalid option.\n";
            break;
        }

    } while (c != 8);

    currentAdmin = nullptr;
}

void App::adminViewAllUsers()
{
    bank.listAllUsers();
}

void App::adminTotalBalance()
{
    cout << "Total balance held across all accounts: "
         << bank.totalBankBalance() << "\n";
}

void App::adminSearchUser()
{
    string name = readLine("Username to search: ");
    User *u = bank.searchUser(name);

    if (!u)
    {
        cout << "User not found.\n";
        return;
    }

    cout << "Username : " << u->getUsername() << "\n"
         << "Balance  : " << u->getBalance() << "\n"
         << "Status   : " << (u->isActive() ? "Active" : "Blocked") << "\n"
         << "Txn count: " << u->getTransactionCount() << "\n";
}

void App::adminBlockUser()
{
    string name = readLine("Username to block: ");
    if (bank.blockUser(name))
        cout << "User '" << name << "' has been blocked.\n";
    else
        cout << "User not found.\n";
}

void App::adminUnblockUser()
{
    string name = readLine("Username to unblock: ");
    if (bank.unblockUser(name))
        cout << "User '" << name << "' has been unblocked.\n";
    else
        cout << "User not found.\n";
}

// Deleting an account is permanent, so we ask for a "y/n" confirmation
// before actually doing it.
void App::adminDeleteUser()
{
    string name = readLine("Username to delete: ");
    cout << "Are you sure? This cannot be undone. (y/n): ";
    string confirm;
    cin >> confirm;

    if (confirm != "y" && confirm != "Y")
    {
        cout << "Cancelled.\n";
        return;
    }

    if (bank.deleteUser(name))
        cout << "User '" << name << "' has been deleted.\n";
    else
        cout << "User not found.\n";
}

// An admin can set a brand-new password for a user WITHOUT knowing
// their old one - useful if a customer forgot it and calls support.
void App::adminResetPassword()
{
    string name = readLine("Username: ");
    string newPass = readLine("New password for this user: ");

    if (bank.resetUserPassword(name, newPass))
        cout << "Password reset successfully.\n";
    else
        cout << "User not found.\n";
}
