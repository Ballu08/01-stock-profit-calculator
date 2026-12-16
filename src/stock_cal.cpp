#include "stock_cal.h"
#include<iostream>
#include<iomanip>
#include<string>
#include<limits>
#include<cmath>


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
double calculate_investment(StockTrade& trade){
    return (trade.buyPrice * trade.quantity);

}

//Calculate selling value
double calculate_sellingValue(StockTrade& trade){
    return (trade.sellPrice * trade.quantity);
}

//Calculate grossPnl
// double calculate_grossPnl(double sellingValue, double investment){
//     return (sellingValue - investment);
// }

double calculate_grossPnl(StockTrade& trade){
    double sellingValue = calculate_sellingValue(trade);
    double investment =calculate_investment(trade);
    return sellingValue - investment;
    
}

//Calculate net pnl
double calculate_net_pnl(StockTrade& trade){
    double grossPnl = calculate_grossPnl(trade);
    return grossPnl- trade.transactionCost;
}



double calculate_return(StockTrade& trade){
    double net_pnl = calculate_net_pnl(trade);
    double investment = calculate_investment(trade);
    if(!std::isfinite(investment) || investment <= 0){
        throw std::invalid_argument("Investment must be postive");
    }
    return (net_pnl / investment) * 100.00;
}

double calculate_grossReturn(StockTrade& trade){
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

double calculate_transactioncost_per(StockTrade& trade){
    double investment = calculate_investment(trade);
    return (trade.transactionCost / investment) * 100.00;
}