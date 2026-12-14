#ifndef BANK_H
#define BANK_H

#include <unordered_map>
#include <vector>
#include <memory>
#include <string>

#include "customer.h"
#include "account.h"
#include "transaction.h"
#include "money.h"

class Bank
{
private:
    std::unordered_map<unsigned long long, Customer> customers;

    std::unordered_map<
        unsigned long long,
        std::unique_ptr<Account>
    > accounts;

    std::vector<Transaction> transactions;

    unsigned long long nextCustomerID;
    unsigned long long nextAccountNumber;
    unsigned long long nextTransactionID;

public:
    Bank();

    unsigned long long registerCustomer(
        const std::string& name,
        const std::string& email,
        const std::string& phoneNumber,
        const std::string& aadhaar,
        const std::string& pan,
        const std::string& address
    );

    unsigned long long openAccount(
        const std::string& customerIdentifier,
        AccountType type,
        Money initialDeposit
    );

    bool deposit(unsigned long long accountNumber, Money amount);

    bool withdraw(unsigned long long accountNumber, Money amount);

    bool transfer(
        unsigned long long senderAccount,
        unsigned long long receiverAccount,
        Money amount
    );

    const Customer* findCustomer(
        const std::string& identifier
    ) const;

    Account* findAccount(unsigned long long accountNumber);

    const Account* findAccount(
        unsigned long long accountNumber
    ) const;

    std::vector<Transaction> getTransactionHistory(
        unsigned long long accountNumber
    ) const;

    void displayAllCustomers() const;
    void displayAllAccounts() const;
};

#endif