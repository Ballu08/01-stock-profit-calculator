#include "stock_cal.h"
#include<iostream>
#include<iomanip>
#include<string>
#include<limits>
#include<cmath>
#include<vector>
#include<algorithm>


//valid price check
bool is_valid_price(double price){
    return std::isfinite(price) && price>0;
}

//Read positive stock price
double read_pos_price(const std::string& message){
    double value{};

    while(true){
        std::cout<<message;
        if(std::cin>>value && is_valid_price(value)){
            return value;
        }
        std::cout<<"Invalid Input! Enter positive amount."<<std::endl;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

// Read non-negative transaction cost
double read_nneg_cost(const std::string& message){
    double value{};

    while(true){
        std::cout<<message;
        if(std::cin>>value && std::isfinite(value) && value >= 0){
            return value;
        }
        std::cout<<"Invalid Input! Enter non-negative cost. "<<std::endl;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

//Read positive number of shares
int read_pos_share(const std::string& message){
   int value{};
   
   while(true){
    std::cout<<message;
    if(std::cin>>value && value >0){
        return value;
    }
    std::cout<<"Invalid Input! Enter positive no of shares."<<std::endl;
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
   }
}

void Portfolio::add_trade(const StockTrade& trade){
    if(contain_stock(trade.get_stock_name())){
        throw std::invalid_argument("Stock already exists in portfolio!");
    }
    trades.push_back(trade);
}

//number of trade
std::size_t Portfolio::size() const{
    return trades.size();
};

//Portfolio calculation
double Portfolio::total_investment() const{
    return calculate_total_investment(trades);
};

double Portfolio::total_pnl() const{
    return calculate_total_pnl(trades);
};

double Portfolio::portfolio_return() const{
    return calculate_portfolio_return(trades);
};

bool Portfolio::contain_stock(const std::string& stockName) const{
    for(const StockTrade& trade: trades){
        if(trade.get_stock_name() == stockName){
            return true;
        }
    }
    return false;  
};

const std::vector<StockTrade>& Portfolio::get_trade() const{
    return trades;
};

std::size_t Portfolio::best_return_index() const{
    if(trades.empty()){
        throw std::runtime_error("Portfolio is empty!");
    }
    std::size_t best =0;

    for(std::size_t i=1; i <trades.size(); ++i){
        if(calculate_return(trades[i]) > calculate_return(trades[best])){
            best =i;
        }

    }
    return best;
};

std::size_t Portfolio::worst_return_index() const{
    if(trades.empty()){
        throw std::runtime_error("Portfolio is empty!");
    }
    std::size_t worst = 0;
    for(std::size_t i=1; i <trades.size(); ++i){
        if(calculate_return(trades[i])< calculate_return(trades[worst])){
            worst = i;
        }
    }
    return worst;
};

void Portfolio::sort_by_return() {
    ::sort_by_return(trades);
}

const StockTrade& Portfolio::get_trade(std::size_t index) const{
    if(index > trades.size()){
        throw std::invalid_argument("Index out of range!");
    }
    return trades[index];
}

void Portfolio::display_portfolio() const{
    for(const StockTrade& trade: trades){
        std::cout<<trade.get_stock_name() <<" | Return: "<<calculate_return(trade)<<"\n";
    }
}

//Calculate Investment
double calculate_investment(const StockTrade& trade){
    return (trade.get_buy_price() * trade.get_quantity());

}

//Calculate selling value
double calculate_sellingValue(const StockTrade& trade){
    return (trade.get_sell_price() * trade.get_quantity());
}

//Calculate grossPnl
// double calculate_grossPnl(double sellingValue, double investment){
//     return (sellingValue - investment);
// }

double calculate_grossPnl(const StockTrade& trade){
    double sellingValue = calculate_sellingValue(trade);
    double investment =calculate_investment(trade);
    return sellingValue - investment;
    
}

//Calculate net pnl
double calculate_net_pnl(const StockTrade& trade){
    double grossPnl = calculate_grossPnl(trade);
    return grossPnl- trade.get_transaction_cost();
}



double calculate_return(const StockTrade& trade){
    double net_pnl = calculate_net_pnl(trade);
    double investment = calculate_investment(trade);
    if(!std::isfinite(investment) || investment <= 0){
        throw std::invalid_argument("Investment must be postive");
    }
    return (net_pnl / investment) * 100.00;
}

double calculate_grossReturn(const StockTrade& trade){
    double investment = calculate_investment(trade);
    double grossPnl = calculate_grossPnl(trade);

    if(!std::isfinite(investment) || investment <= 0){
        throw std::invalid_argument("Investment must be postive");
    }
    return (grossPnl/investment) *100.00;
}

bool is_profitable(double netPnl){
    return netPnl > 0; 
}

double calculate_transactioncost_per(const StockTrade& trade){
    double investment = calculate_investment(trade);

    if(!std::isfinite(investment) || investment <= 0){
        throw std::invalid_argument("Investment must be positive!");
    }
    return (trade.get_transaction_cost() / investment) * 100.00;
}

double calculate_total_investment(const std::vector<StockTrade>& trades){
    double totalInvestment = 0.0;
    for(std::size_t i=0; i< trades.size(); ++i){
        double investment = calculate_investment(trades[i]);
        totalInvestment+= investment;
    }
    return totalInvestment;
}

double calculate_total_pnl(const std::vector<StockTrade>& trades){
    double totalPnl = 0.0;
    for(std::size_t i=0; i< trades.size(); ++i){
        double pnl = calculate_net_pnl(trades[i]);
        totalPnl += pnl;
    }
    return totalPnl;
}

double calculate_portfolio_return(const std::vector<StockTrade>& trades){

    double investment = calculate_total_investment(trades);
    if(!std::isfinite(investment) || investment <= 0){
        throw std::invalid_argument("Invalid investment!");
    }

    return (calculate_total_pnl(trades) / investment)* 100.00;
}

void sort_by_return(std::vector<StockTrade>& trades){
    std::sort(trades.begin(), 
            trades.end(),  
            [](const StockTrade& a, const StockTrade& b){ 
                return calculate_return(a)> calculate_return(b);});
}

std::size_t count_profitable_trades(const std::vector<StockTrade>& trades){
    return std::count_if(trades.begin(), trades.end(), [](const StockTrade& trades){
        return calculate_return(trades) > 0;
    });
}

std::size_t count_loss_trades(const std::vector<StockTrade>& trades){
    return std::count_if(trades.begin(), trades.end(), [](const StockTrade& trades){
        return calculate_return(trades) < 0;
    });
}

std::size_t count_high_return_trades(const std::vector<StockTrade>& trades, double threshold){
    return std::count_if(trades.begin(), trades.end(), [&threshold](const StockTrade& trades){
        return calculate_return(trades) > threshold;
    });
}