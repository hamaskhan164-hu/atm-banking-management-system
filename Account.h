#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>
using namespace std;

// One bank account: number, holder name, PIN, balance and status
// (Active / Frozen). All banking rules for a single account
// (positive amounts, sufficient funds, frozen block) live here.
class Account {
private:
    int accountNo;
    string holderName;
    string pin;        // exactly 4 digits
    double balance;
    bool frozen;       // false = Active, true = Frozen

public:
    Account() : accountNo(0), balance(0.0), frozen(false) {}
    Account(int no, string name, string p, double bal)
        : accountNo(no), holderName(name), pin(p), balance(bal), frozen(false) {}

    // Getters
    int getAccountNo() const { return accountNo; }
    string getHolderName() const { return holderName; }
    string getPin() const { return pin; }
    double getBalance() const { return balance; }
    bool isFrozen() const { return frozen; }
    string getStatus() const { return frozen ? "Frozen" : "Active"; }

    // Setters
    void setHolderName(string n) { holderName = n; }
    void setPin(string p) { pin = p; }
    void setFrozen(bool f) { frozen = f; }

    // Banking operations. Each returns true on success, false when a
    // banking rule blocks it (frozen account, amount <= 0, or
    // insufficient balance for a withdrawal).
    bool deposit(double amount);
    bool withdraw(double amount);
};

#endif
