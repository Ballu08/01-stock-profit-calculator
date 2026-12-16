#include<iostream>
#include<iomanip>
#include<string>
#include<limits>
#include<cmath>

//Read positive stock price
double read_pos_price(const std::string& message){
    double value{};

    while(true){
        std::cout<<message;
        if(std::cin>>value && std::isfinite(value) && value>0){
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


int main() {

    std::cout<<"==========STOCK PROFIT & LOSS CALCULATOR===================="<<std::endl;

    //1. Get validation input

    double buyPrice = read_pos_price("Enter the buy Price: ");
    double sellPrice = read_pos_price("Enter the sell Price: ");
    int quantity = read_pos_share("Enter the qunatity: ");
    double transactionCost = read_nneg_cost("Enter the transaction cost: ");
    std::string stockName;

    std::cout<<"Enter the stock name: ";
    std::cin>>stockName;

    //2. Financial Calculation

    double investment = buyPrice * quantity;
    double sellingValue = sellPrice * quantity;
    double grossProfit = sellingValue - investment;
    double netProfit = grossProfit - transactionCost;
    double retrunPercentage = (netProfit / investment ) *100.00;
    double grossReturn = (grossProfit / investment) * 100.00;

    std::cout<<std::fixed<<std::setprecision(2);

    //3. Display Results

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