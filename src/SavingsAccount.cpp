#include "../include/SavingsAccount.h"
#include "../include/BankException.h"
#include <iostream>
#include <iomanip>

SavingsAccount::SavingsAccount(const std::string& accNo, const std::string& name,
                                double initialBalance, double rate)
    : Account(accNo, name, initialBalance),
      interestRate(rate),
      minimumBalance(500.0) // RBI mandated minimum, keeping it realistic
{
    if (initialBalance < minimumBalance)
        throw BankException("Initial deposit must be at least Rs." +
                            std::to_string(minimumBalance) + " for Savings account.");
}

void SavingsAccount::applyInterest() {
    double interest = balance * interestRate;
    balance += interest;
    logTransaction("Interest applied @ " + std::to_string(interestRate * 100)
                   + "% | Added Rs." + std::to_string(interest)
                   + " | Balance: Rs." + std::to_string(balance));
    std::cout << "  Interest of Rs." << std::fixed << std::setprecision(2)
              << interest << " applied to " << accountNumber << "\n";
}

bool SavingsAccount::withdraw(double amount) {
    if (amount <= 0) {
        std::cout << "  Invalid amount.\n";
        return false;
    }
    if (balance - amount < minimumBalance)
        throw MinimumBalanceException(minimumBalance);
    if (amount > balance)
        throw InsufficientFundsException(balance, amount);

    balance -= amount;
    logTransaction("Withdrew Rs." + std::to_string(amount)
                   + " | Balance: Rs." + std::to_string(balance));
    std::cout << "  Rs." << std::fixed << std::setprecision(2)
              << amount << " withdrawn. Remaining: Rs." << balance << "\n";
    return true;
}

void SavingsAccount::displayDetails() const {
    Account::displayDetails(); // calling parent first, then adding extra info
    std::cout << std::fixed << std::setprecision(2)
              << "  Interest   : " << interestRate * 100 << "% per annum\n"
              << "  Min Balance: Rs." << minimumBalance << "\n";
}
