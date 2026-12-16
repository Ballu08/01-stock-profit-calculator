#include<iostream>
#include<iomanip>
#include<string>

int main() {

    double buyPrice;
    double sellPrice;
    int quantity;
    double transactionCost;
    std::string stockName;

    std::cout<<"Enter the buy Price: ";
    std::cin>>buyPrice;

    std::cout<<"Enter the sell Price: ";
    std::cin>>sellPrice;

    std::cout<<"Enter the qunatity: ";
    std::cin>>quantity;

    std::cout<<"Enter the transaction cost: ";
    std::cin>>transactionCost;
    
    std::cout<<"Enter the stock name: ";
    std::cin>>stockName;

    double investment = buyPrice * quantity;
    double sellingValue = sellPrice * quantity;
    double grossProfit = sellingValue - investment;
    double netProfit = grossProfit - transactionCost;
    double retrunPercentage = (netProfit / investment ) *100.00;
    double grossReturn = (grossProfit / investment) * 100.00;

    std::cout<<std::fixed<<std::setprecision(2);

    std::cout<<"\n===========STOCK REPORT==========="<<std::endl;

    std::cout<<"Stock Name: : "<< stockName <<std::endl;
    std::cout<<"Investment: Rs. "<< investment <<std::endl;
    std::cout<<"Selling value: Rs. "<< sellingValue <<std::endl;
    std::cout<<"Gross Profit/Loss: Rs. "<< grossProfit<<std::endl;
    std::cout<<"Net Profit/Loss: Rs. "<< netProfit <<std::endl;
    std::cout<<"Return : "<< retrunPercentage <<"%"<<std::endl;
    std::cout<<"Gross Return : "<<grossReturn <<"%"<<std::endl;


    if(netProfit > 0) {
        std::cout<<"Profit was made on stock: "<<stockName <<" of "<< netProfit <<std::endl;
    }else if(netProfit < 0){
        std::cout<<"There is loss on stock: "<<stockName <<" of "<<netProfit<<std::endl;
    }else{
        std::cout<<"There is no profit/Loss on stock: "<<stockName <<std::endl;
    }


    return 0;
}