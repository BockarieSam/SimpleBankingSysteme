# Simple Banking System

## Overview

The Simple Banking System is a C++ console-based application that simulates basic banking operations. It allows users to create accounts, manage their finances, and perform standard banking transactions.

## Project Structure

### Class Hierarchy and Components

#### 1. **Transaction Class** (`Transaction.h` / `Transaction.cpp`)
Represents a single financial transaction in the system.

**Key Features:**
- Transaction type (Deposit, Withdraw, TransferIn, TransferOut)
- Transaction amount
- String conversion method for display

**Methods:**
- `Transaction(string t, double a)` - Constructor with type and amount
- `toString()` - Returns formatted transaction string

---

#### 2. **User Class** (`User.h` / `User.cpp`)
Represents a bank user account with authentication and balance management.

**Key Features:**
- User credentials (username, password, PIN)
- Account balance tracking
- Transaction history
- Authentication and authorization

**Private Members:**
- `username` - Unique user identifier
- `password` - Login credential
- `pin` - Transaction authorization credential
- `balance` - Current account balance
- `transactions` - Vector of all transactions

**Public Methods:**
- `User()` - Default constructor
- `User(string u, string p, string pi)` - Constructor with credentials
- `getUsername()` - Retrieve username
- `login(string p)` - Verify password
- `verifyPin(string p)` - Verify PIN for transactions
- `getBalance()` - Get current balance
- `deposit(double amt)` - Add money to account
- `withdraw(double amt)` - Remove money from account (with validation)
- `transfer(User &to, double amt)` - Transfer funds to another user
- `showTransactions()` - Display transaction history
- `save(ofstream &file)` - Persist user data to file

---

#### 3. **BankSystem Class** (`BankSystem.h` / `BankSystem.cpp`)
Manages bank operations including user registration and authentication.

**Key Features:**
- User account creation
- User authentication and login
- User search and management
- Persistent data storage

**Private Members:**
- `users` - Vector storing all registered users

**Public Methods:**
- `loadUsers()` - Load users from "users.txt" file
- `saveUsers()` - Save all users to "users.txt" file
- `signup()` - Register a new user account
- `login()` - Authenticate and login a user
- `searchUser(const string &name)` - Find user by username

---

#### 4. **App Class** (`App.h` / `App.cpp`)
Main application controller that manages the user interface and coordinates banking operations.

**Key Features:**
- Main application loop
- User menu management
- Banking operation handlers
- Session management

**Private Members:**
- `bank` - BankSystem instance
- `currentUser` - Pointer to logged-in user

**Public Methods:**
- `App()` - Constructor (loads user data)
- `run()` - Main application loop with main menu
- `userMenu()` - Display user menu after login
- `deposit()` - Handle deposit transactions
- `withdraw()` - Handle withdrawal transactions
- `transfer()` - Handle money transfer operations

---

## Features

### User Management
- **Signup**: Create new accounts with username, password, and PIN
- **Login**: Authenticate existing users with username and password
- **User Search**: Find users by username for transfers

### Banking Operations
- **Deposit**: Add funds to account (requires PIN verification)
- **Withdraw**: Remove funds from account (checks balance, requires PIN)
- **Transfer**: Send money to another user (requires PIN, checks balance)
- **Balance Inquiry**: Check current account balance
- **Transaction History**: View all account transactions

### Data Persistence
- User data is saved to `users.txt` file
- Data is loaded on application startup
- Changes are persisted when logging out

## File Format

### users.txt
Storage format for user accounts:
```
username password pin balance
username password pin balance
...
```

Example:
```
john secret1 1234 5000.0
jane pass123 5678 3500.50
```

## Security Features

- **Password Authentication**: Required for login
- **PIN Verification**: Required for all transactions (deposit, withdrawal, transfer)
- **Balance Validation**: Prevents overdrafts and invalid transactions
- **Recipient Verification**: Checks if transfer recipient exists before processing

## How to Use

### Running the Application
1. Compile the project (requires C++11 or later):
   ```bash
   g++ -std=c++11 *.cpp -o banking_system
   ```

2. Run the executable:
   ```bash
   ./banking_system
   ```

### Main Menu
```
=================================================
            WELCOME TO SAM BANK
=================================================
Please select an option:
1. Signup
2. Login
3. Exit
```

### User Menu (After Login)
```
--- MENU ---
1. Deposit
2. Withdraw
3. Transfer
4. Balance
5. Transactions
6. Logout
```

### Sample Operations

**Creating an Account:**
- Select option 1 (Signup)
- Enter username, password, and PIN
- Account is created with $0 balance

**Depositing Money:**
- Login to your account
- Select option 1 (Deposit)
- Enter amount and verify with PIN
- Balance is updated

**Withdrawing Money:**
- Login to your account
- Select option 2 (Withdraw)
- Enter amount and verify with PIN
- Transaction is processed if sufficient funds available

**Transferring Funds:**
- Login to your account
- Select option 3 (Transfer)
- Enter recipient username
- Enter amount and verify with PIN
- Both users' transaction histories are updated

## Technical Details

### Dependencies
- `iostream` - Standard I/O operations
- `vector` - Dynamic array for storing users and transactions
- `fstream` - File input/output for data persistence
- `algorithm` - Standard library algorithms (find_if)
- `string` - String manipulation

### Data Types
- `string` - User credentials and transaction types
- `double` - Monetary amounts
- `vector<User>` - Collection of user accounts
- `vector<Transaction>` - Transaction history per user

### Design Patterns
- **Encapsulation**: Private members with public getters/setters
- **Composition**: App contains BankSystem, User contains Transactions
- **Pointer Usage**: Login/search returns pointers for efficiency

## Limitations and Future Enhancements

### Current Limitations
- Single-threaded console application
- No encryption of passwords or PINs
- Simple file-based storage (not a real database)
- No overdraft protection options
- Limited error handling
- No transaction reversal/cancellation
- No interest calculation

### Potential Enhancements
- Implement database instead of file storage
- Add password encryption and hashing
- Implement transaction reversal
- Add checking/savings account types
- Add interest rate calculations
- Implement account locking after failed login attempts
- Add transaction timestamps
- Implement multiple currency support
- Add graphical user interface
- Add account statement generation

## Author
Created by Bockarie (ID: 81626)

## Version
1.0 - Initial Release

## License
This project is provided as-is for educational purposes.
