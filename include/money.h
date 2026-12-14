#ifndef MONEY_H
#define MONEY_H

#include <cstdint>
#include <string>

using Money = std::int64_t;

constexpr Money PAISE_PER_RUPEE = 100;

Money rupeesToPaise(double rupees);

std::string formatMoney(Money amount);

#endif