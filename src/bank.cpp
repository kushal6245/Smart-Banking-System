#include "bank.h"
#include "savingsaccount.h"
#include "currentaccount.h"
#include "bankvalidator.h"
#include "colors.h"

#include <iostream>
#include <stdexcept>
#include <utility>

Bank::Bank()
    : nextCustomerID(1001),
      nextAccountNumber(1000000001),
      nextTransactionID(1)
{
}

unsigned long long Bank::registerCustomer(
    const std::string& name,
    const std::string& email,
    const std::string& phoneNumber,
    const std::string& aadhaar,
    const std::string& pan,
    const std::string& address
)
{
    if (!BankValidator::isValidName(name) ||
        !BankValidator::isValidEmail(email) ||
        !BankValidator::isValidPhone(phoneNumber) ||
        !BankValidator::isValidAadhaar(aadhaar) ||
        !BankValidator::isValidPAN(pan) ||
        address.empty())
    {
        throw std::invalid_argument("Invalid customer information.");
    }

    if (findCustomer(phoneNumber) ||
        findCustomer(aadhaar) ||
        findCustomer(pan))
    {
        throw std::invalid_argument("Customer already registered.");
    }

    unsigned long long id = nextCustomerID++;

    customers.emplace(
        id,
        Customer(
            id,
            name,
            email,
            phoneNumber,
            aadhaar,
            pan,
            address
        )
    );

    return id;
}

unsigned long long Bank::openAccount(
    const std::string& customerIdentifier,
    AccountType type,
    Money initialDeposit
)
{
    const Customer* customer = findCustomer(customerIdentifier);

    if (!customer)
        throw std::invalid_argument("Customer not found.");

    if (!BankValidator::isValidAmount(initialDeposit))
        throw std::invalid_argument("Invalid initial deposit.");

    unsigned long long accountNumber = nextAccountNumber++;

    std::unique_ptr<Account> account;

    if (type == AccountType::SAVINGS)
    {
        account = std::make_unique<SavingsAccount>(
            accountNumber,
            customer->getCustomerID(),
            initialDeposit
        );
    }
    else if (type == AccountType::CURRENT)
    {
        account = std::make_unique<CurrentAccount>(
            accountNumber,
            customer->getCustomerID(),
            initialDeposit
        );
    }
    else
    {
        throw std::invalid_argument("Invalid account type.");
    }

    accounts.emplace(accountNumber, std::move(account));

    transactions.emplace_back(
        nextTransactionID++,
        accountNumber,
        TransactionType::DEPOSIT,
        initialDeposit,
        initialDeposit
    );

    return accountNumber;
}

bool Bank::deposit(
    unsigned long long accountNumber,
    Money amount
)
{
    Account* account = findAccount(accountNumber);

    if (!account || !BankValidator::isValidAmount(amount))
        return false;

    if (!account->deposit(amount))
        return false;

    transactions.emplace_back(
        nextTransactionID++,
        accountNumber,
        TransactionType::DEPOSIT,
        amount,
        account->getBalance()
    );

    return true;
}

bool Bank::withdraw(
    unsigned long long accountNumber,
    Money amount
)
{
    Account* account = findAccount(accountNumber);

    if (!account || !BankValidator::isValidAmount(amount))
        return false;

    if (!account->withdraw(amount))
        return false;

    transactions.emplace_back(
        nextTransactionID++,
        accountNumber,
        TransactionType::WITHDRAWAL,
        amount,
        account->getBalance()
    );

    return true;
}

bool Bank::transfer(
    unsigned long long senderAccount,
    unsigned long long receiverAccount,
    Money amount
)
{
    if (senderAccount == receiverAccount ||
        !BankValidator::isValidAmount(amount))
        return false;

    Account* sender = findAccount(senderAccount);
    Account* receiver = findAccount(receiverAccount);

    if (!sender || !receiver)
        return false;

    if (receiver->getStatus() != AccountStatus::ACTIVE)
        return false;

    if (!sender->withdraw(amount))
        return false;

    if (!receiver->deposit(amount))
    {
        sender->deposit(amount);
        return false;
    }

    transactions.emplace_back(
        nextTransactionID++,
        senderAccount,
        TransactionType::TRANSFER_OUT,
        amount,
        sender->getBalance()
    );

    transactions.emplace_back(
        nextTransactionID++,
        receiverAccount,
        TransactionType::TRANSFER_IN,
        amount,
        receiver->getBalance()
    );

    return true;
}

const Customer* Bank::findCustomer(
    const std::string& identifier
) const
{
    for (const auto& entry : customers)
    {
        const Customer& customer = entry.second;

        if (customer.getPhoneNumber() == identifier ||
            customer.getAadhaar() == identifier ||
            customer.getPAN() == identifier)
        {
            return &customer;
        }
    }

    return nullptr;
}

Account* Bank::findAccount(unsigned long long accountNumber)
{
    auto it = accounts.find(accountNumber);

    if (it == accounts.end())
        return nullptr;

    return it->second.get();
}

const Account* Bank::findAccount(
    unsigned long long accountNumber
) const
{
    auto it = accounts.find(accountNumber);

    if (it == accounts.end())
        return nullptr;

    return it->second.get();
}

std::vector<Transaction> Bank::getTransactionHistory(
    unsigned long long accountNumber
) const
{
    std::vector<Transaction> history;

    for (const auto& transaction : transactions)
    {
        if (transaction.getAccountNumber() == accountNumber)
            history.push_back(transaction);
    }

    return history;
}

void Bank::displayAllCustomers() const
{
    if (customers.empty())
    {
        std::cout << Colors::YELLOW
                  << "\nNo customers registered.\n"
                  << Colors::RESET;
        return;
    }

    std::cout << "\n"
              << Colors::CYAN
              << "ALL CUSTOMER DETAILS\n"
              << Colors::RESET;

    for (const auto& entry : customers)
    {
        std::cout << "\n----------------------------\n";

        entry.second.displayCustomerDetails();

        std::cout << "----------------------------\n";
    }

    std::cout << '\n';
}

void Bank::displayAllAccounts() const
{
    if (accounts.empty())
    {
        std::cout << Colors::YELLOW
                  << "\nNo accounts available.\n"
                  << Colors::RESET;
        return;
    }

    std::cout << "\n"
              << Colors::CYAN
              << "ALL ACCOUNT DETAILS\n"
              << Colors::RESET;

    for (const auto& entry : accounts)
    {
        std::cout << "\n----------------------------\n";

        entry.second->displayAccountDetails();

        std::cout << "----------------------------\n";
    }

    std::cout << '\n';
}