#include "transaction.h"
#include "colors.h"
#include "money.h"

#include <iostream>
#include <ctime>

Transaction::Transaction(
    unsigned long long transactionID,
    unsigned long long accountNumber,
    TransactionType type,
    Money amount,
    Money balanceAfterTransaction
)
    : transactionID(transactionID),
      accountNumber(accountNumber),
      type(type),
      amount(amount),
      balanceAfterTransaction(balanceAfterTransaction),
      timestamp(std::chrono::system_clock::now())
{
}

unsigned long long Transaction::getTransactionID() const
{
    return transactionID;
}

unsigned long long Transaction::getAccountNumber() const
{
    return accountNumber;
}

TransactionType Transaction::getType() const
{
    return type;
}

Money Transaction::getAmount() const
{
    return amount;
}

Money Transaction::getBalanceAfterTransaction() const
{
    return balanceAfterTransaction;
}

std::string Transaction::getTimestamp() const
{
    std::time_t time =
        std::chrono::system_clock::to_time_t(timestamp);

    std::tm localTime{};

#ifdef _WIN32
    localtime_s(&localTime, &time);
#else
    localtime_r(&time, &localTime);
#endif

    char buffer[30];

    std::strftime(
        buffer,
        sizeof(buffer),
        "%d-%m-%Y %H:%M:%S",
        &localTime
    );

    return buffer;
}

void Transaction::displayTransaction() const
{
    std::cout << Colors::CYAN
              << "\nTransaction Details\n"
              << Colors::RESET;

    std::cout << "Transaction ID : " << transactionID << '\n';
    std::cout << "Account Number : " << accountNumber << '\n';

    std::cout << "Type           : ";

    switch (type)
    {
        case TransactionType::DEPOSIT:
            std::cout << "Deposit";
            break;

        case TransactionType::WITHDRAWAL:
            std::cout << "Withdrawal";
            break;

        case TransactionType::TRANSFER_IN:
            std::cout << "Transfer In";
            break;

        case TransactionType::TRANSFER_OUT:
            std::cout << "Transfer Out";
            break;
    }

    std::cout << '\n';

    std::cout << "Amount         : "
              << formatMoney(amount) << '\n';

    std::cout << "Balance After  : "
              << formatMoney(balanceAfterTransaction) << '\n';

    std::cout << "Date & Time    : "
              << getTimestamp() << '\n';
}