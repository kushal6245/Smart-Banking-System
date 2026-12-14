#include "bank.h"
#include "colors.h"
#include "money.h"

#include <iostream>
#include <limits>
#include <string>

void clearInput()
{
    std::cin.ignore(
        std::numeric_limits<std::streamsize>::max(),
        '\n'
    );
}

Money getAmount()
{
    double rupees;

    std::cout << "Enter amount (Rs.): ";

    if (!(std::cin >> rupees))
    {
        std::cin.clear();
        clearInput();
        throw std::invalid_argument("Invalid amount.");
    }

    clearInput();

    return rupeesToPaise(rupees);
}

void registerCustomer(Bank& bank)
{
    std::string name, email, phone, aadhaar, pan, address;

    std::cout << "\nEnter customer name: ";
    std::getline(std::cin, name);

    std::cout << "Enter email: ";
    std::getline(std::cin, email);

    std::cout << "Enter phone number: ";
    std::getline(std::cin, phone);

    std::cout << "Enter Aadhaar number: ";
    std::getline(std::cin, aadhaar);

    std::cout << "Enter PAN number: ";
    std::getline(std::cin, pan);

    std::cout << "Enter address: ";
    std::getline(std::cin, address);

    unsigned long long id = bank.registerCustomer(
        name, email, phone, aadhaar, pan, address
    );

    std::cout << Colors::GREEN
              << "Customer registered successfully!\n"
              << "Customer ID: " << id
              << Colors::RESET << '\n';
}

void openAccount(Bank& bank)
{
    std::string identifier;
    int choice;

    std::cout << "\nEnter registered phone/Aadhaar/PAN: ";
    std::getline(std::cin, identifier);

    std::cout << "1. Savings Account\n";
    std::cout << "2. Current Account\n";
    std::cout << "Choose account type: ";

    if (!(std::cin >> choice))
    {
        std::cin.clear();
        clearInput();
        throw std::invalid_argument("Invalid account type.");
    }

    clearInput();

    AccountType type;

    if (choice == 1)
        type = AccountType::SAVINGS;
    else if (choice == 2)
        type = AccountType::CURRENT;
    else
        throw std::invalid_argument("Invalid account selection.");

    Money amount = getAmount();

    unsigned long long accountNumber =
        bank.openAccount(identifier, type, amount);

    std::cout << Colors::GREEN
              << "Account opened successfully!\n"
              << "Account Number: " << accountNumber
              << Colors::RESET << '\n';
}

void depositMoney(Bank& bank)
{
    unsigned long long accountNumber;

    std::cout << "Enter account number: ";
    std::cin >> accountNumber;
    clearInput();

    Money amount = getAmount();

    if (bank.deposit(accountNumber, amount))
        std::cout << Colors::GREEN << "Deposit successful.\n" << Colors::RESET;
    else
        std::cout << Colors::RED << "Deposit failed.\n" << Colors::RESET;
}

void withdrawMoney(Bank& bank)
{
    unsigned long long accountNumber;

    std::cout << "Enter account number: ";
    std::cin >> accountNumber;
    clearInput();

    Money amount = getAmount();

    if (bank.withdraw(accountNumber, amount))
        std::cout << Colors::GREEN << "Withdrawal successful.\n" << Colors::RESET;
    else
        std::cout << Colors::RED << "Withdrawal failed.\n" << Colors::RESET;
}

void transferMoney(Bank& bank)
{
    unsigned long long sender, receiver;

    std::cout << "Enter sender account number: ";
    std::cin >> sender;

    std::cout << "Enter receiver account number: ";
    std::cin >> receiver;

    clearInput();

    Money amount = getAmount();

    if (bank.transfer(sender, receiver, amount))
        std::cout << Colors::GREEN << "Transfer successful.\n" << Colors::RESET;
    else
        std::cout << Colors::RED << "Transfer failed.\n" << Colors::RESET;
}

void checkBalance(Bank& bank)
{
    unsigned long long accountNumber;

    std::cout << "Enter account number: ";
    std::cin >> accountNumber;
    clearInput();

    const Account* account = bank.findAccount(accountNumber);

    if (account)
    {
        std::cout << Colors::GREEN
                  << "Available Balance: "
                  << formatMoney(account->getBalance())
                  << Colors::RESET << '\n';
    }
    else
    {
        std::cout << Colors::RED
                  << "Account not found.\n"
                  << Colors::RESET;
    }
}

void viewTransactionHistory(Bank& bank)
{
    unsigned long long accountNumber;

    std::cout << "Enter account number: ";
    std::cin >> accountNumber;
    clearInput();

    if (!bank.findAccount(accountNumber))
    {
        std::cout << Colors::RED << "Account not found.\n" << Colors::RESET;
        return;
    }

    auto history = bank.getTransactionHistory(accountNumber);

    if (history.empty())
    {
        std::cout << "No transactions found.\n";
        return;
    }

    for (const auto& transaction : history)
        transaction.displayTransaction();
}

void searchCustomer(Bank& bank)
{
    std::string identifier;

    std::cout << "Enter phone/Aadhaar/PAN: ";
    std::getline(std::cin, identifier);

    const Customer* customer = bank.findCustomer(identifier);

    if (customer)
        customer->displayCustomerDetails();
    else
        std::cout << Colors::RED << "Customer not found.\n" << Colors::RESET;
}

void viewAccount(Bank& bank)
{
    unsigned long long accountNumber;

    std::cout << "Enter account number: ";
    std::cin >> accountNumber;
    clearInput();

    const Account* account = bank.findAccount(accountNumber);

    if (account)
        account->displayAccountDetails();
    else
        std::cout << Colors::RED << "Account not found.\n" << Colors::RESET;
}

void displayMenu()
{
    std::cout << Colors::CYAN
              << "\nSMART BANKING SYSTEM\n"
              << Colors::RESET;

    std::cout << "1.  Register Customer\n";
    std::cout << "2.  Open Account\n";
    std::cout << "3.  Deposit Money\n";
    std::cout << "4.  Withdraw Money\n";
    std::cout << "5.  Transfer Money\n";
    std::cout << "6.  Check Balance\n";
    std::cout << "7.  View Transaction History\n";
    std::cout << "8.  Search Customer\n";
    std::cout << "9.  View Account Details\n";
    std::cout << "10. Display All Customers\n";
    std::cout << "11. Display All Accounts\n";
    std::cout << "0.  Exit\n";

    std::cout << "Enter choice: ";
}

int main()
{
    Bank bank;
    int choice;

    while (true)
    {
        displayMenu();

        if (!(std::cin >> choice))
        {
            std::cin.clear();
            clearInput();

            std::cout << Colors::RED
                      << "Please enter a valid menu number.\n"
                      << Colors::RESET;

            continue;
        }

        clearInput();

        try
        {
            switch (choice)
            {
                case 1:
                    registerCustomer(bank);
                    break;

                case 2:
                    openAccount(bank);
                    break;

                case 3:
                    depositMoney(bank);
                    break;

                case 4:
                    withdrawMoney(bank);
                    break;

                case 5:
                    transferMoney(bank);
                    break;

                case 6:
                    checkBalance(bank);
                    break;

                case 7:
                    viewTransactionHistory(bank);
                    break;

                case 8:
                    searchCustomer(bank);
                    break;

                case 9:
                    viewAccount(bank);
                    break;

                case 10:
                    bank.displayAllCustomers();
                    break;

                case 11:
                    bank.displayAllAccounts();
                    break;

                case 0:
                    std::cout << Colors::GREEN
                              << "Thank you for using Smart Banking System.\n"
                              << Colors::RESET;
                    return 0;

                default:
                    std::cout << Colors::RED
                              << "Invalid choice.\n"
                              << Colors::RESET;
            }
        }
        catch (const std::exception& error)
        {
            std::cout << Colors::RED
                      << "Error: " << error.what()
                      << Colors::RESET << '\n';
        }
    }
}