#include "Transaction.h"
#include <ctime>   // gives us time(), localtime(), strftime() for the current date/time

// Constructor: just stores whatever was passed in.
Transaction::Transaction(string t, double a, string ts)
    : type(t), amount(a), timestamp(ts) {}

// Builds a nice human-readable line for printing to the screen.
string Transaction::toString() const {
    return type + " : " + to_string(amount) + "  (" + timestamp + ")";
}

// Returns something like "2026-06-27_14:23:05" for "right now".
string Transaction::getCurrentTimestamp() {
    time_t now = time(nullptr);     // raw "seconds since 1970" value
    char buf[32];                   // a small buffer to hold the formatted text

    // Format the raw time into year-month-day_hour:minute:second.
    // We use '_' instead of a space between the date and the time
    // on purpose (see the comment in Transaction.h for why).
    strftime(buf, sizeof(buf), "%Y-%m-%d_%H:%M:%S", localtime(&now));

    return string(buf);
}
