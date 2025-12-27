#include "WeightedTrendFollowingStrategy.h"
#include "Utils.h"
#include <cmath>

WeightedTrendFollowingStrategy::WeightedTrendFollowingStrategy() : TrendFollowingStrategy() {}

WeightedTrendFollowingStrategy::WeightedTrendFollowingStrategy(const string &name, int shortWindow, int longWindow) : TrendFollowingStrategy(name, shortWindow, longWindow) {}

double WeightedTrendFollowingStrategy::calculateExponentialWeight(int index) const { return 1.0 * pow(1.1, index); }

double WeightedTrendFollowingStrategy::calculateMovingAverage(Market *market, int index, int window) const
{
    int beginningIndex{index - window + 1 < 0 ? 0 : index - window + 1};
    double result{0}, weights{0};
    for (int i = beginningIndex, j = 0; i <= index; ++i, ++j)
    {
        result += market->getPrice(i) * calculateExponentialWeight(j);
        weights += calculateExponentialWeight(j);
    }

    return result / weights;
}

WeightedTrendFollowingStrategy **WeightedTrendFollowingStrategy::generateStrategySet(const string &baseName, int minShortWindow, int maxShortWindow, int stepShortWindow, int minLongWindow, int maxLongWindow, int stepLongWindow)
{
    int shortNum{(maxShortWindow - minShortWindow) / stepShortWindow + 1}, longNum{(maxLongWindow - minLongWindow) / stepLongWindow + 1}, index{0};
    WeightedTrendFollowingStrategy **strategySet{new WeightedTrendFollowingStrategy *[shortNum * longNum]};
    for (int shortWindow = minShortWindow; shortWindow <= maxShortWindow; shortWindow += stepShortWindow)
    {
        for (int longWindow = minLongWindow; longWindow <= maxLongWindow; longWindow += stepLongWindow)
        {
            string name {baseName + "_" + to_string(shortWindow) + "_" + to_string(longWindow)};
            strategySet[index++] = new WeightedTrendFollowingStrategy(name, shortWindow, longWindow);
        }
    }

    return strategySet;
}
