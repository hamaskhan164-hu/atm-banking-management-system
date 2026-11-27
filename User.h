#ifndef USER_H
#define USER_H

#include <string>
using namespace std;

// Base class for every user of the system (Customer and Admin).
// Demonstrates inheritance: Customer and Admin reuse the common
// identity data (id, name, PIN) stored here.
class User {
protected:
    string userId;
    string name;
    string pin;

public:
    User() {}
    User(string id, string n, string p) : userId(id), name(n), pin(p) {}
    virtual ~User() {}

    string getUserId() const { return userId; }
    string getName() const { return name; }
    string getPin() const { return pin; }

    void setUserId(string id) { userId = id; }
    void setName(string n) { name = n; }
    void setPin(string p) { pin = p; }

    // Polymorphic role label, overridden by derived classes.
    virtual string role() const { return "User"; }
};

#endif
