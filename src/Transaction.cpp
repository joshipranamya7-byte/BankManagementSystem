#include "../include/Transaction.h"
#include <iostream>
#include <iomanip>
#include <chrono>
#include <ctime>

int Transaction::counter = 1000;

Transaction::Transaction(const std::string& accNo, TransactionType t,
                         double amt, double balAfter, const std::string& n)
    : accountNumber(accNo), type(t), amount(amt), balanceAfter(balAfter), note(n)
{
    txnId = "TXN" + std::to_string(++counter);

    auto now = std::chrono::system_clock::now();
    std::time_t t_ = std::chrono::system_clock::to_time_t(now);
    std::string ts = std::ctime(&t_);
    if (!ts.empty() && ts.back() == '\n') ts.pop_back();
    timestamp = ts;
}

std::string Transaction::typeToString(TransactionType t) {
    switch (t) {
        case TransactionType::DEPOSIT:      return "DEPOSIT";
        case TransactionType::WITHDRAWAL:   return "WITHDRAWAL";
        case TransactionType::TRANSFER_IN:  return "TRANSFER IN";
        case TransactionType::TRANSFER_OUT: return "TRANSFER OUT";
        case TransactionType::INTEREST:     return "INTEREST";
        case TransactionType::FEE:          return "FEE";
        default:                            return "UNKNOWN";
    }
}

void Transaction::display() const {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "  [" << txnId << "] " << typeToString(type)
              << " | Acc: " << accountNumber
              << " | Rs." << amount
              << " | Bal: Rs." << balanceAfter;
    if (!note.empty()) std::cout << " | " << note;
    std::cout << "\n  @ " << timestamp << "\n";
}
