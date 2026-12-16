#include "stock_cal.h"

#include<cassert>
#include<cmath>
#include<iostream>

int main(){

    StockTrade trade{
        "Reliance",
        100.0,
        120.0,
        10,
        20.0
    };

    //Test investment 
    assert(calculate_investment(trade)==1000.0);

    //Test selling value
    assert(calculate_sellingValue(trade)==1200.0);

    //Test gross PnL
    assert(calculate_grossPnl(trade)==200.0);

    //Test net Pnl
    assert(calculate_net_pnl(trade)==180.0);

    //Test profitability
    assert(is_profitable(180.0));

    //Test net return
    assert(std::abs(calculate_return(trade)-18.0)<0.000001);

    std::cout<<"All financial tests passed!\n";

    return 0;
}