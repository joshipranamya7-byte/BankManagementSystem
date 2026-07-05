#include "../include/CurrentAccount.h"
#include "../include/BankException.h"
#include <iostream>
#include <iomanip>

CurrentAccount::CurrentAccount(const std::string& accNo, const std::string& name,
                                double initialBalance, double overdraft)
    : Account(accNo, name, initialBalance),
      overdraftLimit(overdraft),
      maintenanceFee(200.0) // Rs.200/month maintenance, similar to real banks
{}

void CurrentAccount::applyInterest() {
    // current accounts don't earn interest — they pay a maintenance fee instead
    if (balance >= maintenanceFee) {
        balance -= maintenanceFee;
        logTransaction("Monthly maintenance fee Rs." + std::to_string(maintenanceFee)
                       + " deducted | Balance: Rs." + std::to_string(balance));
        std::cout << "  Maintenance fee Rs." << std::fixed << std::setprecision(2)
                  << maintenanceFee << " deducted from " << accountNumber << "\n";
    } else {
        std::cout << "  Warning: Low balance on " << accountNumber
                  << ", maintenance fee waived.\n";
    }
}

bool CurrentAccount::withdraw(double amount) {
    if (amount <= 0) {
        std::cout << "  Invalid amount.\n";
        return false;
    }
    // overdraft: can go negative up to the limit
    if (balance - amount < -overdraftLimit)
        throw InsufficientFundsException(balance + overdraftLimit, amount);

    balance -= amount;
    logTransaction("Withdrew Rs." + std::to_string(amount)
                   + " | Balance: Rs." + std::to_string(balance));
    std::cout << "  Rs." << std::fixed << std::setprecision(2)
              << amount << " withdrawn. Balance: Rs." << balance << "\n";

    if (balance < 0)
        std::cout << "  Note: Account is in overdraft by Rs."
                  << std::abs(balance) << "\n";
    return true;
}

void CurrentAccount::displayDetails() const {
    Account::displayDetails();
    std::cout << std::fixed << std::setprecision(2)
              << "  Overdraft  : Rs." << overdraftLimit << "\n"
              << "  Maint. Fee : Rs." << maintenanceFee << "/month\n";
}
