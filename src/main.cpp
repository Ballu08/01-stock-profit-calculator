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

//Calculate selling value
double calculate_sellingValue(double sellPrice, int quantity){
    return (sellPrice * quantity);
}

//Calculate grossPnl
double calculate_grossPnl(double sellingValue, double investment){
    return (sellingValue - investment);
}

//Calculate net pnl
double calculate_net_pnl(double grossPnl, double transactionCost){
    return grossPnl- transactionCost;
}

double calculate_return(double net_pnl, double investment){

    if(!std::isfinite(investment) || investment <= 0){
        throw std::invalid_argument("Investment must be postive");
    }
    return (net_pnl / investment) * 100.00;
}

double calculate_grossReturn(double grossPnl, double investment){
    if(!std::isfinite(investment) || investment <= 0){
        throw std::invalid_argument("Investment must be postive");
    }
    return (grossPnl/investment) *100.00;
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


    if(netProfit > 0) {
        std::cout<<"Profit was made on stock: "<<stockName <<" of "<< netProfit <<std::endl;
    }else if(netProfit < 0){
        std::cout<<"There is loss on stock: "<<stockName <<" of "<<-netProfit<<std::endl;
    }else{
        std::cout<<"There is no profit/Loss on stock: "<<stockName <<std::endl;
    }


    return 0;
}