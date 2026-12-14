#include "customer.h"
#include "colors.h"

#include <iostream>

Customer::Customer(
    unsigned long long customerID,
    const std::string& name,
    const std::string& email,
    const std::string& phoneNumber,
    const std::string& aadhaar,
    const std::string& pan,
    const std::string& address
)
    : customerID(customerID),
      name(name),
      email(email),
      phoneNumber(phoneNumber),
      aadhaar(aadhaar),
      pan(pan),
      address(address)
{
}

unsigned long long Customer::getCustomerID() const
{
    return customerID;
}

std::string Customer::getName() const
{
    return name;
}

std::string Customer::getEmail() const
{
    return email;
}

std::string Customer::getPhoneNumber() const
{
    return phoneNumber;
}

std::string Customer::getAadhaar() const
{
    return aadhaar;
}

std::string Customer::getPAN() const
{
    return pan;
}

std::string Customer::getAddress() const
{
    return address;
}

void Customer::updateEmail(const std::string& email)
{
    this->email = email;
}

void Customer::updatePhoneNumber(const std::string& phoneNumber)
{
    this->phoneNumber = phoneNumber;
}

void Customer::updateAddress(const std::string& address)
{
    this->address = address;
}

void Customer::displayCustomerDetails() const
{
    std::cout << Colors::CYAN << "\nCustomer Details\n"
              << Colors::RESET;

    std::cout << "Customer ID : " << customerID << '\n';
    std::cout << "Name        : " << name << '\n';
    std::cout << "Email       : " << email << '\n';
    std::cout << "Phone       : " << phoneNumber << '\n';
    std::cout << "Aadhaar     : " << aadhaar << '\n';
    std::cout << "PAN         : " << pan << '\n';
    std::cout << "Address     : " << address << '\n';
}