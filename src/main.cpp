#include "stock_cal.h"
#include<iostream>
#include<iomanip>
#include<string>
#include<limits>
#include<cmath>
#include<vector>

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

    std::cout<<std::endl;

    std::cout<<"===================MULTI-STOCK PORTFOLIO ANALYZER======================"<<std::endl;

    //1. ask how many trades
    int numOfTrades = read_pos_price("Enter number of trades: ");

    //2. create vector of trades
    std::vector<StockTrade> trades;

    //3. reserve memory in advance
    trades.reserve(numOfTrades);

    //4. collect trade information
    for(int i=0; i<numOfTrades ; i++){
        //StockTrade trades{};
        std::cout<<"\nEnter details for trades "<<i+1 <<std::endl;

        trade.buyPrice = read_pos_price("Enter the buy Price: ");
        trade.sellPrice = read_pos_price("Enter the sell Price: ");
        trade.quantity = read_pos_share("Enter the qunatity: ");
        trade.transactionCost = read_nneg_cost("Enter the transaction cost: ");

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout<<"Enter the name of stock: ";
        std::getline(std::cin, trade.stockName);

        trades.push_back(trade);
    }

    // //Calculate the porfolio results
    // double totalInvestment =0.0;
    // double totalPnl =0.0;

    // std::size_t bestIndex = 0;
    // std::size_t worstIndex = 0;

    // for(std::size_t i=0 ; i< trades.size(); ++i){
    //     double investment = calculate_investment(trades[i]);
    //     double pnl = calculate_net_pnl(trades[i]);

    //     totalInvestment += investment;
    //     totalPnl += pnl;

    //     if(pnl > calculate_net_pnl(trades[bestIndex])){
    //         bestIndex = i;
    //     }

    //     if(pnl < calculate_net_pnl(trades[worstIndex])){
    //         worstIndex = i;
    //     }
    // }

    // //calculate portfolio return
    // if(!std::isfinite(totalInvestment) || !std::isfinite(totalPnl) || totalInvestment <=0){
    //     std::cerr<<"Invalid Portfolio calculation.\n";
    //     return 1;
    // }

    // double portfolioReturn = (totalPnl/ totalInvestment) *100.00;


    double totalInvestment = calculate_total_investment(trades);
    double totalPnl = calculate_total_pnl(trades);
    double portfolioReturn = calculate_porfolio_return(trades);
    //int bestIndex = best_index(trades);
    //int worstIndex = worst_index(trades);
    double bestStock = bestByPer(trades);
    double worstStock = worstByPer(trades);
    
    std::cout<<std::endl;
    //display report
    std::cout<<std::fixed << std::setprecision(2);
    std::cout<<"=====================TRADE REPORT======================="<<std::endl;

    for(const StockTrade& trade : trades){
        std::cout<<"\nStock: "<< trade.stockName<< std::endl;
        std::cout<<"Investment: Rs. "<< calculate_investment(trade) <<std::endl;
        std::cout<<"Net PnL: Rs. "<<calculate_net_pnl(trade)<< std::endl;
    }

    std::cout<<std::endl;

    std::cout<<"======================PORTFOLIO SUMMARY================"<<std::endl;

    std::cout<<"\nTotal Trades: "<< trades.size() <<std::endl;
    std::cout<<"Total Investment: "<< totalInvestment <<std::endl;
    std::cout<<"Total net PnL: "<< totalPnl <<std::endl;
    std::cout<<"Portfolio Retrun : "<< portfolioReturn <<"%"<<std::endl;
    //std::cout<<"Best performing stock: "<< trades[bestIndex].stockName <<std::endl;
    //std::cout<<"Worst performing stock: "<< trades[worstIndex].stockName <<std::endl;
    std::cout<<"Best performing stock by % : "<<trades[bestStock].stockName << std::endl;
    std::cout<<"Best Return: "<<calculate_return(trades[bestStock]) <<std::endl;
    std::cout<<"Worst performing stock by %: "<< trades[worstStock].stockName<<std::endl;
    std::cout<<"Worst Return: "<<calculate_return(trades[worstStock]) <<std::endl;

    return 0;
}