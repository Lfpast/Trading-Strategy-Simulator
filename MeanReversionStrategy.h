#ifndef MEAN_REVERSION_STRATEGY_H
#define MEAN_REVERSION_STRATEGY_H

#include "Strategy.h"
#include "Market.h"

/**
 * @brief Strategy based on the Mean Reversion principle.
 * 
 * This strategy assumes that asset prices tend to revert to their historical mean.
 * It buys when the price is significantly below the moving average and sells when it is above.
 */
class MeanReversionStrategy : public Strategy
{
    private:
        int window;     ///< The window size for the moving average.
        int threshold;  ///< The percentage threshold for buy/sell signals.

    public:
        /**
         * @brief Default constructor.
         */
        MeanReversionStrategy();

        /**
         * @brief Constructs a MeanReversionStrategy.
         * 
         * @param name The name of the strategy.
         * @param window The moving average window size.
         * @param threshold The threshold percentage (e.g., 5 for 5%).
         */
        MeanReversionStrategy(const string &name, int window, int threshold);

        /**
         * @brief Decides the action to take.
         * 
         * @param market Pointer to the Market object.
         * @param index The current day index.
         * @param currentHolding The current holding status.
         * @return Action The decided action.
         */
        virtual Action decideAction(Market *market, int index, double currentHolding) const override;

        /**
         * @brief Generates a set of MeanReversionStrategy objects with varying parameters.
         * 
         * @param baseName The base name for the strategies.
         * @param minWindow Minimum window size.
         * @param maxWindow Maximum window size.
         * @param windowStep Step size for window iteration.
         * @param minThreshold Minimum threshold.
         * @param maxThreshold Maximum threshold.
         * @param thresholdStep Step size for threshold iteration.
         * @return MeanReversionStrategy** Array of pointers to the generated strategies.
         */
        static MeanReversionStrategy **generateStrategySet(const string &baseName, int minWindow, int maxWindow, int windowStep, int minThreshold, int maxThreshold, int thresholdStep);
};

#endif