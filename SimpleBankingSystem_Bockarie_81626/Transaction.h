#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
using namespace std;

/**
 * @class Transaction
 * @brief Represents a single financial transaction
 * 
 * Records transaction details including the type of transaction
 * (Deposit, Withdraw, TransferIn, TransferOut) and the amount involved
 */
class Transaction {
public:
    string type;      ///< Type of transaction (Deposit, Withdraw, TransferIn, TransferOut)
    double amount;    ///< Amount of money involved in the transaction

    /// Constructor with default parameters
    /// @param t Transaction type (default: empty string)
    /// @param a Transaction amount (default: 0)
    Transaction(string t = "", double a = 0);

    /// Convert transaction to string representation
    /// @return String format: "type amount"
    string toString() const;
};

#endif
