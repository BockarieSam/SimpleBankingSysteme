#ifndef APP_H
#define APP_H

#include "BankSystem.h"

/**
 * @class App
 * @brief Main application controller for the banking system
 *
 * Manages the user interface and coordinates between the bank system
 * and user interactions. Handles the main menu, user authentication,
 * and banking operations.
 */
class App {
private:
    BankSystem bank;           ///< The bank system instance
    User* currentUser = nullptr;  ///< Pointer to currently logged-in user

public:
    /// Constructor - initializes the application
    App();

    /// Main application loop - displays main menu and handles user choices
    void run();

    /// Display user menu after successful login
    void userMenu();

    /// Handle deposit operation
    void deposit();

    /// Handle withdrawal operation
    void withdraw();

    /// Handle transfer operation
    void transfer();
};

#endif
