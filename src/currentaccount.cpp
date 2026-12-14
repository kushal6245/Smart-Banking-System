#include "currentaccount.h"
#include "money.h"

#include <iostream>
#include <limits>

CurrentAccount::CurrentAccount(
    unsigned long long accountNumber,
    unsigned long long customerID,
    Money initialBalance
)
    : Account(
        accountNumber,
        customerID,
        AccountType::CURRENT,
        initialBalance
    )
{
}

bool CurrentAccount::withdraw(Money amount)
{
    if (status != AccountStatus::ACTIVE || amount <= 0)
    {
        return false;
    }

    if (amount > balance + OVERDRAFT_LIMIT)
    {
        return false;
    }

    balance -= amount;

    return true;
}

void CurrentAccount::displayAccountDetails() const
{
    Account::displayAccountDetails();

    std::cout << "Account Type   : Current\n";
    std::cout << "Overdraft Limit: Rs. 5000.00\n";
}