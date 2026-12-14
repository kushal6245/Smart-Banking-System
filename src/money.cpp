#include "money.h"

#include <cmath>
#include <stdexcept>
#include <limits>
#include <iomanip>
#include <sstream>

Money rupeesToPaise(double rupees)
{
    if (!std::isfinite(rupees) || rupees < 0)
    {
        throw std::invalid_argument("Invalid monetary amount.");
    }

    long double paise =
        static_cast<long double>(rupees) * PAISE_PER_RUPEE;

    if (paise > std::numeric_limits<Money>::max())
    {
        throw std::overflow_error("Monetary amount is too large.");
    }

    return static_cast<Money>(std::round(paise));
}

std::string formatMoney(Money amount)
{
    std::ostringstream output;

    output << "Rs. "
           << amount / PAISE_PER_RUPEE
           << '.'
           << std::setw(2)
           << std::setfill('0')
           << std::abs(amount % PAISE_PER_RUPEE);

    return output.str();
}