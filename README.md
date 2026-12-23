# Bank Account Management System (BIT BANK)

## Project Description
A console-based **Bank Account Management System** developed in C as part of the **26GE005 Problem Solving Using C** Mini Project. The application enables users to manage customer bank accounts through a menu-driven interface, supporting account creation, viewing all records, updating account details (name changes, deposits, and withdrawals), deactivating/reactivating accounts, and permanently deleting records using binary file storage.

## Key Concepts Used
* **Structures (`struct Account`):** Stores customer account details including account number (`acn`), active status (`active`), account holder name (`name`), and current balance (`amount`).
* **Binary File Handling:** Uses `fopen()`, `fwrite()`, `fread()`, `fseek()`, `remove()`, and `rename()` on `books.dat` (and temporary file `temp.dat`) for persistent data storage and in-place record updates.
* **Functions & Modular Design:** Organized into dedicated functions (`addBook`, `showBooks`, `updateAccount`, and `deleteAccount`) called from `main()`.
* **Control Structures & Input Validation:** Implements `do-while` loops, `switch-case` menus, and conditional checks to validate numeric inputs, positive transaction amounts, and sufficient balance before withdrawals.

## How to Compile and Run
### Using Code::Blocks
1. Download the C source file from this repository.
2. Open **Code::Blocks** and open the downloaded `.c` file.
3. Click **Build and Run** (or press **F9**) to compile and execute the program.

### Using GCC (Command Line)
```bash
gcc main.c -o bit_bank
./bit_bank
```
*(On Windows Command Prompt, run `bit_bank.exe` instead of `./bit_bank`.)*

## Features
1. **Add Account:** Creates a new bank account with an account number, customer name, and initial deposit, setting the status to **Active** by default.
2. **Show Accounts:** Displays all stored accounts in a formatted table showing Account No, Name, Balance, and Status (`Active` or `Inactive`).
3. **Update Account:**
   * Reactivate an inactive account.
   * Update the account holder's name.
   * Deposit funds (validates positive amount).
   * Withdraw funds (validates positive amount and checks for sufficient balance).
   * Deactivate an account or permanently delete it.
4. **Exit:** Safely exits the application.

## Screenshots
*(Add your console output screenshots here after uploading them to the repository, for example:)*
* Main Menu & Account Creation
* Viewing All Accounts
* Deposit / Withdrawal & Account Update

## Team Members
* **Member 1:** [Enter Full Name] – [Roll Number]
* **Member 2:** [Enter Full Name] – [Roll Number]
* **Member 3:** [Enter Full Name] – [Roll Number]
