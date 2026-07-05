#pragma once
#include <stdexcept>
#include <string>

// custom exceptions — way cleaner than returning error codes everywhere
// professor mentioned this in OOP lecture and it actually makes sense now

class BankException : public std::runtime_error {
public:
    explicit BankException(const std::string& msg)
        : std::runtime_error(msg) {}
};

class InsufficientFundsException : public BankException {
private:
    double available;
    double requested;
public:
    InsufficientFundsException(double avail, double req)
        : BankException("Insufficient funds. Available: Rs." + std::to_string(avail)
                        + " Requested: Rs." + std::to_string(req)),
          available(avail), requested(req) {}

    double getAvailable()  const { return available; }
    double getRequested()  const { return requested; }
};

class AccountNotFoundException : public BankException {
public:
    explicit AccountNotFoundException(const std::string& accNo)
        : BankException("Account not found: " + accNo) {}
};

class InvalidPinException : public BankException {
public:
    InvalidPinException()
        : BankException("Invalid PIN entered.") {}
};

class MinimumBalanceException : public BankException {
private:
    double minBalance;
public:
    explicit MinimumBalanceException(double minBal)
        : BankException("Cannot withdraw. Minimum balance of Rs." +
                        std::to_string(minBal) + " must be maintained."),
          minBalance(minBal) {}
};
