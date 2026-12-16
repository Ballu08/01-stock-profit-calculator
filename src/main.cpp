#include "stock_cal.h"
#include<iostream>
#include<iomanip>
#include<string>
#include<limits>
#include<cmath>

int main() {

    std::cout<<"==========STOCK PROFIT & LOSS CALCULATOR===================="<<std::endl;

    //1. Get validation input

    double buyPrice = read_pos_price("Enter the buy Price: ");
    double sellPrice = read_pos_price("Enter the sell Price: ");
    int quantity = read_pos_share("Enter the qunatity: ");
    double transactionCost = read_nneg_cost("Enter the transaction cost: ");
    
    
    std::string stockName;
    std::cout<<"Enter the stock name: ";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(std::cin, stockName);

    //2. Financial Calculation

    double investment = calculate_investment(buyPrice, quantity);
    double sellingValue = calculate_sellingValue(sellPrice, quantity);
    double grossProfit = calculate_grossPnl(sellingValue, investment);
    double netProfit = calculate_net_pnl(grossProfit ,transactionCost);
    double returnPercentage = calculate_return(netProfit, investment);
    double grossReturn = calculate_grossReturn(grossProfit, investment);

    std::cout<<std::fixed<<std::setprecision(2);

    //3. Display Results

    std::cout<<"\n===========STOCK REPORT==========="<<std::endl;

    std::cout<<"Stock Name: : "<< stockName <<std::endl;
    std::cout<<"Investment: Rs. "<< investment <<std::endl;
    std::cout<<"Selling value: Rs. "<< sellingValue <<std::endl;
    std::cout<<"Gross Profit/Loss: Rs. "<< grossProfit<<std::endl;
    std::cout<<"Net Profit/Loss: Rs. "<< netProfit <<std::endl;
    std::cout<<"Return : "<< returnPercentage <<"%"<<std::endl;
    std::cout<<"Gross Return : "<<grossReturn <<"%"<<std::endl;
    std::cout<<std::boolalpha<<is_profitable(netProfit)<<std::endl;
    std::cout<<"Transactioncost Percentage: "<<transactionCost<<"%"<<std::endl;

    if(netProfit > 0) {
        std::cout<<"Profit was made on stock: "<<stockName <<" of "<< netProfit <<std::endl;
    }else if(netProfit < 0){
        std::cout<<"There is loss on stock: "<<stockName <<" of "<<-netProfit<<std::endl;
    }else{
        std::cout<<"There is no profit/Loss on stock: "<<stockName <<std::endl;
    }

    return 0;
}