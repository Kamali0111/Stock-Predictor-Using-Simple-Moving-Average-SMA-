#include <iostream>
#include <vector>
#include "json.hpp"
using json = nlohmann::json;

double calculateSMA(const std::vector<double>& prices, int period) {
    double sum = 0;
    for(int i = prices.size() - period; i < prices.size(); i++)
        sum += prices[i];
    return sum / period;
}

int main() {
    json input;
    std::cin >> input;

    auto prices = input["prices"].get<std::vector<double>>();
    int period = input["period"];

    double sma = calculateSMA(prices, period);
    double price = prices.back();

    std::string trend =
        price > sma ? "Bullish" :
        price < sma ? "Bearish" : "Neutral";

    double confidence = abs(price - sma) / sma * 100;

    json output = {
        {"price", price},
        {"sma", sma},
        {"trend", trend},
        {"confidence", confidence}
    };

    std::cout << output.dump();
}