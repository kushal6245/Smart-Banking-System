#ifndef ACCOUNT_H
#define ACCOUNT_H

#include "money.h"

#include <string>

enum class AccountType
{
    SAVINGS,
    CURRENT
};

enum class AccountStatus
{
    ACTIVE,
    FROZEN,
    CLOSED
};

class Account
{
protected:
    unsigned long long accountNumber;
    unsigned long long customerID;

    AccountType accountType;
    AccountStatus status;

    Money balance;

public:
    Account(
        unsigned long long accountNumber,
        unsigned long long customerID,
        AccountType accountType,
        Money initialBalance
    );

    virtual ~Account() = default;

    unsigned long long getAccountNumber() const;
    unsigned long long getCustomerID() const;

    Money getBalance() const;

    AccountType getAccountType() const;
    AccountStatus getStatus() const;

    virtual bool deposit(Money amount);

    virtual bool withdraw(Money amount) = 0;

    virtual void displayAccountDetails() const;

    void freezeAccount();
    void activateAccount();
    void closeAccount();
};

#endif