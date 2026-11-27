#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
using namespace std;

// One transaction record. A record is created for every successful
// deposit, withdrawal or transfer (a transfer creates two records:
// Transfer-Out for the sender and Transfer-In for the receiver).
class Transaction {
private:
    int id;
    int accountNo;
    string type;         // Deposit / Withdraw / Transfer-Out / Transfer-In
    double amount;
    double balanceAfter; // account balance right after this transaction
    string dateTime;     // when the transaction happened

public:
    Transaction() : id(0), accountNo(0), amount(0.0), balanceAfter(0.0) {}
    Transaction(int i, int acc, string t, double amt, double balAfter, string dt)
        : id(i), accountNo(acc), type(t), amount(amt), balanceAfter(balAfter), dateTime(dt) {}

    int getId() const { return id; }
    int getAccountNo() const { return accountNo; }
    string getType() const { return type; }
    double getAmount() const { return amount; }
    double getBalanceAfter() const { return balanceAfter; }
    string getDateTime() const { return dateTime; }
};

#endif
