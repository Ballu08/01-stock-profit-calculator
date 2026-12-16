#include "stock_cal.h"
#include<iostream>
#include<iomanip>
#include<string>
#include<limits>
#include<cmath>

int main() {

    std::cout<<"==========STOCK PROFIT & LOSS CALCULATOR===================="<<std::endl;


    //create a trade object 
    StockTrade trade;

    //1. Get validation input

    trade.buyPrice = read_pos_price("Enter the buy Price: ");
    trade.sellPrice = read_pos_price("Enter the sell Price: ");
    trade.quantity = read_pos_share("Enter the qunatity: ");
    trade.transactionCost = read_nneg_cost("Enter the transaction cost: ");
    

    std::cout<<"Enter the stock name: ";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(std::cin, trade.stockName);

    //2. Financial Calculation

    double investment = calculate_investment(trade);
    double sellingValue = calculate_sellingValue(trade);
    double grossProfit = calculate_grossPnl(trade);
    double netProfit = calculate_net_pnl(trade);
    double returnPercentage = calculate_return(trade);
    double grossReturn = calculate_grossReturn(trade);
    double transactionCost = calculate_transactioncost_per(trade);

    std::cout<<std::fixed<<std::setprecision(2);

    //3. Display Results

    std::cout<<"\n===========STOCK REPORT==========="<<std::endl;

    std::cout<<"Stock Name: : "<< trade.stockName <<std::endl;
    std::cout<<"Investment: Rs. "<< investment <<std::endl;
    std::cout<<"Selling value: Rs. "<< sellingValue <<std::endl;
    std::cout<<"Gross Profit/Loss: Rs. "<< grossProfit<<std::endl;
    std::cout<<"Net Profit/Loss: Rs. "<< netProfit <<std::endl;
    std::cout<<"Return : "<< returnPercentage <<"%"<<std::endl;
    std::cout<<"Gross Return : "<<grossReturn <<"%"<<std::endl;
    std::cout<<std::boolalpha<<is_profitable(netProfit)<<std::endl;
    std::cout<<"Transactioncost Percentage: "<<transactionCost<<"%"<<std::endl;

    if(netProfit > 0) {
        std::cout<<"Profit was made on stock: "<<trade.stockName <<" of "<< netProfit <<std::endl;
    }else if(netProfit < 0){
        std::cout<<"There is loss on stock: "<<trade.stockName <<" of "<<-netProfit<<std::endl;
    }else{
        std::cout<<"There is no profit/Loss on stock: "<<trade.stockName <<std::endl;
    }

    return 0;
}