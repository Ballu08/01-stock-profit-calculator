#include "stock_cal.h"
#include<iostream>
#include<iomanip>
#include<string>
#include<limits>
#include<cmath>
#include<vector>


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

//Calculate Investment
double calculate_investment(const StockTrade& trade){
    return (trade.buyPrice * trade.quantity);

}

//Calculate selling value
double calculate_sellingValue(const StockTrade& trade){
    return (trade.sellPrice * trade.quantity);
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
    return grossPnl- trade.transactionCost;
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
    if(netPnl > 0){
       return true;
    }else{
        return false;
    }
}

double calculate_transactioncost_per(const StockTrade& trade){
    double investment = calculate_investment(trade);
    return (trade.transactionCost / investment) * 100.00;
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

double calculate_porfolio_return(const std::vector<StockTrade>& trades){
    return (calculate_total_pnl(trades) / calculate_total_investment(trades))* 100.00;
}

int best_index(const std::vector<StockTrade>& trades){
    int best_idx = 0;
    for(std::size_t i=0 ; i<trades.size() ; ++i){
        double pnl = calculate_net_pnl(trades[i]);
        if(pnl > calculate_net_pnl(trades[best_idx])){
            best_idx = i;
        }
    }

    return best_idx;
}

int worst_index(const std::vector<StockTrade>& trades){
    int worst_idx = 0;
    for(std::size_t i=0 ; i<trades.size() ; ++i){
        double pnl = calculate_net_pnl(trades[i]);
        if(pnl < calculate_net_pnl(trades[worst_idx])){
            worst_idx = i;
        }
    }

    return worst_idx; 
}

bool find_stock(std::vector<StockTrade>& trades, std::string stockName){
    for(StockTrade& trade:trades){
        if(trade.stockName == stockName){
            return true;
        }
    }
    return false;
}

double bestByPer(const std::vector<StockTrade>& trades){
    if(trades.empty()){
        throw std::invalid_argument("Portfolio is empty");
    }

    int best_idx = 0;
    for(std::size_t i=0 ; i< trades.size(); ++i){
        double current_return = calculate_return(trades[i]);
        double best_return = calculate_return(trades[best_idx]);
        if(current_return > best_return){
            best_idx = i;
        }
        
    }
    return best_idx;
}

double worstByPer(const std::vector<StockTrade>& trades){
   if(trades.empty()){
        throw std::invalid_argument("Portfolio is empty");
    }

    int worst_idx = 0;
    for(std::size_t i=0 ; i< trades.size(); ++i){
        double current_return = calculate_return(trades[i]);
        double worst_return = calculate_return(trades[worst_idx]);
        if(current_return < worst_return){
            worst_idx = i;
        }
        
    }
    return worst_idx;
}