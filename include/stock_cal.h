#ifndef STOCK_CALCULATOR
#define STOCK_CALCULATOR

#include <string>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <cmath>
#include <cstddef>


class StockTrade{ // Financial Data Model
    private:
        std::string stockName;
        double buyPrice{};
        double sellPrice{};
        int quantity{};
        double transactionCost{};

    public:
        //parametrized ctor
        StockTrade(const std::string& name, double buy, double sell, int qty, double trscst)
                    :stockName(name), buyPrice(buy), sellPrice(sell), quantity(qty), transactionCost(trscst){
                        if(stockName.empty()){
                            throw std::invalid_argument("Stock name cannot be empty!");
                        }

                        if(!std::isfinite(buyPrice) || buyPrice <= 0){
                            throw std::invalid_argument("Invalid buy price!");
                        }

                        if(!std::isfinite(sellPrice) || sellPrice <=0){
                            throw std::invalid_argument("Invalid sell price!");
                        }

                        if(quantity <= 0){
                            throw std::invalid_argument("Invalid quantity!");
                        }

                        if(!std::isfinite(transactionCost) || transactionCost<0){
                            throw std::invalid_argument("Invalid transaction cost!");
                        }

        }

        //getter

        const std::string& get_stock_name() const{
            return stockName;
        }

        double get_buy_price() const{
            return buyPrice;
        }

        double get_sell_price() const{
            return sellPrice;
        }

        int get_quantity() const{
            return quantity;
        }

        double get_transaction_cost() const{
            return transactionCost;
        }
};

class Portfolio{
    private:
        std::vector<StockTrade> trades;

    public:
        //add trade
        void add_trade(const StockTrade& trade);

        //number of trade
        std::size_t size() const;

        //Portfolio calculation
        double total_investment() const;
        double total_pnl() const;
        double portfolio_return() const;

        //search trade
        bool contain_stock(const std::string& stockName) const;
        
        //get trade
        const std::vector<StockTrade>& get_trade() const;
        const StockTrade& get_trade(std::size_t index) const;
        void display_portfolio() const;

        //Portfolio analytics
        std::size_t best_return_index() const;
        std::size_t worst_return_index() const;

        //sorting by return
        void sort_by_return();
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
double calculate_portfolio_return(const std::vector<StockTrade>& trades);

//stl 
void sort_by_return(std::vector<StockTrade>& trades);
std::size_t count_profitable_trades(const std::vector<StockTrade>& trades);
std::size_t count_loss_trades(const std::vector<StockTrade>& trades);
std::size_t count_high_return_trades(const std::vector<StockTrade>& trades, double threshold);

#endif