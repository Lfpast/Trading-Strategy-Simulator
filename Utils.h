#ifndef UTILS_H
#define UTILS_H

#include <cmath>

const int TRADING_DAYS_PER_YEAR = 252;

/**
 * @brief Rounds a double value to a specified number of decimal places.
 * 
 * @param value The value to round.
 * @param decimals The number of decimal places.
 * @return double The rounded value.
 */
double roundToDecimals(double value, int decimals);

#endif // UTILS_H