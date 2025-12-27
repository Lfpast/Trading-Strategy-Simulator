#ifndef MARKET_H
#define MARKET_H

#include <iostream>
#include <cmath>
#include <random>
#include <fstream>
#include <filesystem>

#ifdef _WIN32
#include <direct.h> // For mkdir on Windows
#else
#include <sys/stat.h> // For mkdir on Unix/Linux/Mac
#endif

using namespace std;

/**
 * @brief Represents the financial market environment.
 * 
 * This class handles the simulation of stock prices using a geometric Brownian motion model,
 * as well as loading/saving market data from/to files.
 */
class Market
{
    private:
        double initialPrice;            ///< The starting price of the asset.
        double volatility;              ///< The volatility of the asset (sigma).
        double expectedYearlyReturn;    ///< The expected yearly return (mu).
        int numTradingDays;             ///< The total number of trading days to simulate.
        double **prices = nullptr;      ///< Array of pointers to daily prices.
        int seed = -1;                  ///< Random seed for simulation reproducibility.

        /**
         * @brief Generates a standard normal random variable (Z score).
         * 
         * @param seed The seed for the random number generator.
         * @return double A random value from a standard normal distribution.
         */
        double generateZ(int seed);

        /**
         * @brief Creates a directory if it does not exist.
         * 
         * @param folder The path of the folder to create.
         */
        void createDirectory(const string &folder);

    public:
        /**
         * @brief Constructs a Market object with simulation parameters.
         * 
         * @param initialPrice The starting price of the asset.
         * @param volatility The volatility of the asset.
         * @param expectedYearlyReturn The expected yearly return.
         * @param numTradingDays The number of days to simulate.
         * @param seed Random seed (default -1 for random).
         */
        Market(double initialPrice, double volatility, double expectedYearlyReturn, int numTradingDays, int seed = -1);

        /**
         * @brief Constructs a Market object by loading data from a file.
         * 
         * @param filename The name of the file to load market data from.
         */
        Market(const string &filename);

        /**
         * @brief Destructor for the Market object.
         * 
         * Frees the allocated memory for prices.
         */
        ~Market();

        /**
         * @brief Simulates the market prices based on the geometric Brownian motion model.
         */
        void simulate();

        /**
         * @brief Writes the market parameters and simulated prices to a file.
         * 
         * @param filename The name of the file to write to.
         */
        void writeToFile(const string &filename);

        /**
         * @brief Loads market parameters and prices from a file.
         * 
         * @param filename The name of the file to load from.
         */
        void loadFromFile(const string &filename);

        /**
         * @brief Gets the volatility of the market.
         * 
         * @return double The volatility.
         */
        double getVolatility() const;

        /**
         * @brief Gets the expected yearly return of the market.
         * 
         * @return double The expected yearly return.
         */
        double getExpectedYearlyReturn() const;

        /**
         * @brief Gets the array of price pointers.
         * 
         * @return double** Pointer to the array of price pointers.
         */
        double **getPrices() const;

        /**
         * @brief Gets the price at a specific day index.
         * 
         * @param index The day index (0 to numTradingDays-1).
         * @return double The price at the given index.
         */
        double getPrice(int index) const;

        /**
         * @brief Gets the price on the last trading day.
         * 
         * @return double The last recorded price.
         */
        double getLastPrice() const;

        /**
         * @brief Gets the total number of trading days.
         * 
         * @return int The number of trading days.
         */
        int getNumTradingDays() const;
};

#endif