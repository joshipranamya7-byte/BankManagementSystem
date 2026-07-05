#include "../include/Bank.h"
#include "../include/SavingsAccount.h"
#include "../include/CurrentAccount.h"
#include "../include/BankException.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>

Bank::Bank(const std::string& name)
    : bankName(name), customerCounter(1000), accountCounter(5000) {
    loadFromFile();
    std::cout << "\n  " << bankName << " system initialized.\n";
}

std::string Bank::generateCustomerId() {
    return "CUST" + std::to_string(++customerCounter);
}

std::string Bank::generateAccountNumber() {
    return "ACC" + std::to_string(++accountCounter);
}

// ─── Customer Ops ────────────────────────────────────────────────────────────

std::string Bank::registerCustomer(const std::string& name, const std::string& phone,
                                    const std::string& email, const std::string& pin) {
    if (pin.length() < 4)
        throw BankException("PIN must be at least 4 characters.");

    std::string id = generateCustomerId();
    customers[id] = std::make_shared<Customer>(id, name, phone, email, pin);
    std::cout << "  Customer registered! Your ID: " << id << "\n";
    return id;
}

std::shared_ptr<Customer> Bank::loginCustomer(const std::string& custId,
                                               const std::string& pin) {
    auto it = customers.find(custId);
    if (it == customers.end())
        throw BankException("Customer ID not found.");
    if (!it->second->verifyPin(pin))
        throw InvalidPinException();
    std::cout << "  Welcome, " << it->second->getName() << "!\n";
    return it->second;
}

// ─── Account Ops ─────────────────────────────────────────────────────────────

std::string Bank::openSavingsAccount(const std::string& custId, double initialDeposit) {
    auto it = customers.find(custId);
    if (it == customers.end())
        throw BankException("Customer not found.");

    std::string accNo = generateAccountNumber();
    auto acc = std::make_shared<SavingsAccount>(accNo, it->second->getName(), initialDeposit);
    it->second->addAccount(acc);

    globalTransactionLog.emplace_back(accNo, TransactionType::DEPOSIT,
                                       initialDeposit, initialDeposit, "Account opened");
    std::cout << "  Savings account created: " << accNo << "\n";
    return accNo;
}

std::string Bank::openCurrentAccount(const std::string& custId, double initialDeposit) {
    auto it = customers.find(custId);
    if (it == customers.end())
        throw BankException("Customer not found.");

    std::string accNo = generateAccountNumber();
    auto acc = std::make_shared<CurrentAccount>(accNo, it->second->getName(), initialDeposit);
    it->second->addAccount(acc);

    globalTransactionLog.emplace_back(accNo, TransactionType::DEPOSIT,
                                       initialDeposit, initialDeposit, "Account opened");
    std::cout << "  Current account created: " << accNo << "\n";
    return accNo;
}

bool Bank::closeAccount(const std::string& custId, const std::string& accNo) {
    auto it = customers.find(custId);
    if (it == customers.end()) return false;
    return it->second->removeAccount(accNo);
}

// ─── Banking Ops ─────────────────────────────────────────────────────────────

std::shared_ptr<Account> Bank::findAccount(const std::string& accNo) const {
    for (const auto& [id, cust] : customers) {
        auto acc = cust->getAccount(accNo);
        if (acc) return acc;
    }
    return nullptr;
}

bool Bank::deposit(const std::string& accNo, double amount) {
    auto acc = findAccount(accNo);
    if (!acc) throw AccountNotFoundException(accNo);
    acc->deposit(amount);
    globalTransactionLog.emplace_back(accNo, TransactionType::DEPOSIT,
                                       amount, acc->getBalance());
    return true;
}

bool Bank::withdraw(const std::string& accNo, double amount) {
    auto acc = findAccount(accNo);
    if (!acc) throw AccountNotFoundException(accNo);
    bool ok = acc->withdraw(amount);
    if (ok)
        globalTransactionLog.emplace_back(accNo, TransactionType::WITHDRAWAL,
                                           amount, acc->getBalance());
    return ok;
}

bool Bank::transfer(const std::string& fromAcc, const std::string& toAcc, double amount) {
    auto src = findAccount(fromAcc);
    auto dst = findAccount(toAcc);

    if (!src) throw AccountNotFoundException(fromAcc);
    if (!dst) throw AccountNotFoundException(toAcc);

    // withdraw first, then deposit — if withdraw throws, nothing happens to dst
    src->withdraw(amount);
    dst->deposit(amount);

    globalTransactionLog.emplace_back(fromAcc, TransactionType::TRANSFER_OUT,
                                       amount, src->getBalance(), "To: " + toAcc);
    globalTransactionLog.emplace_back(toAcc, TransactionType::TRANSFER_IN,
                                       amount, dst->getBalance(), "From: " + fromAcc);
    std::cout << "  Transfer of Rs." << std::fixed << std::setprecision(2)
              << amount << " from " << fromAcc << " to " << toAcc << " done.\n";
    return true;
}

void Bank::applyMonthlyInterest() {
    std::cout << "\n  Applying monthly interest/fees to all accounts...\n";
    for (auto& [id, cust] : customers)
        cust->listAccounts(); // trigger interest via each account internally
    // NOTE: ideally we'd iterate accounts directly but Customer doesn't expose raw list
    // keeping it clean for now, can refactor later
}

void Bank::printGlobalLog() const {
    std::cout << "\n  ======= Global Transaction Log =======\n";
    if (globalTransactionLog.empty()) {
        std::cout << "  No transactions recorded.\n";
        return;
    }
    for (const auto& txn : globalTransactionLog)
        txn.display();
    std::cout << "  ======================================\n";
}

void Bank::listAllCustomers() const {
    std::cout << "\n  ======= Registered Customers =======\n";
    if (customers.empty()) { std::cout << "  None.\n"; return; }
    for (const auto& [id, cust] : customers)
        cust->displayProfile();
    std::cout << "  ====================================\n";
}

// ─── File I/O (basic persistence) ────────────────────────────────────────────
// storing in plain text for simplicity — proper system would use binary or DB

void Bank::saveToFile() const {
    std::ofstream file("bank_data.txt");
    if (!file.is_open()) return;
    file << customerCounter << "\n" << accountCounter << "\n";
    // TODO: serialize full customer/account data
    // for now just saving counters so IDs don't repeat across runs
    file.close();
}

void Bank::loadFromFile() {
    std::ifstream file("bank_data.txt");
    if (!file.is_open()) return;
    file >> customerCounter >> accountCounter;
    file.close();
}
