#include <iostream>
#include <string>
#include <limits>
#include "../include/Bank.h"
#include "../include/BankException.h"

// global bank instance
Bank bank("VNIT National Bank");

// current logged-in customer (nullptr if not logged in)
std::shared_ptr<Customer> currentCustomer = nullptr;

// ─── Helpers ─────────────────────────────────────────────────────────────────

void clearInput() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int getChoice() {
    int ch;
    std::cin >> ch;
    clearInput();
    return ch;
}

double getAmount() {
    double amt;
    std::cout << "  Amount: Rs.";
    std::cin >> amt;
    clearInput();
    return amt;
}

void printLine() {
    std::cout << "  " << std::string(42, '=') << "\n";
}

// ─── Menus ───────────────────────────────────────────────────────────────────

void showMainMenu() {
    printLine();
    std::cout << "       VNIT National Bank\n";
    printLine();
    std::cout << "  1. Register as new customer\n"
              << "  2. Login\n"
              << "  3. Admin - View all customers\n"
              << "  4. Admin - Global transaction log\n"
              << "  5. Exit\n";
    printLine();
    std::cout << "  Choice: ";
}

void showCustomerMenu() {
    std::cout << "\n  Hello, " << currentCustomer->getName() << "!\n";
    printLine();
    std::cout << "  1. Open Savings Account\n"
              << "  2. Open Current Account\n"
              << "  3. Deposit\n"
              << "  4. Withdraw\n"
              << "  5. Transfer\n"
              << "  6. View my accounts\n"
              << "  7. Account statement\n"
              << "  8. Change PIN\n"
              << "  9. Logout\n";
    printLine();
    std::cout << "  Choice: ";
}

// ─── Handlers ────────────────────────────────────────────────────────────────

void handleRegister() {
    std::string name, phone, email, pin;
    std::cout << "\n  --- New Customer Registration ---\n";
    std::cout << "  Name  : "; std::getline(std::cin, name);
    std::cout << "  Phone : "; std::getline(std::cin, phone);
    std::cout << "  Email : "; std::getline(std::cin, email);
    std::cout << "  Set PIN: "; std::getline(std::cin, pin);

    try {
        bank.registerCustomer(name, phone, email, pin);
    } catch (const BankException& e) {
        std::cout << "  Error: " << e.what() << "\n";
    }
}

void handleLogin() {
    std::string id, pin;
    std::cout << "\n  Customer ID: "; std::getline(std::cin, id);
    std::cout << "  PIN        : "; std::getline(std::cin, pin);

    try {
        currentCustomer = bank.loginCustomer(id, pin);
    } catch (const BankException& e) {
        std::cout << "  Login failed: " << e.what() << "\n";
        currentCustomer = nullptr;
    }
}

void handleDeposit() {
    std::string accNo;
    std::cout << "  Account No: "; std::getline(std::cin, accNo);
    double amt = getAmount();
    try {
        bank.deposit(accNo, amt);
    } catch (const BankException& e) {
        std::cout << "  Error: " << e.what() << "\n";
    }
}

void handleWithdraw() {
    std::string accNo;
    std::cout << "  Account No: "; std::getline(std::cin, accNo);
    double amt = getAmount();
    try {
        bank.withdraw(accNo, amt);
    } catch (const BankException& e) {
        std::cout << "  Error: " << e.what() << "\n";
    }
}

void handleTransfer() {
    std::string from, to;
    std::cout << "  From Account: "; std::getline(std::cin, from);
    std::cout << "  To Account  : "; std::getline(std::cin, to);
    double amt = getAmount();
    try {
        bank.transfer(from, to, amt);
    } catch (const BankException& e) {
        std::cout << "  Error: " << e.what() << "\n";
    }
}

void handleStatement() {
    std::string accNo;
    std::cout << "  Account No: "; std::getline(std::cin, accNo);
    auto acc = bank.findAccount(accNo);
    if (!acc) {
        std::cout << "  Account not found.\n";
        return;
    }
    acc->printStatement();
}

void handleChangePin() {
    std::string oldPin, newPin;
    std::cout << "  Old PIN: "; std::getline(std::cin, oldPin);
    std::cout << "  New PIN: "; std::getline(std::cin, newPin);
    try {
        currentCustomer->changePin(oldPin, newPin);
    } catch (const BankException& e) {
        std::cout << "  Error: " << e.what() << "\n";
    }
}

void customerSession() {
    bool active = true;
    while (active) {
        showCustomerMenu();
        int ch = getChoice();
        switch (ch) {
            case 1: {
                double dep = getAmount();
                try { bank.openSavingsAccount(currentCustomer->getCustomerId(), dep); }
                catch (const BankException& e) { std::cout << "  Error: " << e.what() << "\n"; }
                break;
            }
            case 2: {
                double dep = getAmount();
                try { bank.openCurrentAccount(currentCustomer->getCustomerId(), dep); }
                catch (const BankException& e) { std::cout << "  Error: " << e.what() << "\n"; }
                break;
            }
            case 3:  handleDeposit();   break;
            case 4:  handleWithdraw();  break;
            case 5:  handleTransfer();  break;
            case 6:  currentCustomer->listAccounts(); break;
            case 7:  handleStatement(); break;
            case 8:  handleChangePin(); break;
            case 9:
                std::cout << "  Logged out.\n";
                currentCustomer = nullptr;
                active = false;
                break;
            default:
                std::cout << "  Invalid option.\n";
        }
    }
}

// ─── Entry Point ─────────────────────────────────────────────────────────────

int main() {
    std::cout << "\n";
    bool running = true;
    while (running) {
        showMainMenu();
        int ch = getChoice();
        switch (ch) {
            case 1: handleRegister(); break;
            case 2:
                handleLogin();
                if (currentCustomer) customerSession();
                break;
            case 3: bank.listAllCustomers();  break;
            case 4: bank.printGlobalLog();    break;
            case 5:
                std::cout << "  Goodbye!\n\n";
                running = false;
                break;
            default:
                std::cout << "  Invalid option.\n";
        }
    }
    return 0;
}
