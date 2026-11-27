#include "BankSystem.h"

#include <algorithm>
#include <cctype>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <cstdlib>

static const string ACCOUNTS_FILE = "accounts.txt";
static const string TRANSACTIONS_FILE = "transactions.txt";

// =====================================================================
// Construction / startup
// =====================================================================
BankSystem::BankSystem() : nextTransactionId(1) {
    loadData();
}

void BankSystem::run() {
    cout << "==============================================\n";
    cout << "      ATM / BANKING MANAGEMENT SYSTEM\n";
    cout << "==============================================\n";
    while (true) {
        cout << "\n---------- MAIN MENU ----------\n";
        cout << "1. Customer Login\n";
        cout << "2. Admin Login\n";
        cout << "3. Exit\n";
        int choice = readInt("Enter your choice: ");
        if (choice == 1) customerLogin();
        else if (choice == 2) adminLogin();
        else if (choice == 3) {
            cout << "Thank you for using our bank. Goodbye!\n";
            break;
        } else {
            cout << "Invalid choice. Please try again.\n";
        }
    }
}

// =====================================================================
// File handling
// File formats (pipe-separated so names may contain spaces):
//   accounts.txt:     accountNo|holderName|pin|balance|frozen(0/1)
//   transactions.txt: id|accountNo|type|amount|balanceAfter|dateTime
// =====================================================================
static vector<string> splitFields(const string& line) {
    vector<string> parts;
    stringstream ss(line);
    string part;
    while (getline(ss, part, '|')) parts.push_back(part);
    return parts;
}

void BankSystem::loadData() {
    accounts.clear();
    transactions.clear();

    ifstream in(ACCOUNTS_FILE);
    if (!in) {           // first run ever: create demo accounts
        seedDemoData();
        return;
    }
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        vector<string> f = splitFields(line);
        if (f.size() != 5) continue;
        Account acc(stoi(f[0]), f[1], f[2], stod(f[3]));
        acc.setFrozen(f[4] == "1");
        accounts.push_back(acc);
    }
    in.close();

    ifstream tin(TRANSACTIONS_FILE);
    if (tin) {
        string tline;
        int maxId = 0;
        while (getline(tin, tline)) {
            if (tline.empty()) continue;
            vector<string> f = splitFields(tline);
            if (f.size() != 6) continue;
            Transaction t(stoi(f[0]), stoi(f[1]), f[2], stod(f[3]), stod(f[4]), f[5]);
            transactions.push_back(t);
            maxId = max(maxId, t.getId());
        }
        nextTransactionId = maxId + 1;
    }
}

void BankSystem::seedDemoData() {
    accounts.push_back(Account(1001, "Demo Customer", "1234", 25000.00));
    accounts.push_back(Account(1002, "Ayesha Khan", "4321", 15750.50));
    saveAccounts();
    ofstream t(TRANSACTIONS_FILE);   // create an empty transactions file
}

void BankSystem::saveAccounts() const {
    ofstream out(ACCOUNTS_FILE);
    for (const Account& a : accounts) {
        out << a.getAccountNo() << '|' << a.getHolderName() << '|' << a.getPin() << '|'
            << fixed << setprecision(2) << a.getBalance() << '|'
            << (a.isFrozen() ? 1 : 0) << '\n';
    }
}

void BankSystem::saveTransactions() const {
    ofstream out(TRANSACTIONS_FILE);
    for (const Transaction& t : transactions) {
        out << t.getId() << '|' << t.getAccountNo() << '|' << t.getType() << '|'
            << fixed << setprecision(2) << t.getAmount() << '|'
            << fixed << setprecision(2) << t.getBalanceAfter() << '|'
            << t.getDateTime() << '\n';
    }
}

// =====================================================================
// Helpers
// =====================================================================
Account* BankSystem::findAccount(int accountNo) {
    for (Account& a : accounts)
        if (a.getAccountNo() == accountNo) return &a;
    return nullptr;
}

bool BankSystem::isValidPin(const string& pin) const {
    if (pin.size() != 4) return false;
    for (char c : pin)
        if (!isdigit((unsigned char)c)) return false;
    return true;
}

string BankSystem::currentDateTime() const {
    time_t now = time(nullptr);
    char buf[32];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
    return string(buf);
}

string BankSystem::trim(const string& s) const {
    size_t b = s.find_first_not_of(" \t\r\n");
    if (b == string::npos) return "";
    size_t e = s.find_last_not_of(" \t\r\n");
    return s.substr(b, e - b + 1);
}

void BankSystem::recordTransaction(int accountNo, const string& type, double amount, double balanceAfter) {
    transactions.push_back(Transaction(nextTransactionId++, accountNo, type, amount,
                                       balanceAfter, currentDateTime()));
    saveTransactions();
}

// =====================================================================
// Safe input helpers — line based, so bad input never crashes the app
// =====================================================================
string BankSystem::readLine(const string& prompt) const {
    cout << prompt;
    string line;
    if (!getline(cin, line)) {          // input stream closed: exit cleanly
        cout << "\nInput closed. Exiting...\n";
        exit(0);
    }
    return trim(line);
}

int BankSystem::readInt(const string& prompt) const {
    while (true) {
        string s = readLine(prompt);
        try {
            size_t used = 0;
            int v = stoi(s, &used);
            if (used == s.size()) return v;
        } catch (...) {}
        cout << "Please enter a valid whole number.\n";
    }
}

double BankSystem::readDouble(const string& prompt) const {
    while (true) {
        string s = readLine(prompt);
        try {
            size_t used = 0;
            double v = stod(s, &used);
            if (used == s.size()) return v;
        } catch (...) {}
        cout << "Please enter a valid number.\n";
    }
}

// =====================================================================
// CUSTOMER side
// =====================================================================
void BankSystem::customerLogin() {
    cout << "\n---------- CUSTOMER LOGIN ----------\n";
    int accNo = readInt("Enter account number: ");
    string pin = readLine("Enter 4-digit PIN: ");

    Account* acc = findAccount(accNo);
    if (acc == nullptr || acc->getPin() != pin) {
        cout << "Login failed: account number or PIN is incorrect.\n";
        return;
    }
    cout << "Welcome, " << acc->getHolderName() << "!\n";
    customerMenu(acc);
}

void BankSystem::customerMenu(Account* acc) {
    while (true) {
        cout << "\n---------- CUSTOMER MENU ----------\n";
        cout << "1. Check Balance\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Transfer Funds\n";
        cout << "5. Transaction History\n";
        cout << "6. Change PIN\n";
        cout << "7. Logout\n";
        int choice = readInt("Enter your choice: ");
        switch (choice) {
            case 1: doCheckBalance(acc); break;
            case 2: doDeposit(acc); break;
            case 3: doWithdraw(acc); break;
            case 4: doTransfer(acc); break;
            case 5: doHistory(acc); break;
            case 6: doChangePin(acc); break;
            case 7: cout << "Logged out. Thank you!\n"; return;
            default: cout << "Invalid choice. Please try again.\n";
        }
    }
}

void BankSystem::doCheckBalance(Account* acc) {
    cout << fixed << setprecision(2);
    cout << "Account No : " << acc->getAccountNo() << "\n";
    cout << "Holder     : " << acc->getHolderName() << "\n";
    cout << "Status     : " << acc->getStatus() << "\n";
    cout << "Balance    : Rs " << acc->getBalance() << "\n";
}

void BankSystem::doDeposit(Account* acc) {
    if (acc->isFrozen()) {
        cout << "Your account is FROZEN. Deposits are not allowed.\n";
        return;
    }
    double amount = readDouble("Enter deposit amount: Rs ");
    if (amount <= 0) {
        cout << "Amount must be greater than 0.\n";
        return;
    }
    acc->deposit(amount);
    saveAccounts();
    recordTransaction(acc->getAccountNo(), "Deposit", amount, acc->getBalance());
    cout << fixed << setprecision(2)
         << "Deposit successful. New balance: Rs " << acc->getBalance() << "\n";
}

void BankSystem::doWithdraw(Account* acc) {
    if (acc->isFrozen()) {
        cout << "Your account is FROZEN. Withdrawals are not allowed.\n";
        return;
    }
    double amount = readDouble("Enter withdrawal amount: Rs ");
    if (amount <= 0) {
        cout << "Amount must be greater than 0.\n";
        return;
    }
    if (!acc->withdraw(amount)) {
        cout << "Withdrawal failed: insufficient balance.\n";
        return;
    }
    saveAccounts();
    recordTransaction(acc->getAccountNo(), "Withdraw", amount, acc->getBalance());
    cout << fixed << setprecision(2)
         << "Withdrawal successful. New balance: Rs " << acc->getBalance() << "\n";
}

void BankSystem::doTransfer(Account* acc) {
    if (acc->isFrozen()) {
        cout << "Your account is FROZEN. Transfers are not allowed.\n";
        return;
    }
    int destNo = readInt("Enter destination account number: ");
    if (destNo == acc->getAccountNo()) {
        cout << "Transfer failed: you cannot transfer to your own account.\n";
        return;
    }
    Account* dest = findAccount(destNo);
    if (dest == nullptr) {
        cout << "Transfer failed: destination account does not exist.\n";
        return;
    }
    if (dest->isFrozen()) {
        cout << "Transfer failed: destination account is FROZEN.\n";
        return;
    }
    double amount = readDouble("Enter transfer amount: Rs ");
    if (amount <= 0) {
        cout << "Amount must be greater than 0.\n";
        return;
    }
    if (!acc->withdraw(amount)) {
        cout << "Transfer failed: insufficient balance.\n";
        return;
    }
    // Safe to credit now: destination is active and amount > 0,
    // so deposit() cannot fail and no money can be lost mid-transfer.
    dest->deposit(amount);
    saveAccounts();
    recordTransaction(acc->getAccountNo(), "Transfer-Out", amount, acc->getBalance());
    recordTransaction(dest->getAccountNo(), "Transfer-In", amount, dest->getBalance());
    cout << fixed << setprecision(2)
         << "Transfer successful to " << dest->getHolderName()
         << ". New balance: Rs " << acc->getBalance() << "\n";
}

void BankSystem::doHistory(Account* acc) {
    cout << "\n----- TRANSACTION HISTORY (Account " << acc->getAccountNo() << ") -----\n";
    bool found = false;
    cout << left << setw(6) << "ID" << setw(14) << "Type" << setw(12) << "Amount"
         << setw(14) << "Balance" << "Date & Time\n";
    for (const Transaction& t : transactions) {
        if (t.getAccountNo() != acc->getAccountNo()) continue;
        found = true;
        cout << left << setw(6) << t.getId() << setw(14) << t.getType()
             << setw(12) << fixed << setprecision(2) << t.getAmount()
             << setw(14) << fixed << setprecision(2) << t.getBalanceAfter()
             << t.getDateTime() << "\n";
    }
    if (!found) cout << "No transactions yet for this account.\n";
}

void BankSystem::doChangePin(Account* acc) {
    string oldPin = readLine("Enter current PIN: ");
    if (oldPin != acc->getPin()) {
        cout << "Incorrect current PIN. PIN not changed.\n";
        return;
    }
    string newPin = readLine("Enter new 4-digit PIN: ");
    if (!isValidPin(newPin)) {
        cout << "Invalid PIN: it must be exactly 4 digits.\n";
        return;
    }
    acc->setPin(newPin);
    saveAccounts();
    cout << "PIN changed successfully.\n";
}

// =====================================================================
// ADMIN side  (login: admin / admin123)
// =====================================================================
void BankSystem::adminLogin() {
    cout << "\n---------- ADMIN LOGIN ----------\n";
    string u = readLine("Username: ");
    string p = readLine("Password: ");
    if (!admin.authenticate(u, p)) {
        cout << "Login failed: incorrect username or password.\n";
        return;
    }
    cout << "Welcome, Administrator!\n";
    adminMenu();
}

void BankSystem::adminMenu() {
    while (true) {
        cout << "\n---------- ADMIN MENU ----------\n";
        cout << "1. Create Account\n";
        cout << "2. Search Account\n";
        cout << "3. Update Account\n";
        cout << "4. Freeze / Unfreeze Account\n";
        cout << "5. Delete Account\n";
        cout << "6. Display All Accounts\n";
        cout << "7. System Report\n";
        cout << "8. Logout\n";
        int choice = readInt("Enter your choice: ");
        switch (choice) {
            case 1: doCreateAccount(); break;
            case 2: doSearchAccount(); break;
            case 3: doUpdateAccount(); break;
            case 4: doFreezeUnfreeze(); break;
            case 5: doDeleteAccount(); break;
            case 6: doDisplayAll(); break;
            case 7: doSystemReport(); break;
            case 8: cout << "Admin logged out.\n"; return;
            default: cout << "Invalid choice. Please try again.\n";
        }
    }
}

void BankSystem::printAccount(const Account& acc) const {
    cout << fixed << setprecision(2);
    cout << "Account No : " << acc.getAccountNo() << "\n";
    cout << "Holder     : " << acc.getHolderName() << "\n";
    cout << "Balance    : Rs " << acc.getBalance() << "\n";
    cout << "Status     : " << acc.getStatus() << "\n";
}

void BankSystem::doCreateAccount() {
    int accNo = readInt("Enter new account number: ");
    if (findAccount(accNo) != nullptr) {
        cout << "Account creation failed: account number " << accNo << " already exists.\n";
        return;
    }
    string name = readLine("Enter customer name: ");
    if (name.empty()) {
        cout << "Account creation failed: name cannot be empty.\n";
        return;
    }
    string pin = readLine("Set a 4-digit PIN: ");
    if (!isValidPin(pin)) {
        cout << "Account creation failed: PIN must be exactly 4 digits.\n";
        return;
    }
    double balance = readDouble("Enter opening balance: Rs ");
    if (balance < 0) {
        cout << "Account creation failed: opening balance cannot be negative.\n";
        return;
    }
    accounts.push_back(Account(accNo, name, pin, balance));
    saveAccounts();
    cout << "Account created successfully for " << name << ".\n";
}

void BankSystem::doSearchAccount() {
    int accNo = readInt("Enter account number to search: ");
    Account* acc = findAccount(accNo);
    if (acc == nullptr) {
        cout << "Account " << accNo << " not found.\n";
        return;
    }
    cout << "\n----- ACCOUNT DETAILS -----\n";
    printAccount(*acc);
}

void BankSystem::doUpdateAccount() {
    int accNo = readInt("Enter account number to update: ");
    Account* acc = findAccount(accNo);
    if (acc == nullptr) {
        cout << "Account " << accNo << " not found.\n";
        return;
    }
    string name = readLine("Enter new customer name (leave blank to keep current): ");
    if (!name.empty()) acc->setHolderName(name);
    saveAccounts();
    cout << "Account updated successfully.\n";
    printAccount(*acc);
}

void BankSystem::doFreezeUnfreeze() {
    int accNo = readInt("Enter account number: ");
    Account* acc = findAccount(accNo);
    if (acc == nullptr) {
        cout << "Account " << accNo << " not found.\n";
        return;
    }
    acc->setFrozen(!acc->isFrozen());
    saveAccounts();
    cout << "Account " << accNo << " is now " << acc->getStatus() << ".\n";
}

void BankSystem::doDeleteAccount() {
    int accNo = readInt("Enter account number to delete: ");
    for (size_t i = 0; i < accounts.size(); i++) {
        if (accounts[i].getAccountNo() == accNo) {
            string confirm = readLine("Are you sure you want to delete account " +
                                      to_string(accNo) + "? (y/n): ");
            if (confirm == "y" || confirm == "Y") {
                accounts.erase(accounts.begin() + i);
                saveAccounts();
                cout << "Account deleted successfully.\n";
            } else {
                cout << "Delete cancelled.\n";
            }
            return;
        }
    }
    cout << "Account " << accNo << " not found.\n";
}

void BankSystem::doDisplayAll() {
    if (accounts.empty()) {
        cout << "No accounts in the system.\n";
        return;
    }
    cout << "\n----- ALL ACCOUNTS -----\n";
    cout << left << setw(12) << "Acc No" << setw(24) << "Holder"
         << setw(16) << "Balance" << "Status\n";
    for (const Account& a : accounts) {
        cout << left << setw(12) << a.getAccountNo() << setw(24) << a.getHolderName()
             << setw(16) << fixed << setprecision(2) << a.getBalance()
             << a.getStatus() << "\n";
    }
    cout << "Total accounts: " << accounts.size() << "\n";
}

void BankSystem::doSystemReport() {
    double totalBalance = 0;
    int frozenCount = 0;
    for (const Account& a : accounts) {
        totalBalance += a.getBalance();
        if (a.isFrozen()) frozenCount++;
    }
    double totalDeposits = 0, totalWithdrawals = 0, totalTransfers = 0;
    for (const Transaction& t : transactions) {
        if (t.getType() == "Deposit") totalDeposits += t.getAmount();
        else if (t.getType() == "Withdraw") totalWithdrawals += t.getAmount();
        else if (t.getType() == "Transfer-Out") totalTransfers += t.getAmount();
    }
    cout << "\n----- SYSTEM REPORT -----\n";
    cout << "Total accounts       : " << accounts.size() << "\n";
    cout << "Active accounts      : " << (accounts.size() - frozenCount) << "\n";
    cout << "Frozen accounts      : " << frozenCount << "\n";
    cout << fixed << setprecision(2);
    cout << "Total balance in bank: Rs " << totalBalance << "\n";
    cout << "Total transactions   : " << transactions.size() << "\n";
    cout << "Total deposited      : Rs " << totalDeposits << "\n";
    cout << "Total withdrawn      : Rs " << totalWithdrawals << "\n";
    cout << "Total transferred    : Rs " << totalTransfers << "\n";
}
