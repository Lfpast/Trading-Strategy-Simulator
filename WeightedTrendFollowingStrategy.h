#ifndef WEIGHTED_TREND_FOLLOWING_STRATEGY_H
#define WEIGHTED_TREND_FOLLOWING_STRATEGY_H

#include "TrendFollowingStrategy.h"

/**
 * @brief Weighted version of the Trend Following Strategy.
 * 
 * This strategy applies exponential weights to the moving average calculation,
 * giving more importance to recent prices.
 */
class WeightedTrendFollowingStrategy : public TrendFollowingStrategy
{
    private:
        /**
         * @brief Calculates the exponential weight for a given index.
         * 
         * @param index The index to calculate weight for.
         * @return double The calculated weight.
         */
        double calculateExponentialWeight(int index) const;

    public:
        /**
         * @brief Default constructor.
         */
        WeightedTrendFollowingStrategy();

        /**
         * @brief Constructs a WeightedTrendFollowingStrategy.
         * 
         * @param name The name of the strategy.
         * @param shortWindow Short-term window size.
         * @param longWindow Long-term window size.
         */
        WeightedTrendFollowingStrategy(const string &name, int shortWindow, int longWindow);

        /**
         * @brief Calculates the weighted moving average.
         * 
         * @param market Pointer to the Market object.
         * @param index The current day index.
         * @param window The window size.
         * @return double The weighted moving average.
         */
        virtual double calculateMovingAverage(Market *market, int index, int window) const override;

        /**
         * @brief Generates a set of WeightedTrendFollowingStrategy objects.
         * 
         * @param name Base name for the strategies.
         * @param minShortWindow Minimum short window.
         * @param maxShortWindow Maximum short window.
         * @param stepShortWindow Step size for short window.
         * @param minLongWindow Minimum long window.
         * @param maxLongWindow Maximum long window.
         * @param stepLongWindow Step size for long window.
         * @return WeightedTrendFollowingStrategy** Array of pointers to the generated strategies.
         */
        static WeightedTrendFollowingStrategy **generateStrategySet(const string &name, int minShortWindow, int maxShortWindow, int stepShortWindow, int minLongWindow, int maxLongWindow, int stepLongWindow);
};

#endif // WEIGHTED_TREND_FOLLOWING_STRATEGY_H
