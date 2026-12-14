#ifndef SAVINGSACCOUNT_H
#define SAVINGSACCOUNT_H

#include "account.h"

class SavingsAccount : public Account
{
private:
    static constexpr Money MINIMUM_BALANCE = 100000;

public:
    SavingsAccount(
        unsigned long long accountNumber,
        unsigned long long customerID,
        Money initialBalance
    );

    bool withdraw(Money amount) override;

    void displayAccountDetails() const override;
};

#endif