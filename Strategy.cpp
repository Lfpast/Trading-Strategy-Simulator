#include "Strategy.h"
#include <iostream>

Strategy::Strategy() : name("") {}

Strategy::Strategy(const string &name) : name(name) {}

double Strategy::calculateMovingAverage(Market *market, int index, int window) const
{
    int beginningIndex{index - window + 1 < 0 ? 0 : index - window + 1};
    double result{0};
    for (int i = beginningIndex; i <= index; ++i)
        result += market->getPrice(i);

    return result / (index - beginningIndex + 1);
}

string Strategy::getName() const { return name; }
