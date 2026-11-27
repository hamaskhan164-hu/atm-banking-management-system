#ifndef BANKSYSTEM_H
#define BANKSYSTEM_H

#include <string>
#include <vector>
#include "Account.h"
#include "Transaction.h"
#include "Admin.h"
using namespace std;

// The heart of the application. Owns all accounts and transactions
// (STL vectors), runs the menus, enforces cross-account rules
// (unique account numbers, transfer checks), and loads/saves the
// data files so information survives a restart.
class BankSystem {
private:
    vector<Account> accounts;
    vector<Transaction> transactions;
    Admin admin;
    int nextTransactionId;

    // ---------- file handling ----------
    void loadData();
    void saveAccounts() const;
    void saveTransactions() const;
    void seedDemoData();

    // ---------- helpers ----------
    Account* findAccount(int accountNo);
    bool isValidPin(const string& pin) const;
    string currentDateTime() const;
    string trim(const string& s) const;
    void recordTransaction(int accountNo, const string& type, double amount, double balanceAfter);

    // ---------- safe console input (never crashes on bad input) ----------
    string readLine(const string& prompt) const;
    int readInt(const string& prompt) const;
    double readDouble(const string& prompt) const;

    // ---------- customer operations ----------
    void customerLogin();
    void customerMenu(Account* acc);
    void doCheckBalance(Account* acc);
    void doDeposit(Account* acc);
    void doWithdraw(Account* acc);
    void doTransfer(Account* acc);
    void doHistory(Account* acc);
    void doChangePin(Account* acc);

    // ---------- admin operations ----------
    void adminLogin();
    void adminMenu();
    void doCreateAccount();
    void doSearchAccount();
    void doUpdateAccount();
    void doFreezeUnfreeze();
    void doDeleteAccount();
    void doDisplayAll();
    void doSystemReport();
    void printAccount(const Account& acc) const;

public:
    BankSystem();
    void run();   // main menu loop
};

#endif
