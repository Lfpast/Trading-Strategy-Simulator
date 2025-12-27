#include "TradingBot.h"
#include <limits>

TradingBot::TradingBot(Market *market, int initialCapacity) : market(market), strategyCount(0), strategyCapacity(initialCapacity)
{
    availableStrategies = new Strategy *[strategyCapacity];
    for (int i = 0; i < strategyCapacity; ++i)
        availableStrategies[i] = nullptr;
}

TradingBot::~TradingBot()
{
    for (int i = 0; i < strategyCapacity; ++i)
        delete availableStrategies[i];

    delete[] availableStrategies;
}

void TradingBot::addStrategy(Strategy *strategy)
{
    if (strategyCount == strategyCapacity)
    {
        Strategy **temp{availableStrategies};
        availableStrategies = new Strategy *[strategyCapacity * 2];
        for (int i = 0; i < strategyCount; ++i)
            availableStrategies[i] = temp[i];
        
        // Initialize the rest to nullptr
        for (int i = strategyCount; i < strategyCapacity * 2; ++i)
            availableStrategies[i] = nullptr;

        strategyCapacity *= 2;

        availableStrategies[strategyCount++] = strategy;
        delete[] temp;
    }
    else
        availableStrategies[strategyCount++] = strategy;
}

SimulationResult TradingBot::runSimulation()
{
    SimulationResult bestResult;
    if ((not market) or (not market->getPrices()))
        return bestResult;

    int numPrices{market->getNumTradingDays()};
    for (int i = 0; i < strategyCount; i++)
    {
        Strategy *strategy = availableStrategies[i];
        if (!strategy)
            continue;

        bool holding = false;
        double purchasePrice = 0.0;
        double cumulativeProfit = 0.0;
        int startIndex = (numPrices > 100) ? numPrices - 101 : 0;
        for (int j = startIndex; j < numPrices - 1; j++)
        {
            double currentPrice = market->getPrice(j);
            double currentHolding = holding ? 1.0 : 0.0;
            Action action = strategy->decideAction(market, j, currentHolding);
            switch (action)
            {
            case Action::BUY:
                if (not holding)
                {
                    holding = true;
                    purchasePrice = currentPrice;
                }
                break;

            case Action::SELL:
                if (holding)
                {
                    holding = false;
                    cumulativeProfit += currentPrice - purchasePrice;
                }
                break;

            case Action::HOLD:
                break;
            }
        }

        if (holding)
            cumulativeProfit += market->getLastPrice() - purchasePrice;

        if (cumulativeProfit > bestResult.totalReturn)
        {
            bestResult.bestStrategy = strategy;
            bestResult.totalReturn = cumulativeProfit;
        }
    }

    return bestResult;
}
