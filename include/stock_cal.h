#ifndef STOCK_CALCULATOR
#define STOCK_CALCULATOR
#include<string>
#include<vector>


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
double calculate_investment(const StockTrade& trade);
double calculate_sellingValue(const StockTrade& trade);
double calculate_grossPnl(const StockTrade& trade);
double calculate_net_pnl(const StockTrade& trade);
double calculate_return(const StockTrade& trade);
double calculate_grossReturn(const StockTrade& trade);
bool is_profitable(double netPnl);
double calculate_transactioncost_per(const StockTrade& trade);
double calculate_total_investment(const std::vector<StockTrade>& trades);
double calculate_total_pnl(const std::vector<StockTrade>& trades);
double calculate_porfolio_return(const std::vector<StockTrade>& trades);
int best_index(const std::vector<StockTrade>& trades);
int worst_index(const std::vector<StockTrade>& trades);
bool find_stock(std::vector<StockTrade>& trades, std::string stockName);
double bestByPer(const std::vector<StockTrade>& trades);
double worstByPer(const std::vector<StockTrade>& trades);

#endif