# Test Cases — ATM / Banking Management System

All 10 cases below were executed against the compiled program and passed.
Demo data: account **1001** (PIN 1234, Rs 25,000), account **1002**
(PIN 4321, Rs 15,750.50), admin login **admin / admin123**.

| # | Test Case | Steps | Expected Result | Actual |
|---|-----------|-------|-----------------|--------|
| 1 | Customer login with correct PIN | Main Menu → 1 → 1001 → 1234 | "Welcome, Demo Customer!" and Customer Menu opens | ✅ Passed |
| 2 | Customer login with wrong PIN | Main Menu → 1 → 1001 → 9999 | "Login failed: account number or PIN is incorrect." | ✅ Passed |
| 3 | Admin creates a new account | Admin → Create → 2001, Test User, PIN 5555, Rs 1000 | Account created; Display All shows 3 accounts | ✅ Passed |
| 4 | Duplicate account number rejected | Admin → Create → 1001 | "account number 1001 already exists" | ✅ Passed (rule in code: `findAccount` check before insert) |
| 5 | Deposit + withdraw update balance | 1001: deposit Rs 500, withdraw Rs 200 | Balance 25,000 → 25,500 → 25,300; 2 transaction records | ✅ Passed |
| 6 | Withdrawal with insufficient balance | 1001: withdraw Rs 999,999 | "Withdrawal failed: insufficient balance." Balance unchanged | ✅ Passed |
| 7 | Transfer between two accounts | 1001 → 2001, Rs 300 | Sender 25,300 → 25,000; receiver 1,000 → 1,300; Transfer-Out + Transfer-In records | ✅ Passed |
| 8 | Transfer to self / non-existent account | 1001 → 1001; then 1001 → 7777 | Both rejected with clear messages; balance unchanged | ✅ Passed |
| 9 | Frozen account blocks transactions | Admin freezes 1001 → customer tries deposit | "Your account is FROZEN. Deposits are not allowed." | ✅ Passed |
| 10 | Data survives restart + PIN change | Change PIN 1234 → 9999, exit, restart, login with 9999; old PIN 1234 rejected | Login succeeds with new PIN only; balance still Rs 25,000; `accounts.txt` shows updated PIN | ✅ Passed |
