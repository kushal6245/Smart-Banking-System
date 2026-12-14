#include "account.h"
#include "colors.h"
#include "money.h"

#include <iostream>
#include <stdexcept>
#include <limits>

Account::Account(
    unsigned long long accountNumber,
    unsigned long long customerID,
    AccountType accountType,
    Money initialBalance
)
    : accountNumber(accountNumber),
      customerID(customerID),
      accountType(accountType),
      status(AccountStatus::ACTIVE),
      balance(initialBalance)
{
    if (initialBalance < 0)
    {
        throw std::invalid_argument(
            "Initial balance cannot be negative."
        );
    }
}

unsigned long long Account::getAccountNumber() const
{
    return accountNumber;
}

unsigned long long Account::getCustomerID() const
{
    return customerID;
}

Money Account::getBalance() const
{
    return balance;
}

AccountType Account::getAccountType() const
{
    return accountType;
}

AccountStatus Account::getStatus() const
{
    return status;
}

bool Account::deposit(Money amount)
{
    if (status != AccountStatus::ACTIVE || amount <= 0)
    {
        return false;
    }

    if (balance > std::numeric_limits<Money>::max() - amount)
    {
        return false;
    }

    balance += amount;

    return true;
}

void Account::displayAccountDetails() const
{
    std::cout << "Account Number : " << accountNumber << '\n';
    std::cout << "Customer ID    : " << customerID << '\n';

    std::cout << "Balance        : "
              << formatMoney(balance) << '\n';

    std::cout << "Account Status : ";

    switch (status)
    {
        case AccountStatus::ACTIVE:
            std::cout << "Active\n";
            break;

        case AccountStatus::FROZEN:
            std::cout << "Frozen\n";
            break;

        case AccountStatus::CLOSED:
            std::cout << "Closed\n";
            break;
    }
}

void Account::freezeAccount()
{
    if (status == AccountStatus::ACTIVE)
    {
        status = AccountStatus::FROZEN;
    }
}

void Account::activateAccount()
{
    if (status == AccountStatus::FROZEN)
    {
        status = AccountStatus::ACTIVE;
    }
}

void Account::closeAccount()
{
    if (balance == 0)
    {
        status = AccountStatus::CLOSED;
    }
}