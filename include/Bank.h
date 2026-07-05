#pragma once
#include <string>
#include <map>
#include <memory>
#include <vector>
#include "Customer.h"
#include "Transaction.h"

// Bank is essentially a singleton — there should only be one instance
// didn't implement full singleton pattern but kept constructor private-ish
// just using one global instance in main for simplicity

class Bank {
private:
    std::string bankName;
    std::map<std::string, std::shared_ptr<Customer>> customers;
    std::vector<Transaction> globalTransactionLog;

    int customerCounter;
    int accountCounter;

    std::string generateCustomerId();
    std::string generateAccountNumber();

    // file I/O for persistence
    void saveToFile() const;
    void loadFromFile();

public:
    explicit Bank(const std::string& name);

    // customer operations
    std::string registerCustomer(const std::string& name, const std::string& phone,
                                  const std::string& email, const std::string& pin);

    std::shared_ptr<Customer> loginCustomer(const std::string& custId,
                                             const std::string& pin);

    // account operations
    std::string openSavingsAccount(const std::string& custId, double initialDeposit);
    std::string openCurrentAccount(const std::string& custId, double initialDeposit);
    bool closeAccount(const std::string& custId, const std::string& accNo);

    // banking operations
    bool deposit(const std::string& accNo, double amount);
    bool withdraw(const std::string& accNo, double amount);
    bool transfer(const std::string& fromAcc, const std::string& toAcc, double amount);

    void applyMonthlyInterest(); // run this once a month ideally
    void printGlobalLog() const;

    // admin stuff
    void listAllCustomers() const;

    std::shared_ptr<Account> findAccount(const std::string& accNo) const;

    ~Bank() { saveToFile(); }
};
