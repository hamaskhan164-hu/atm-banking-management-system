#ifndef ADMIN_H
#define ADMIN_H

#include "User.h"

// The system administrator. Logs in with a username and password
// (default: admin / admin123) and manages customer accounts.
class Admin : public User {
private:
    string username;
    string password;

public:
    Admin() : User("ADMIN-1", "Administrator", ""), username("admin"), password("admin123") {}

    bool authenticate(string u, string p) const {
        return u == username && p == password;
    }

    string getUsername() const { return username; }
    string role() const override { return "Admin"; }
};

#endif
