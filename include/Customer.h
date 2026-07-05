#pragma once
#include <string>
#include <vector>
#include <memory>
#include "Account.h"

// one customer can hold multiple accounts
// using shared_ptr here because raw pointers were causing double-free issues
// spent like 2 hours debugging that before switching

class Customer {
private:
    std::string customerId;
    std::string name;
    std::string phone;
    std::string email;
    std::string pin; // hashed ideally but storing plain for now, TODO
    std::vector<std::shared_ptr<Account>> accounts;

public:
    Customer(const std::string& id, const std::string& name,
             const std::string& phone, const std::string& email,
             const std::string& pin);

    void addAccount(std::shared_ptr<Account> acc);
    bool removeAccount(const std::string& accNo);

    std::shared_ptr<Account> getAccount(const std::string& accNo) const;
    void listAccounts() const;

    bool verifyPin(const std::string& inputPin) const { return pin == inputPin; }
    void changePin(const std::string& oldPin, const std::string& newPin);

    // getters
    std::string getCustomerId() const { return customerId; }
    std::string getName()       const { return name; }
    std::string getPhone()      const { return phone; }
    std::string getEmail()      const { return email; }

    void displayProfile() const;
};
