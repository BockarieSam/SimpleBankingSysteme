#include "App.h"

/// Constructor - loads user data from persistent storage
App::App()
{
    bank.loadUsers();
}

/// Main application loop - displays main menu and handles user choices
void App::run()
{
    int choice;

    do
    {
        // Display welcome banner and main menu
        cout << "=================================================\n"
            << "            WELCOME TO SAM BANK\n"
            << "=================================================\n";
        cout << "Please select an option:\n";
        cout << "1.Signup\n";
        cout << "2.Login\n";
        cout << "3.Exit\n";
        cout << "Enter your choice: ";

        cin >> choice;

        if (choice == 1)
        {
            // Handle new account registration
            bank.signup();
        }
        else if (choice == 2)
        {
            // Authenticate user and display user menu if successful
            currentUser = bank.login();

            if (currentUser)
                userMenu();
        }

    } while (choice != 3);  // Exit when choice is 3
}

/// Display user menu with banking operations after successful login
void App::userMenu()
{
    int c;

    do
    {
        // Display user menu options
        cout << "\n--- MENU ---\n";
        cout << "1.Deposit\n";
        cout << "2.Withdraw\n";
        cout << "3.Transfer\n";
        cout << "4.Balance\n";
        cout << "5.Transactions\n";
        cout << "6.Logout\n";
        cout << "Enter your choice: ";

        cin >> c;

        // Handle selected operation
        if (c == 1)
            deposit();
        else if (c == 2)
            withdraw();
        else if (c == 3)
            transfer();
        else if (c == 4)
            // Display current account balance
            cout << "Balance: "
                 << currentUser->getBalance()
                 << endl;
        else if (c == 5)
            // Display transaction history
            currentUser->showTransactions();

    } while (c != 6);  // Logout when choice is 6
    
    // Save all user data to file when logging out
    bank.saveUsers();
}

/// Handle deposit operation with PIN verification
void App::deposit()
{
    double amt;
    string pin;

    cout << "Amount: ";
    cin >> amt;

    cout << "PIN: ";
    cin >> pin;

    // Verify PIN before processing deposit
    if (currentUser->verifyPin(pin))
    {
        currentUser->deposit(amt);
        cout << "Deposited!\n";
    }
    else
    {
        cout << "Invalid PIN\n";
    }
}

/// Handle withdrawal operation with PIN verification and balance check
void App::withdraw()
{
    double amt;
    string pin;

    cout << "Amount: ";
    cin >> amt;

    cout << "PIN: ";
    cin >> pin;

    // Verify PIN before processing withdrawal
    if (currentUser->verifyPin(pin))
    {
        // Check if withdrawal is successful (sufficient funds)
        if (currentUser->withdraw(amt))
            cout << "Success\n";
        else
            cout << "Insufficient funds\n";
    }
}

/// Handle transfer operation with recipient validation, PIN verification, and balance check
void App::transfer()
{
    string name, pin;
    double amt;

    cout << "Recipient: ";
    cin >> name;

    // Search for recipient user
    User *to = bank.searchUser(name);

    // Check if recipient exists
    if (!to)
    {
        cout << "User not found\n";
        return;
    }

    cout << "Amount: ";
    cin >> amt;

    cout << "PIN: ";
    cin >> pin;

    // Verify PIN before processing transfer
    if (currentUser->verifyPin(pin))
    {
        // Check if transfer is successful (sufficient funds)
        if (currentUser->transfer(*to, amt))
            cout << "Transfer successful\n";
        else
            cout << "Insufficient funds\n";
    }
}
