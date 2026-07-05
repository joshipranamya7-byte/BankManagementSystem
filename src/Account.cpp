#include "../include/Account.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <chrono>

Account::Account(const std::string& accNo, const std::string& name, double initialBalance)
    : accountNumber(accNo), holderName(name), balance(initialBalance) {
    logTransaction("Account opened with initial balance Rs." + std::to_string(initialBalance));
}

std::string Account::getCurrentTime() const {
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::string ts = std::ctime(&t);
    // ctime adds \n at end, trimming it
    if (!ts.empty() && ts.back() == '\n') ts.pop_back();
    return ts;
}

void Account::logTransaction(const std::string& entry) {
    transactionHistory.push_back("[" + getCurrentTime() + "] " + entry);
}

void Account::deposit(double amount) {
    if (amount <= 0) {
        std::cout << "  deposit amount must be positive.\n";
        return;
    }
    balance += amount;
    logTransaction("Deposited Rs." + std::to_string(amount)
                   + " | Balance: Rs." + std::to_string(balance));
    std::cout << "  Rs." << std::fixed << std::setprecision(2) << amount
              << " deposited. New balance: Rs." << balance << "\n";
}

void Account::displayDetails() const {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "  Account No : " << accountNumber << "\n"
              << "  Holder     : " << holderName    << "\n"
              << "  Type       : " << getAccountType() << "\n"
              << "  Balance    : Rs." << balance    << "\n";
}

void Account::printStatement() const {
    std::cout << "\n  ---- Statement for " << accountNumber << " ----\n";
    if (transactionHistory.empty()) {
        std::cout << "  No transactions yet.\n";
        return;
    }
    for (const auto& entry : transactionHistory)
        std::cout << "  " << entry << "\n";
    std::cout << "  ----------------------------------------\n";
}
