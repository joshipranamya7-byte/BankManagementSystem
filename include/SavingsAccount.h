#pragma once
#include "Account.h"

// savings account — has a minimum balance requirement
// tried setting it to 0 once, broke everything lol
class SavingsAccount : public Account {
private:
    double interestRate;
    double minimumBalance;

public:
    SavingsAccount(const std::string& accNo, const std::string& name,
                   double initialBalance, double rate = 0.04);

    void applyInterest() override;
    bool withdraw(double amount) override;
    std::string getAccountType() const override { return "Savings"; }
    void displayDetails() const override;

    double getInterestRate()   const { return interestRate; }
    double getMinimumBalance() const { return minimumBalance; }
};
