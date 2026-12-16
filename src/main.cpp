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
double calculate_investment(double buyPrice, int quantity){
    return (buyPrice * quantity);

}

//Calculate net pnl
double calculate_net_pnl(double buyPrice, double sellPrice, int quantity, double transactionCost){
    return ((sellPrice - buyPrice) * quantity) - transactionCost;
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
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(std::cin, stockName);

    //2. Financial Calculation

    double investment = calculate_investment(buyPrice, quantity);
    double sellingValue = sellPrice * quantity;
    double grossProfit = sellingValue - investment;
    double netProfit = grossProfit - transactionCost;
    double returnPercentage = (netProfit / investment ) *100.00;
    double grossReturn = (grossProfit / investment) * 100.00;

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


    if(netProfit > 0) {
        std::cout<<"Profit was made on stock: "<<stockName <<" of "<< netProfit <<std::endl;
    }else if(netProfit < 0){
        std::cout<<"There is loss on stock: "<<stockName <<" of "<<netProfit<<std::endl;
    }else{
        std::cout<<"There is no profit/Loss on stock: "<<stockName <<std::endl;
    }


    return 0;
}