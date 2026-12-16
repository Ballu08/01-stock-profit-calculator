#ifndef STOCK_CALCULATOR
#define STOCK_CALCULATOR
#include<string>


//financial data model
struct StockTrade {
    std::string stockName;
    double buyPrice{};
    double sellPrice{};
    int quantity{};
    double transactionCost{};

};


//input validation
bool is_valid_price(double price);
double read_pos_price(const std::string& message);
double read_nneg_cost(const std::string& message);
int read_pos_share(const std::string& message);

//financial calculation
double calculate_investment(StockTrade& trade);
double calculate_sellingValue(StockTrade& trade);
double calculate_grossPnl(StockTrade& trade);
double calculate_net_pnl(StockTrade& trade);
double calculate_return(StockTrade& trade);
double calculate_grossReturn(StockTrade& trade);
bool is_profitable(double netPnl);
double calculate_transactioncost_per(StockTrade& trade);

#endif