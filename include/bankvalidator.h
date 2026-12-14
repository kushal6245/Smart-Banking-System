#ifndef BANKVALIDATOR_H
#define BANKVALIDATOR_H

#include <string>
#include "money.h"

namespace BankValidator
{
    bool isValidName(const std::string& name);

    bool isValidEmail(const std::string& email);

    bool isValidPhone(const std::string& phone);

    bool isValidAadhaar(const std::string& aadhaar);

    bool isValidPAN(const std::string& pan);

    bool isValidAmount(Money amount);
}

#endif