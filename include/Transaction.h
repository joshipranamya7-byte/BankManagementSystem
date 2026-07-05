#pragma once
#include <string>

// keeping this simple — just a record of what happened
// considered using a proper DB but file I/O is fine for this scope

enum class TransactionType {
    DEPOSIT,
    WITHDRAWAL,
    TRANSFER_IN,
    TRANSFER_OUT,
    INTEREST,
    FEE
};

class Transaction {
private:
    static int counter;

    std::string txnId;
    std::string accountNumber;
    TransactionType type;
    double amount;
    double balanceAfter;
    std::string timestamp;
    std::string note;

public:
    Transaction(const std::string& accNo, TransactionType type,
                double amount, double balAfter, const std::string& note = "");

    void display() const;

    std::string getTxnId()      const { return txnId; }
    TransactionType getType()   const { return type; }
    double getAmount()          const { return amount; }
    std::string getTimestamp()  const { return timestamp; }

    static std::string typeToString(TransactionType t);
};
