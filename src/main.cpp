#include "stock_cal.h"
#include<iostream>
#include<iomanip>
#include<string>
#include<limits>
#include<cmath>
#include<vector>

int main() {

    std::cout<<"===================MULTI-STOCK PORTFOLIO ANALYZER======================"<<std::endl;

    //1. ask how many trades
    int numOfTrades = read_pos_share("Enter number of trades: ");
    if(numOfTrades <=0){
        std::cout<<"Portfolio must contain atleast one trade\n";
        return 1;
    }

    Portfolio portfolio;

    const std::vector<StockTrade>& trades = portfolio.get_trade();

    // //4. collect trade information
    for(int i=0; i<numOfTrades ; i++){
        std::cout<<"\nEnter details for trades "<<i+1 <<std::endl;

        double buy = read_pos_price("Enter the buy Price: ");
        double sell = read_pos_price("Enter the sell Price: ");
        int qty = read_pos_share("Enter the qunatity: ");
        double cost = read_nneg_cost("Enter the transaction cost: ");

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::string name;

        std::cout<<"Enter the name of stock: ";
        std::getline(std::cin, name);

        StockTrade trades{name, buy, sell, qty, cost};
        portfolio.add_trade(trades);
    }

    double totalInvestment = portfolio.total_investment();
    double totalPnl = portfolio.total_pnl();
    double portfolioReturn = portfolio.portfolio_return();
    // std::size_t bestStock = bestByPer(trades);
    // std::size_t worstStock = worstByPer(trades);
    
    std::cout<<std::endl;
    //display report
    std::cout<<std::fixed << std::setprecision(2);

    // std::cout<<"=====================TRADE REPORT======================="<<std::endl;

    // for(const StockTrade& trade : trades){
    //     std::cout<<"\nStock: "<< trade.get_stock_name()<< std::endl;
    //     std::cout<<"Investment: Rs. "<< calculate_investment(trade) <<std::endl;
    //     std::cout<<"Net PnL: Rs. "<<calculate_net_pnl(trade)<< std::endl;
    // }

    portfolio.display_portfolio();

    std::cout<<std::endl;

    std::cout<<"======================PORTFOLIO SUMMARY================"<<std::endl;

    std::cout<<"\nTotal Trades: "<< portfolio.size() <<std::endl;
    std::cout<<"Total Investment: "<< totalInvestment <<std::endl;
    std::cout<<"Total net PnL: "<< totalPnl <<std::endl;
    std::cout<<"Portfolio Retrun : "<< portfolioReturn <<"%"<<std::endl;
    // std::cout<<"Best performing stock by % : "<<trades[bestStock].get_stock_name() << std::endl;
    // std::cout<<"Best Return: "<<calculate_return(trades[bestStock]) <<std::endl;
    // std::cout<<"Worst performing stock by %: "<< trades[worstStock].get_stock_name()<<std::endl;
    // std::cout<<"Worst Return: "<<calculate_return(trades[worstStock]) <<std::endl;
    std::cout<<"Stock present? "<<std::boolalpha<<portfolio.contain_stock("TCS")<<std::endl;

    std::cout<<std::endl;

    std::cout<<"============================PORTFOLIO ANALYSIS===================="<<std::endl;

    // std::size_t bestStockIdx = best_return_index(trades);
    // std::size_t worstStockIdx = worst_return_index(trades);

    // std::cout<<"\nTotal Trades: "<< trades.size() <<std::endl;

    // std::cout<<"\nProfitable Trades: "<<count_profitable_trades(trades) <<std::endl;
    // std::cout<<"Loss making trades: "<<count_loss_trades(trades) <<std::endl;
    std::cout<<"\nBest stock: "<<trades[portfolio.best_return_index()].get_stock_name()<<std::endl;
    std::cout<<"Best return: "<<calculate_return(trades[portfolio.best_return_index()])<<"%" <<std::endl;
    std::cout<<"\nWorst stock: "<< trades[portfolio.worst_return_index()].get_stock_name() <<std::endl;
    std::cout<<"Worst retun: "<<calculate_return(trades[portfolio.worst_return_index()])<<"%"<<std::endl;
    // std::cout<<"\nStock with return above10%: "<<count_high_return_trades(trades,10)<<std::endl;
    // std::cout<<"Stock in list: "<<std::boolalpha<<find_stock_stl(trades,"TCS") <<std::endl;

    std::cout<<"===================================SORTED PORTFOLIO========================"<<std::endl;
    portfolio.sort_by_return();
    
    for(const StockTrade& trade: portfolio.get_trade()){
        std::cout<<trade.get_stock_name() << " | " <<calculate_return(trade) <<"%"<<std::endl;
    }

    return 0;
}