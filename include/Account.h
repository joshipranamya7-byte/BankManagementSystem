#pragma once
#include <string>
#include <vector>
#include <ctime>

// base class for all account types
// keeping it abstract so nobody accidentally instantiates a plain "Account"
// learned this the hard way in DS lab when things got messy

class Account {
protected:
    std::string accountNumber;
    std::string holderName;
    double balance;
    std::vector<std::string> transactionHistory;

    // utility to get current timestamp as string
    std::string getCurrentTime() const;

    // helper to log every transaction
    void logTransaction(const std::string& entry);

public:
    Account(const std::string& accNo, const std::string& name, double initialBalance);
    virtual ~Account() {}

    // pure virtual — every account type must define how interest works
    virtual void applyInterest() = 0;

    // pure virtual — each type has different withdrawal rules
    virtual bool withdraw(double amount) = 0;

    virtual void deposit(double amount);
    virtual void displayDetails() const;
    virtual std::string getAccountType() const = 0;

    // getters
    std::string getAccountNumber() const { return accountNumber; }
    std::string getHolderName()    const { return holderName; }
    double      getBalance()       const { return balance; }

    void printStatement() const;
};
