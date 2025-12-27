#include "TrendFollowingStrategy.h"
#include "Utils.h"
#include <iostream>

TrendFollowingStrategy::TrendFollowingStrategy(): Strategy(), shortMovingAverageWindow(0), longMovingAverageWindow(0) {}

TrendFollowingStrategy::TrendFollowingStrategy(const std::string &name, int shortWindow, int longWindow):
Strategy(name), shortMovingAverageWindow(shortWindow), longMovingAverageWindow(longWindow) {}

Action TrendFollowingStrategy::decideAction(Market *market, int index, double currentHolding) const
{
    double MAS {calculateMovingAverage(market, index, shortMovingAverageWindow)}, MAL {calculateMovingAverage(market, index, longMovingAverageWindow)};
    if (MAS > MAL)
    {
        if (currentHolding == 0)
            return BUY;
    }
    else if (MAS < MAL)
    {
        if (currentHolding == 1)
            return SELL;
    }
    
    return HOLD;
}

TrendFollowingStrategy** TrendFollowingStrategy::generateStrategySet(const string &baseName, int minShortWindow, int maxShortWindow, int stepShortWindow, int minLongWindow, int maxLongWindow, int stepLongWindow)
{
    int shortNum {(maxShortWindow - minShortWindow) / stepShortWindow + 1}, longNum {(maxLongWindow - minLongWindow) / stepLongWindow + 1}, index {0};
    TrendFollowingStrategy** strategySet {new TrendFollowingStrategy* [shortNum * longNum]};
    for (int shortWindow = minShortWindow; shortWindow <= maxShortWindow; shortWindow += stepShortWindow)
    {
        for (int longWindow = minLongWindow; longWindow <= maxLongWindow; longWindow += stepLongWindow)
        {
            string name {baseName + "_" + to_string(shortWindow) + "_" + to_string(longWindow)};
            strategySet[index++] = new TrendFollowingStrategy(name, shortWindow, longWindow);
        }
    }

    return strategySet;
}
