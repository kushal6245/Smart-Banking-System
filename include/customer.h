#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <string>

class Customer
{
private:
    unsigned long long customerID;

    std::string name;
    std::string email;
    std::string phoneNumber;
    std::string aadhaar;
    std::string pan;
    std::string address;

public:
    Customer(
        unsigned long long customerID,
        const std::string& name,
        const std::string& email,
        const std::string& phoneNumber,
        const std::string& aadhaar,
        const std::string& pan,
        const std::string& address
    );

    unsigned long long getCustomerID() const;

    std::string getName() const;
    std::string getEmail() const;
    std::string getPhoneNumber() const;
    std::string getAadhaar() const;
    std::string getPAN() const;
    std::string getAddress() const;

    void updateEmail(const std::string& email);
    void updatePhoneNumber(const std::string& phoneNumber);
    void updateAddress(const std::string& address);

    void displayCustomerDetails() const;
};

#endif