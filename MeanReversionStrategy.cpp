#include "MeanReversionStrategy.h"
#include "Utils.h"
#include <cmath>
#include <iostream>

MeanReversionStrategy::MeanReversionStrategy(): Strategy(), window(0), threshold(0) {}

MeanReversionStrategy::MeanReversionStrategy(const string &name, int window, int threshold):
Strategy(name), window(window), threshold(threshold) {}

Action MeanReversionStrategy::decideAction(Market *market, int index, double currentHolding) const
{
    double MA {calculateMovingAverage(market, index, window)};
    if (market->getPrice(index) > (MA * (1 + (threshold / 100.0))))
    {
        if (currentHolding == 1)
            return SELL;
    }
    else if (market->getPrice(index) < (MA * (1 - (threshold / 100.0))))
    {   
        if (currentHolding == 0)
            return BUY;
    }

    return HOLD;
}

MeanReversionStrategy** MeanReversionStrategy::generateStrategySet(const string &baseName, int minWindow, int maxWindow, int windowStep, int minThreshold, int maxThreshold, int thresholdStep)
{
    int windowNum {(maxWindow - minWindow) / windowStep + 1}, thresholdNum {(maxThreshold - minThreshold) / thresholdStep + 1}, index {0};
    MeanReversionStrategy** strategySet {new MeanReversionStrategy* [windowNum * thresholdNum]};
    for (int window = minWindow; window <= maxWindow; window += windowStep)
    {
        for (int threshold = minThreshold; threshold <= maxThreshold; threshold += thresholdStep)
        {
            string name {baseName + "_" + to_string(window) + "_" + to_string(threshold)};
            strategySet[index++] = new MeanReversionStrategy(name, window, threshold);     
        }
    }
    
    return strategySet;
}