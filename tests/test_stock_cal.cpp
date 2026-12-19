#include "stock_cal.h"
#include <cassert>
#include <stdexcept>
#include <limits>
#include<iostream>

void test_stock_trade_constructor() {

    // Test 1: Valid trade
    StockTrade valid{"TCS", 100.0, 120.0, 10, 5.0};

    assert(valid.get_stock_name() == "TCS");
    assert(valid.get_buy_price() == 100.0);
    assert(valid.get_quantity() == 10);

    // Test 2: Zero transaction cost is valid
    StockTrade zeroCost{"INFY", 100.0, 110.0, 5, 0.0};

    assert(zeroCost.get_transaction_cost() == 0.0);

    // Test 3: Empty stock name
    bool exceptionCaught = false;

    try {
        StockTrade trade{"", 100.0, 120.0, 10, 5.0};
    }
    catch (const std::invalid_argument&) {
        exceptionCaught = true;
    }

    assert(exceptionCaught);

    // Test 4: Invalid buy price
    exceptionCaught = false;

    try {
        StockTrade trade{"TCS", -100.0, 120.0, 10, 5.0};
    }
    catch (const std::invalid_argument&) {
        exceptionCaught = true;
    }

    assert(exceptionCaught);

    // Test 5: Invalid quantity
    exceptionCaught = false;

    try {
        StockTrade trade{"TCS", 100.0, 120.0, 0, 5.0};
    }
    catch (const std::invalid_argument&) {
        exceptionCaught = true;
    }

    assert(exceptionCaught);

    // Test 6: Negative transaction cost
    exceptionCaught = false;

    try {
        StockTrade trade{"TCS", 100.0, 120.0, 10, -5.0};
    }
    catch (const std::invalid_argument&) {
        exceptionCaught = true;
    }

    assert(exceptionCaught);

    // Test 7: Infinite sell price
    exceptionCaught = false;

    try {
        StockTrade trade{
            "TCS", 100.0,
            std::numeric_limits<double>::infinity(),
            10, 5.0
        };
    }
    catch (const std::invalid_argument&) {
        exceptionCaught = true;
    }

    assert(exceptionCaught);

    std::cout << "StockTrade constructor tests passed!\n";
}

void test_empty_portfolio_analytics() {

    Portfolio portfolio;

    bool best_exception = false;
    bool worst_exception = false;

    try {
        portfolio.best_return_index();
    }
    catch (const std::runtime_error&) {
        best_exception = true;
    }

    try {
        portfolio.worst_return_index();
    }
    catch (const std::runtime_error&) {
        worst_exception = true;
    }

    assert(best_exception);
    assert(worst_exception);
}

int main() {

    test_stock_trade_constructor();
    test_empty_portfolio_analytics();

    // Keep your existing financial tests here.

    std::cout << "All financial tests passed!\n";

    return 0;
}