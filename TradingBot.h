#ifndef TRADING_BOT_H
#define TRADING_BOT_H

#include <vector>
#include "Strategy.h"
#include "Market.h"
#include "TrendFollowingStrategy.h"
#include "WeightedTrendFollowingStrategy.h"
#include "MeanReversionStrategy.h"

/**
 * @brief Struct to hold the result of a simulation.
 */
struct SimulationResult
{
    Strategy *bestStrategy; ///< Pointer to the strategy that performed best.
    double totalReturn;     ///< The total return achieved by the best strategy.

    SimulationResult(): bestStrategy(nullptr),
                        totalReturn(-std::numeric_limits<double>::max()) {}
};

/**
 * @brief Manages and runs simulations for multiple trading strategies.
 */
class TradingBot
{
    private:
        Market *market;                 ///< Pointer to the market environment.
        Strategy **availableStrategies; ///< Array of pointers to available strategies.
        int strategyCount;              ///< Current number of strategies.
        int strategyCapacity;           ///< Maximum capacity of strategies.

    public:
        /**
         * @brief Constructs a TradingBot.
         * 
         * @param market Pointer to the Market object.
         * @param initialCapacity Initial capacity for strategies (default 10).
         */
        TradingBot(Market *market, int initialCapacity = 10);

        /**
         * @brief Destructor.
         * 
         * Frees memory allocated for strategies.
         */
        ~TradingBot();

        /**
         * @brief Adds a strategy to the bot.
         * 
         * @param strategy Pointer to the strategy to add.
         */
        void addStrategy(Strategy *strategy);

        /**
         * @brief Runs the simulation for all added strategies.
         * 
         * @return SimulationResult The result containing the best strategy and its return.
         */
        SimulationResult runSimulation();

        // Prevent copying
        TradingBot(const TradingBot &) = delete;
        TradingBot &operator=(const TradingBot &) = delete;
};

#endif