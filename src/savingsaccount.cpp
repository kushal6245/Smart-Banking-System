#include "savingsaccount.h"
#include "money.h"

#include <iostream>
#include <stdexcept>

SavingsAccount::SavingsAccount(
    unsigned long long accountNumber,
    unsigned long long customerID,
    Money initialBalance
)
    : Account(
        accountNumber,
        customerID,
        AccountType::SAVINGS,
        initialBalance
    )
{
    if (initialBalance < MINIMUM_BALANCE)
    {
        throw std::invalid_argument(
            "Savings account requires minimum balance of Rs. 1000."
        );
    }
}

bool SavingsAccount::withdraw(Money amount)
{
    if (status != AccountStatus::ACTIVE || amount <= 0)
    {
        return false;
    }

    if (balance - amount < MINIMUM_BALANCE)
    {
        return false;
    }

    balance -= amount;

    return true;
}

void SavingsAccount::displayAccountDetails() const
{
    Account::displayAccountDetails();

    std::cout << "Account Type   : Savings\n";
    std::cout << "Minimum Balance: Rs. 1000.00\n";
}