# 🏧 ATM Simulation

A console-based ATM simulator written in C. It covers the core flow of a cash machine: PIN authentication with a limited number of attempts, balance inquiry, deposits and withdrawals. The PIN and the account balance are stored in plain-text files, so the account state persists between sessions.

![Language](https://img.shields.io/badge/language-C-00599C?logo=c&logoColor=white)
![Interface](https://img.shields.io/badge/interface-console-lightgrey)

---

## ✨ Features

- **First-run setup** – if no PIN exists yet, the user is asked to create a 4-digit PIN (values outside 1000–9999 are rejected).
- **PIN authentication** – three attempts; after the third wrong PIN the session is locked and the program exits.
- **Balance inquiry** – shows the current balance in TL.
- **Deposit** – accepts positive amounts only.
- **Withdrawal** – rejects zero, negative and over-balance amounts.
- **Persistent storage** – the balance is written to disk after every transaction and loaded on startup.

---

## 🛠️ Build & Run

Requires a C compiler such as GCC or MinGW.

```bash
gcc main.c -o atm
./atm          # Windows: atm.exe
```

The data files are created in the working directory on first run.

> **Note:** The console interface is in Turkish.

---

## 🧭 Usage

```
========== ATM SIMULASYONU =========
====================================
ISLEMLER:
1. Bakiye Sorgulama      -> Check balance
2. Para Yatirma          -> Deposit
3. Para Cekme            -> Withdraw
0. Cikis                 -> Exit
====================================
```

---

## 📂 Project Structure

| File              | Description                                         |
|-------------------|-----------------------------------------------------|
| `main.c`          | Full application source                             |
| `userPin.txt`     | Stored PIN (created on first run)                   |
| `userBalance.txt` | Stored account balance (created on first run)       |

### Core functions

| Function         | Responsibility                                       |
|------------------|------------------------------------------------------|
| `userControl()`  | PIN creation and login with the 3-attempt limit      |
| `loadBalance()`  | Reads the balance from disk, initializing it to 0    |
| `checkBalance()` | Prints the current balance                           |
| `deposit()`      | Validates and adds a deposit, then saves             |
| `withdraw()`     | Validates and subtracts a withdrawal, then saves     |
| `saveBalance()`  | Writes the balance back to disk                      |

---

## ⚠️ Limitations

This is a learning project, not a secure banking system: the PIN is stored in plain text, there is a single account, and amounts are whole numbers (`int`).
