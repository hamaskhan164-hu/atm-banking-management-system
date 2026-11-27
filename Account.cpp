#include "Account.h"

bool Account::deposit(double amount) {
    if (frozen) return false;      // no transactions from a frozen account
    if (amount <= 0) return false; // deposit must be greater than 0
    balance += amount;
    return true;
}

bool Account::withdraw(double amount) {
    if (frozen) return false;           // frozen account cannot withdraw
    if (amount <= 0) return false;      // amount must be greater than 0
    if (amount > balance) return false; // insufficient funds
    balance -= amount;
    return true;
}
