#ifndef CUSTOMER_H
#define CUSTOMER_H

#include "User.h"

// A bank customer. Inherits identity data from User and adds the
// account number that links the customer to their bank Account.
class Customer : public User {
private:
    int accountNo;

public:
    Customer() : accountNo(0) {}
    Customer(int accNo, string n, string p)
        : User("CUST-" + to_string(accNo), n, p), accountNo(accNo) {}

    int getAccountNo() const { return accountNo; }
    void setAccountNo(int accNo) { accountNo = accNo; }

    string role() const override { return "Customer"; }
};

#endif
