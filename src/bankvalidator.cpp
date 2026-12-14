#include "bankvalidator.h"

#include <regex>

namespace BankValidator
{
    bool isValidName(const std::string& name)
    {
        if (name.empty())
            return false;

        return std::regex_match(
            name,
            std::regex(R"([A-Za-z ]+)")
        );
    }

    bool isValidEmail(const std::string& email)
    {
        return std::regex_match(
            email,
            std::regex(
                R"([A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,})"
            )
        );
    }

    bool isValidPhone(const std::string& phone)
    {
        return std::regex_match(
            phone,
            std::regex(R"([6-9][0-9]{9})")
        );
    }

    bool isValidAadhaar(const std::string& aadhaar)
    {
        return std::regex_match(
            aadhaar,
            std::regex(R"([0-9]{12})")
        );
    }

    bool isValidPAN(const std::string& pan)
    {
        return std::regex_match(
            pan,
            std::regex(R"([A-Z]{5}[0-9]{4}[A-Z])")
        );
    }

    bool isValidAmount(Money amount)
    {
        return amount > 0;
    }
}