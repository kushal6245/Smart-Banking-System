#ifndef CURRENTACCOUNT_H
#define CURRENTACCOUNT_H

#include "account.h"

class CurrentAccount : public Account
{
private:
    static constexpr Money OVERDRAFT_LIMIT = 500000;

public:
    CurrentAccount(
        unsigned long long accountNumber,
        unsigned long long customerID,
        Money initialBalance
    );

    bool withdraw(Money amount) override;

    void displayAccountDetails() const override;
};

#endif