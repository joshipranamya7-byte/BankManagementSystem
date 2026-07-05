#pragma once
#include "Account.h"

// current account — overdraft allowed up to a limit
// businesses use this mostly, no interest earned
class CurrentAccount : public Account {
private:
    double overdraftLimit;
    double maintenanceFee; // charged monthly

public:
    CurrentAccount(const std::string& accNo, const std::string& name,
                   double initialBalance, double overdraft = 10000.0);

    void applyInterest() override; // no interest, just deducts maintenance fee
    bool withdraw(double amount) override;
    std::string getAccountType() const override { return "Current"; }
    void displayDetails() const override;

    double getOverdraftLimit() const { return overdraftLimit; }
};
