# Bank Management System — C++

A console-based Bank Management System built in C++17, written as part of internship prep at VNIT Nagpur. Covers all core OOP concepts with a realistic banking flow.

---

## OOP Concepts Covered

| Concept | Where |
|---|---|
| **Classes & Objects** | `Account`, `Customer`, `Transaction`, `Bank` |
| **Inheritance** | `SavingsAccount` and `CurrentAccount` extend `Account` |
| **Polymorphism** | `withdraw()`, `applyInterest()`, `displayDetails()` — runtime dispatch via virtual functions |
| **Abstraction** | `Account` is abstract — pure virtual functions enforce the contract |
| **Encapsulation** | All data members are private/protected; controlled via getters/setters |
| **Exception Handling** | Custom hierarchy: `BankException` → `InsufficientFundsException`, `MinimumBalanceException`, etc. |
| **Smart Pointers** | `shared_ptr<Account>`, `shared_ptr<Customer>` — no raw pointer memory management |
| **STL** | `std::map`, `std::vector`, `std::string` used throughout |
| **File I/O** | Counter state persisted to `bank_data.txt` across sessions |
| **Enum Class** | `TransactionType` — scoped enum for transaction categorization |

---

## Project Structure

```
BankManagementSystem/
├── include/
│   ├── Account.h           # Abstract base class
│   ├── SavingsAccount.h    # Extends Account (min balance, interest)
│   ├── CurrentAccount.h    # Extends Account (overdraft, maintenance fee)
│   ├── Customer.h          # Holds multiple accounts, PIN auth
│   ├── Transaction.h       # Transaction record with enum type
│   ├── Bank.h              # Core system: registration, login, operations
│   └── BankException.h     # Custom exception hierarchy
├── src/
│   ├── main.cpp            # CLI entry point
│   ├── Account.cpp
│   ├── SavingsAccount.cpp
│   ├── CurrentAccount.cpp
│   ├── Customer.cpp
│   ├── Transaction.cpp
│   └── Bank.cpp
└── Makefile
```

---

## How to Build and Run

```bash
# Build
make

# Run
./bank

# Or both at once
make run

# Clean build files
make clean
```

Requires g++ with C++17 support.

---

## Features

- Register customers with PIN-based authentication
- Open Savings (min balance Rs.500, 4% interest) or Current accounts (Rs.10,000 overdraft)
- Deposit, withdraw, transfer between accounts
- Custom exception handling for insufficient funds, min balance violations, invalid PIN
- Per-account transaction history / statement
- Global transaction log
- Counter persistence across sessions via file I/O
- Admin view for all customers and transactions

---

## Key Design Decisions

- `Account` is a pure abstract class — instantiating it directly is a compile error
- `SavingsAccount::withdraw()` enforces minimum balance before deducting
- `CurrentAccount` allows overdraft up to a set limit instead of blocking the withdrawal
- `shared_ptr` used throughout to avoid memory leaks from manual `delete`
- Custom exceptions carry contextual data (available balance, requested amount) so the caller can display meaningful messages
- `Bank::transfer()` withdraws from source first — if it throws, destination is untouched (partial transfer safety)
