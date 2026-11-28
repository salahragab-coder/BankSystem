# Bank System (C++)

A console-based Banking Management System written in **C++** with file-backed persistence (`ClientsRecords.txt` and `UsersRecords.txt`), user authentication, and bitwise permission handling.

## Key Features
- **Authentication & Logout:** Login screen validating username and password against stored user records, plus logout to return to login.
- **Role & Bitwise Permissions:** Supports full access (`-1`) and granular permissions (`1, 2, 4, 8, 16, 32, 64`) checked via bitwise operations (`&`), with an access-denied message when unauthorized.
- **Client Management:**
  - View all clients in a formatted table (`Account Number`, `Pin Code`, `Name`, `Phone`, `Account Balance`).
  - Add new clients with duplicate account number validation.
  - Find client details by account number.
  - Update client information (PIN code, name, phone, balance).
  - Delete clients with confirmation (excluding marked records when saving).
- **Transactions Menu:**
  - **Deposit:** Add funds to a client account with confirmation.
  - **Withdraw:** Withdraw funds with a balance check and confirmation.
  - **Total Balances:** Display client balances summary and calculate total balances across all clients.
- **Manage Users Menu:**
  - List all system users and their permissions.
  - Add new users with duplicate username checks and permission selection.
  - Update user password and permissions.
  - Find user by username.
  - Delete users with confirmation (protects user `"Salah"` from deletion).

## Data Storage & Format
- Client records are stored in `ClientsRecords.txt` using `#//#` as a delimiter:
  `AccountNumber#//#PinCode#//#Name#//#Phone#//#AccountBalance`
- User records are stored in `UsersRecords.txt` using `#//#` as a delimiter:
  `Username#//#Password#//#Permissions`

## Project Structure & Technologies
- **Language:** C++ (`iostream`, `iomanip`, `vector`, `string`, `fstream`, `conio.h`)
- **IDE / Platform:** Visual Studio (`BankSystem.sln`) on Windows

## How to Run
1. Clone the repository:
   ```bash
   git clone [https://github.com/salahragab-coder/BankSystem.git](https://github.com/salahragab-coder/BankSystem.git)
