# Trading Strategy Simulator

This project is a C++ based simulation tool for testing various algorithmic trading strategies on simulated market data. It allows users to generate market scenarios and evaluate the performance of different strategies such as Mean Reversion and Trend Following.

## Features

*   **Market Simulation**: Simulates stock prices using Geometric Brownian Motion.
*   **Strategy Implementation**:
    *   **Mean Reversion**: Buys when price is below a moving average threshold, sells when above.
    *   **Trend Following**: Uses short-term and long-term moving averages (Golden Cross/Death Cross).
    *   **Weighted Trend Following**: A variation of trend following with exponential weighting.
*   **Backtesting Engine**: Runs simulations over historical (simulated) data to find the best performing strategy parameters.

## Project Structure

*   `Market.h/cpp`: Handles market data generation and storage.
*   `Strategy.h/cpp`: Base class for all trading strategies.
*   `TradingBot.h/cpp`: Manages the simulation and strategy evaluation.
*   `MeanReversionStrategy.h/cpp`: Implementation of the mean reversion strategy.
*   `TrendFollowingStrategy.h/cpp`: Implementation of the trend following strategy.
*   `WeightedTrendFollowingStrategy.h/cpp`: Implementation of the weighted trend following strategy.
*   `main.cpp`: Entry point for the application.

## Building the Project

This project uses a `Makefile` for compilation.

### Prerequisites
*   G++ compiler (supporting C++11 or later)
*   Make

### Compilation
To build the project, run the following command in the terminal:

```bash
make
```

This will generate an executable named `system` (or `system.exe` on Windows).

To clean up build files:

```bash
make clean
```

## Running the Simulation

Run the executable:

```bash
./system
```

Follow the on-screen prompts to select a test case.

## Strategies Explained

### Mean Reversion
Assumes that prices will revert to their mean.
*   **Buy Signal**: Price < Moving Average * (1 - Threshold%)
*   **Sell Signal**: Price > Moving Average * (1 + Threshold%)

### Trend Following
Follows the trend by comparing a short-term moving average (SMA) with a long-term moving average (LMA).
*   **Buy Signal**: SMA > LMA (Golden Cross)
*   **Sell Signal**: SMA < LMA (Death Cross)

### Weighted Trend Following
Similar to Trend Following but assigns exponential weights to the moving average calculation, making it more sensitive to recent price changes.

## ©License
This project is for academic purposes.
