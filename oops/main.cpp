#include<iostream>
#include<string>
#include<cmath>
#include<iomanip>
#include<vector>
#include<algorithm>


class StockTrade{
    private:
        std::string stockName;
        double buyPrice{};
        double sellPrice{};
        int quantity{};
        double transactionCost{};

    public:
        StockTrade() = default;
        StockTrade(const std::string& name, double buy, double sell, int qty, double transcost):
                 stockName(name),buyPrice(buy), sellPrice(sell),quantity(qty), transactionCost(transcost){
                    if(!std::isfinite(buyPrice) || buyPrice <=0 || !std::isfinite(sellPrice) || sellPrice <=0 || !std::isfinite(transactionCost) || transactionCost <0 || quantity <= 0){
                        throw std::invalid_argument("invalid trade data!");
                    }
                 };

        double cal_Investment() const {
            return buyPrice * quantity;
        }

        double cal_Pnl() const {
            return (sellPrice - buyPrice )* quantity;
        }

        double cal_sellingValue() const {
            return (sellPrice * quantity);
        }

        double cal_grossPnl() const {
            double selling = cal_sellingValue();
            double investment = cal_Investment();
            return selling - investment;
        }

        double cal_netPnl() const {
            double pnl = cal_grossPnl();
            return pnl - transactionCost;
        }

        double cal_return() const {
            double invest = cal_Investment();
            if(invest <=0){
                throw std::invalid_argument("zero investment!");
            }
            return (cal_netPnl() / invest)*100.0;
        }

        bool is_profitable() const{
            return cal_netPnl() > 0;
        }

        const std::string& get_stock_name() const{
            return stockName;
        }

        void set_buyPrice(double buyPrice){
            if(!std::isfinite(buyPrice) || buyPrice <=0){
                throw std::invalid_argument("Invalide price!");
            }
            this -> buyPrice = buyPrice;
        }
};


class Portfolio{
    private:
        std::vector<StockTrade> trades;

    public:
        void add_trade(const StockTrade& trade){
            trades.push_back(trade);
        }

        double cal_total_pnl() const{
            double total_pnl{};
            for(const StockTrade& trade: trades){
                total_pnl += trade.cal_netPnl();
            }        
            return total_pnl;
        }

        std::size_t get_trade_count() const{
            return trades.size();
        }

        double cal_total_investment() const{
            double invest{};
            for(const StockTrade& trade: trades){
                invest += trade.cal_Investment();
            }
            return invest;
        }

        double cal_portfolio_return() const{
            double pnl = cal_total_pnl();
            double invest = cal_total_investment();
            if(invest <=0){
                throw std::invalid_argument("Invalid investment!");
            }
            return (pnl / invest)*100.00;
        }

        std::size_t count_proftable_trade() const{
            std::size_t count{};
            for(const StockTrade& trade :trades){
                if(trade.cal_netPnl() > 0){
                    count++;
                }
            }
            return count;
        }

        std::size_t count_loss_trade() const{
            std::size_t count{};
            for(const StockTrade& trade :trades){
                if(trade.cal_netPnl() < 0){
                    count++;
                }
            }
            return count;
        }

        const StockTrade* find_best_trade() const{
            if(trades.empty()){
                return nullptr;
            }
            auto best = std::max_element(trades.begin(), trades.end(), [](const StockTrade& a, const StockTrade& b){return a.cal_return() < b.cal_return();});
            return &(*best);
        }

        const StockTrade* find_worst_trade() const{
            if(trades.empty()){
                return nullptr;
            }
            auto worst = std::min_element(trades.begin(), trades.end(),[](const StockTrade& a, const StockTrade& b){return a.cal_return() < b.cal_return();});
            return &(*worst);
        }

        double cal_avg_trade_return() const{
            if(trades.empty()){
                return 0.0;
            }
            double total_return{};
            for(const StockTrade& trade:trades){
                total_return += trade.cal_return();
            }

            return (total_return / trades.size());
        }

        const StockTrade* find_trade(const std::string& stockname) const {
            auto it= std::find_if(trades.begin(), trades.end(),[&stockname](const StockTrade& trade){return trade.get_stock_name() == stockname;});
            if(it == trades.end()){
                return nullptr;
            }
            return &(*it);
        }

        std::size_t count_high_return_trade(double threshold) const{
            if(!std::isfinite(threshold)){
                throw std::invalid_argument("Invalid threshold!");
            }
            return std::count_if(trades.begin(), trades.end(), [&threshold](const StockTrade& trade){return trade.cal_return() > threshold;});
        }
};

int main(){

    Portfolio portfolio;
    StockTrade t1("Reliance", 100, 120, 10, 20);
    StockTrade t2("TCS", 200, 220, 5, 10);
    StockTrade t3("Infosys", 150, 140, 8, 15);

    portfolio.add_trade(t1);
    portfolio.add_trade(t2);
    portfolio.add_trade(t3);

    const StockTrade* best = portfolio.find_best_trade();
    const StockTrade* worst = portfolio.find_worst_trade();
    const StockTrade* findTrade = portfolio.find_trade("TCS");

    std::cout<<"Total investment: "<<portfolio.cal_total_investment()<<std::endl;
    std::cout<<"Total net pnl: "<<portfolio.cal_total_pnl() <<std::endl;
    std::cout<<"Portfolio return: "<<portfolio.cal_portfolio_return()<<"% " <<std::endl;
    std::cout<<"Number of trades: "<<portfolio.get_trade_count() <<std::endl;
    std::cout<<"Number of profitable trades: "<<portfolio.count_proftable_trade() <<std::endl;
    std::cout<<"Number of loss-making trades: "<<portfolio.count_loss_trade() <<std::endl;
    std::cout<<"Average return of trades: "<<portfolio.cal_avg_trade_return() <<"% "<<std::endl;
    std::cout<<"High return trade: "<<portfolio.count_high_return_trade(10)<<std::endl;

    if(best != nullptr){
        std::cout<<"Best trade: "<<best -> get_stock_name()<<std::endl;
    }

    if(worst != nullptr){
        std::cout<<"Worst trade: "<<worst -> get_stock_name() <<std::endl;
    }

    if(findTrade != nullptr){
        std::cout<<"Stock available: "<<findTrade -> get_stock_name() <<std::endl;
    }else{
        std::cout<<"Stock not found!"<<std::endl;
    }
    return 0;
}