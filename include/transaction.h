#ifndef TRANSACTION_H
#define TRANSACTION_H

#include "money.h"

#include <string>
#include <chrono>

enum class TransactionType
{
    DEPOSIT,
    WITHDRAWAL,
    TRANSFER_IN,
    TRANSFER_OUT
};

class Transaction
{
private:
    unsigned long long transactionID;
    unsigned long long accountNumber;

    TransactionType type;

    Money amount;
    Money balanceAfterTransaction;

    std::chrono::system_clock::time_point timestamp;

public:
    Transaction(
        unsigned long long transactionID,
        unsigned long long accountNumber,
        TransactionType type,
        Money amount,
        Money balanceAfterTransaction
    );

    unsigned long long getTransactionID() const;
    unsigned long long getAccountNumber() const;

    TransactionType getType() const;

    Money getAmount() const;
    Money getBalanceAfterTransaction() const;

    std::string getTimestamp() const;

    void displayTransaction() const;
};

#endif