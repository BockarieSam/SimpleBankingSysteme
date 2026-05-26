#include "Transaction.h"

/// Initialize transaction with type and amount
Transaction::Transaction(string t, double a)
    : type(t), amount(a) {}

/// Convert transaction details to a formatted string
string Transaction::toString() const {
    return type + " " + to_string(amount);
}
