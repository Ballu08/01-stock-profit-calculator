#ifndef STOCK_CALCULATOR
#define STOCK_CALCULATOR
#include<string>

//input validation
bool is_valid_price(double price);
double read_pos_price(const std::string& message);
double read_nneg_cost(const std::string& message);
int read_pos_share(const std::string& message);

//financial calculation
double calculate_investment(double buyPrice, int quantity);
double calculate_sellingValue(double sellPrice, int quantity);
double calculate_grossPnl(double sellingValue, double investment);
double calculate_net_pnl(double grossPnl, double transactionCost);
double calculate_return(double net_pnl, double investment);
double calculate_grossReturn(double grossPnl, double investment);
bool is_profitable(double netPnl);

#endif