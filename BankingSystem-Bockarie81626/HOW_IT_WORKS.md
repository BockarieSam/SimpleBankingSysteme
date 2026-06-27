# How This Program Works (plain-language walkthrough)

This explains the program class by class, in the order you'd want to
explain it if presenting or defending it.

## The big picture

There are 5 classes, each with one clear job:

| Class         | Job                                                              |
|---------------|-------------------------------------------------------------------|
| `Transaction` | Remembers ONE thing that happened (e.g. "Deposit of 500")        |
| `User`        | One customer's account: login info, balance, list of Transactions|
| `Admin`       | One staff login, separate from regular users                     |
| `BankSystem`  | The "back office": holds every User/Admin, reads/writes the .txt files |
| `App`         | The "front desk": shows menus, reads what you type, calls BankSystem |

Data flows like this when you do something, e.g. a deposit:

```
You type "1" (Deposit) in the menu
        |
        v
App::deposit()  -- asks for amount & PIN, checks the PIN
        |
        v
User::deposit() -- adds to balance, records a Transaction
        |
        v
BankSystem::saveUsers() -- writes the new balance straight to users.txt
```

Nothing is held "only in memory" for long - every change is saved to
disk immediately, so closing the program never loses data.

## Transaction — the smallest building block

Just 3 pieces of information: `type` (what happened), `amount` (how
much), and `timestamp` (when). `toString()` turns those 3 things into
one readable line for printing.

## User — the main class

A `User` has:
- login info: `username`, `password`, `pin`
- `balance` - how much money they have
- `active` - true unless an admin has blocked them
- `transactions` - a list (vector) of every `Transaction` that ever
  happened on this account

Key methods to understand:
- `deposit()` / `withdraw()` / `transfer()` - change the balance and
  append a new `Transaction` to the list
- `save()` - writes this user as plain text into `users.txt`:
  first one line with username/password/pin/balance/active/transaction-count,
  then one line *per transaction*
- `loadFromFile()` - does the exact reverse: reads those same lines
  back into a `User` object

This save/load pair is the answer to "how does the balance survive
closing the program" - it's written to disk after every change, and
read back in when the program starts.

## Admin — separate from User on purpose

Kept as its own small class (just username + password) instead of
being mixed into `User`, because an admin isn't a customer - it
shouldn't have a balance, a PIN, or transactions. Stored in its own
file, `admin.txt`.

## BankSystem — the "back office"

Holds two lists in memory: `vector<User> users` and `vector<Admin> admins`.
Everything that touches the data files goes through here:
- `loadUsers()` / `saveUsers()` and `loadAdmins()` / `saveAdmins()`
- `signup()`, `login()`, `adminLogin()` - create/check accounts
- `searchUser()` - find one user by name (used for transfers and by admin tools)
- the admin-only tools: `blockUser`, `unblockUser`, `deleteUser`,
  `resetUserPassword`, `listAllUsers`, `totalBankBalance`

Notice the pattern in almost every admin method: find the user with
`searchUser()`, change something about them, then call `saveUsers()`
so the change is permanent.

## App — the menus you actually see

`run()` is the very first menu (Signup / User Login / Admin Login / Exit).
Logging in successfully drops you into either `userMenu()` or `adminMenu()`,
which are just loops that print a menu, read a number, and call the
matching function (`deposit()`, `adminBlockUser()`, etc.) until you log out.

Two small helper functions are used everywhere:
- `readAmount()` - keeps asking until you type a valid positive number
- `clearInput()` - cleans up after invalid keyboard input so the
  program doesn't get stuck in a broken loop

## The two data files, explained

**`users.txt`** - one user per "block" of lines:
```
alice alice123 1234 500 1 1
Deposit 500 2026-06-27_13:54:29
```
Reading left to right on the first line: username, password, pin,
balance, active (1 = active, 0 = blocked), then how many transaction
lines follow. Here there's 1 transaction line: type, amount, timestamp.

**`admin.txt`** - one admin per line:
```
admin admin123
```

Both files are plain text on purpose (not a database) so they're easy
to open and inspect, and easy to explain in a class project.

## Things you could mention as "design decisions" if asked

- Why a PIN *and* a password? Two separate checks - one to log in,
  one extra check before money actually moves.
- Why does an admin reset not need the old password, but a user's own
  "change password" does? An admin is trusted staff helping someone
  who's locked out; a normal user changing their own password should
  always have to prove they still know it.
- Why text files instead of something fancier? Keeps the project easy
  to read, debug, and explain - you can literally open `users.txt` in
  Notepad and see exactly what the program is doing.
