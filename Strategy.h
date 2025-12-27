#ifndef STRATEGY_H
#define STRATEGY_H

#include <string>
#include "Market.h"

using namespace std;

const int EVALUATION_WINDOW = 100;

/**
 * @brief Enum representing the possible actions a strategy can take.
 */
enum Action { BUY, SELL, HOLD };

/**
 * @brief Abstract base class for trading strategies.
 * 
 * Defines the interface that all trading strategies must implement.
 */
class Strategy
{
    private:
        string name; ///< The name of the strategy.

    public:
        /**
         * @brief Default constructor.
         */
        Strategy();

        /**
         * @brief Constructs a Strategy with a given name.
         * 
         * @param name The name of the strategy.
         */
        Strategy(const string& name);

        /**
         * @brief Virtual destructor.
         */
        virtual ~Strategy() = default;

        /**
         * @brief Gets the name of the strategy.
         * 
         * @return string The name of the strategy.
         */
        string getName() const;

        /**
         * @brief Decides the action to take based on the market state.
         * 
         * Pure virtual function that must be implemented by derived classes.
         * 
         * @param market Pointer to the Market object.
         * @param index The current day index.
         * @param currentHolding The current amount of asset held (0 or 1 in this simplified model).
         * @return Action The action to take (BUY, SELL, or HOLD).
         */
        virtual Action decideAction(Market* market, int index, double currentHolding) const = 0;

        /**
         * @brief Calculates the moving average of prices.
         * 
         * @param market Pointer to the Market object.
         * @param index The current day index.
         * @param window The window size for the moving average.
         * @return double The calculated moving average.
         */
        virtual double calculateMovingAverage(Market* market, int index, int window) const;

};

#endif