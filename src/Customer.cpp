#include "../include/Customer.h"
#include "../include/BankException.h"
#include <iostream>
#include <algorithm>

Customer::Customer(const std::string& id, const std::string& n,
                   const std::string& ph, const std::string& em,
                   const std::string& p)
    : customerId(id), name(n), phone(ph), email(em), pin(p) {}

void Customer::addAccount(std::shared_ptr<Account> acc) {
    accounts.push_back(acc);
    std::cout << "  Account " << acc->getAccountNumber()
              << " linked to customer " << name << "\n";
}

bool Customer::removeAccount(const std::string& accNo) {
    auto it = std::find_if(accounts.begin(), accounts.end(),
        [&accNo](const std::shared_ptr<Account>& a) {
            return a->getAccountNumber() == accNo;
        });
    if (it == accounts.end()) return false;
    accounts.erase(it);
    return true;
}

std::shared_ptr<Account> Customer::getAccount(const std::string& accNo) const {
    for (const auto& acc : accounts)
        if (acc->getAccountNumber() == accNo)
            return acc;
    return nullptr;
}

void Customer::listAccounts() const {
    if (accounts.empty()) {
        std::cout << "  No accounts found.\n";
        return;
    }
    std::cout << "\n  Accounts under " << name << ":\n";
    std::cout << "  " << std::string(40, '-') << "\n";
    for (const auto& acc : accounts)
        acc->displayDetails();
}

void Customer::changePin(const std::string& oldPin, const std::string& newPin) {
    if (oldPin != pin)
        throw InvalidPinException();
    if (newPin.length() < 4)
        throw BankException("PIN must be at least 4 digits.");
    pin = newPin;
    std::cout << "  PIN changed successfully.\n";
}

void Customer::displayProfile() const {
    std::cout << "\n  ---- Customer Profile ----\n"
              << "  ID    : " << customerId << "\n"
              << "  Name  : " << name       << "\n"
              << "  Phone : " << phone      << "\n"
              << "  Email : " << email      << "\n"
              << "  Accounts: " << accounts.size() << "\n";
}
