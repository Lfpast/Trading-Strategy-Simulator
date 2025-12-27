#ifndef TREND_FOLLOWING_STRATEGY_H
#define TREND_FOLLOWING_STRATEGY_H

#include "Strategy.h"
#include "Market.h"

/**
 * @brief Strategy based on Trend Following.
 * 
 * This strategy uses two moving averages (short-term and long-term).
 * It buys when the short-term MA crosses above the long-term MA (Golden Cross)
 * and sells when the short-term MA crosses below the long-term MA (Death Cross).
 */
class TrendFollowingStrategy : public Strategy
{
    private:
        int shortMovingAverageWindow; ///< Window size for the short-term moving average.
        int longMovingAverageWindow;  ///< Window size for the long-term moving average.

    public:
        /**
         * @brief Default constructor.
         */
        TrendFollowingStrategy();

        /**
         * @brief Constructs a TrendFollowingStrategy.
         * 
         * @param name The name of the strategy.
         * @param shortWindow Short-term window size.
         * @param longWindow Long-term window size.
         */
        TrendFollowingStrategy(const string &name, int shortWindow, int longWindow);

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
         * @brief Generates a set of TrendFollowingStrategy objects.
         * 
         * @param name Base name for the strategies.
         * @param minShortWindow Minimum short window.
         * @param maxShortWindow Maximum short window.
         * @param stepShortWindow Step size for short window.
         * @param minLongWindow Minimum long window.
         * @param maxLongWindow Maximum long window.
         * @param stepLongWindow Step size for long window.
         * @return TrendFollowingStrategy** Array of pointers to the generated strategies.
         */
        static TrendFollowingStrategy **generateStrategySet(const string &name, int minShortWindow, int maxShortWindow, int stepShortWindow, int minLongWindow, int maxLongWindow, int stepLongWindow);
};

#endif // TREND_FOLLOWING_STRATEGY_H