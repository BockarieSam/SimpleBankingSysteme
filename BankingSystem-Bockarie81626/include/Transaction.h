#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
using namespace std;

// A Transaction is just a tiny record of "something that happened"
// to an account, e.g. "Deposit of 500 on 2026-06-27".
// Every User keeps a list of these so they (and the admin) can see
// a history of what happened on the account.
class Transaction {
public:
    string type;       // e.g. "Deposit", "Withdraw", "TransferOut->bob"
    double amount;      // how much money was involved
    string timestamp;   // when it happened, e.g. "2026-06-27_14:23:05"

    // Default values let us write Transaction() with nothing inside
    // the brackets if we ever need an "empty" transaction.
    Transaction(string t = "", double a = 0, string ts = "");

    // Turns this transaction into one readable line of text,
    // e.g.  "Deposit : 500.000000  (2026-06-27_14:23:05)"
    string toString() const;

    // Asks the computer's clock for the current date/time and turns
    // it into a string. Note: spaces are replaced with '_' because
    // our save file uses the >> operator, which stops reading at
    // the first space — a timestamp WITH a space in it would get
    // cut in half when we read it back from the file.
    static string getCurrentTimestamp();
};

#endif
