# SAM BANK — Console Banking System

A C++ console banking application with separate **User** and **Admin**
roles, full account persistence (including balances and transaction
history), and basic account-management features.

## What's new compared to the original version

**1. Balances and history are now actually saved, not just account info**
   - `users.txt` used to only reliably store username/password/PIN — now
     every line also stores the current **balance**, an **active/blocked
     status flag**, and the full **transaction history** (type, amount,
     timestamp) for that account, so nothing is lost between runs.

**2. New Admin role (`admin.txt`)**
   - A separate `Admin` class and `admin.txt` file store administrator
     accounts, independent from regular users.
   - On first run, a default admin is auto-created:
     - Username: `admin`
     - Password: `admin123`
     (you should change this once logged in — there's a quick way to do
     that described below).
   - Admin menu features:
     1. View all users (username, balance, status, transaction count)
     2. View total balance held across the whole bank
     3. Search for a specific user
     4. Block a user's account
     5. Unblock a user's account
     6. Delete a user's account
     7. Reset a user's password

**3. New user features**
   - Change password (asks for the current password first)
   - Change PIN
   - Download a personal account statement to a `.txt` file
     (`output/<username>_statement.txt`)
   - Transaction history now includes a timestamp for every entry
   - Signup now checks for duplicate usernames and requires password
     confirmation
   - Login is blocked for accounts an admin has marked inactive

**4. General robustness fixes**
   - Invalid (non-numeric) menu input no longer crashes/loops the program
   - Deposit/withdraw/transfer amounts must be valid positive numbers
   - You can no longer transfer money to your own account
   - All amounts, statuses, and history are written to disk immediately
     after every change, so closing the app never loses data

## File overview

```
include/        Admin.h  App.h  BankSystem.h  Transaction.h  User.h
Sources/         Admin.cpp App.cpp BankSystem.cpp Transaction.cpp User.cpp
main.cpp
users.txt        created automatically — one line per user account
admin.txt        created automatically — one line per admin account
output/          statement .txt files are saved here
```

### Data file formats (plain text, space-separated)

`users.txt` — one block per user:
```
username password pin balance active transactionCount
type amount timestamp     <- repeated transactionCount times
```

`admin.txt` — one line per admin:
```
username password
```

## Building

### Using g++ directly
```
g++ -std=c++17 -Wall -Iinclude main.cpp Sources/*.cpp -o bankapp
./bankapp
```

### Using Code::Blocks
Open `BankingSystem-Bockarie81626.cbp` and build/run as usual — the
project file has already been updated to include the new `Admin`
source files.

## Notes / limitations
- Usernames and passwords cannot contain spaces (the data file uses
  whitespace as a separator) — this matches the original design.
- There's no password masking on the console (input is shown as you
  type), which is a normal limitation of a plain standard-library
  console app without an extra terminal library.
