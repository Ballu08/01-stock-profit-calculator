#include<iostream>
#include<cmath>
#include<vector>
#include<memory>
#include<utility>

class Order{
    protected:
        int orderId;
        std::string symbol;
        int quantity;

    public:
        Order(int id, const std::string& sym, int qty):orderId(id), symbol(sym), quantity(qty){
            if(id <= 0 || sym.empty() || qty<=0){
                throw std::invalid_argument("Invalid order data!");
            }
        };

        virtual void display() const{ //runtime polymorphism (dynamic dispatch).
            std::cout<<"Order ID: "<<orderId<<std::endl;
            std::cout<<"Symbol: "<<symbol <<std::endl;
            std::cout<<"Order quantity: "<<quantity <<std::endl;
        }

        virtual void execute() const = 0; //pure virtual/ Every concrete order type must implement its own execution behavior.

        Order(Order&& other) noexcept: Order(other.orderId, std::move(other.symbol), other.quantity){
            std::cout<<"Order move ctor called!\n";
        }

        Order(const Order& other) = default;

        Order& operator=(const Order& other){ // copy assignmnt 
            if(this == &other){ //check for self-assignment
                return *this;
            }

            orderId = other.orderId;
            symbol = other.symbol;
            quantity = other.quantity;

            std::cout<<"order copy assignment called\n";

            return *this;
        }

        Order& operator=(Order&& other) noexcept{
            if(this == &other){
                return *this;
            }

            orderId = other.orderId;
            symbol = std::move(other.symbol);
            quantity = other.quantity;

            std::cout<<"order move assignment called!\n";
            return *this;
        }


        virtual ~Order() = default;
};

class MarketOrder : public Order{
    public:
        MarketOrder(int id, const std::string& sym, int qty): Order(id, sym, qty){};
            
        void execute() const override{
            std::cout<<"Executing the order: "<<std::endl;
        }

        MarketOrder(const MarketOrder& other): Order(other.orderId, other.symbol, other.quantity){
            std::cout<<"MarketOrder copy constructor called\n";
        }

        MarketOrder(MarketOrder&& other) noexcept :Order(std::move(other)){
            std::cout<<"MarketOrder move constructor called!"<<std::endl;
        }

        void set_quantity(int quantity){
            if(quantity <=0){
                throw std::invalid_argument("Invalid quantity, should be postive!");
            }
            this -> quantity = quantity;
        }

        MarketOrder& operator=(const MarketOrder& other){ //copy assignment 
            Order::operator=(other);
            return *this;
        }

        MarketOrder& operator=(MarketOrder&& other){ //move assignment
            Order::operator=(std::move(other));
            return *this;
        }
};

class LimitOrder : public Order{
    private:
        double limitOrder;

    public:
        LimitOrder(int id, const std::string& sym, int qty, double lmt): Order(id, sym, qty), limitOrder(lmt){
            if(!std::isfinite(lmt) || lmt <=0){
                throw std::invalid_argument("Invalid limit price!");
            }
        };

        void execute() const override{
            std::cout<<"Executing limit order: "<<std::endl;
        }

        void display() const override{
            Order::display(); //explicit base-class member access
            std::cout<<"Limit price: "<<limitOrder <<std::endl;
        }; 

};

class StopOrder : public Order{
    private:
        double stopPrice;
    
    public:
        StopOrder(int id, const std::string& sym, int qty, double stporder): Order(id, sym, qty), stopPrice(stporder){
            if(!std::isfinite(stporder) || stporder <= 0){
                throw std::invalid_argument("Invalid stop order!");
            }
        };

        void execute() const override{
            std::cout<<"Executing stop price: " <<std::endl;
        }

        void display() const override{
            Order::display();
            std::cout<<"Stop price: "<<stopPrice <<std::endl;
        }
};

int main(){

    std::vector<std::unique_ptr<Order>> orders;

    orders.push_back(std::make_unique<MarketOrder>(101, "Reliance", 10));
    orders.push_back(std::make_unique<LimitOrder>(102, "TCS", 20, 3500.0));
    orders.push_back(std::make_unique<StopOrder>(103, "INFY",200, 14500.5));

    for(const auto& order: orders){
        order ->display();
        std::cout<<"\n";
    }

    auto order= std::make_unique<MarketOrder>(104, "HDFC", 50);

    orders.push_back(std::move(order));

    if(order == nullptr){
        std::cout<<"Ownership trasnferred!" <<std::endl;
    }

    std::shared_ptr<MarketOrder> order1 = std::make_shared<MarketOrder>(101, "Reliance", 10);

    std::shared_ptr<MarketOrder> order2 = order1;

    std::cout<<order1.use_count() <<std::endl;


    return 0;
}

//Resource Acquisition Is Initialization.(RAII)

/*The idea:
1. Acquire a resource when an object is initialized.
2. Let that object manage the resource.
3. Release the resource automatically when the object is destroyed.

*/