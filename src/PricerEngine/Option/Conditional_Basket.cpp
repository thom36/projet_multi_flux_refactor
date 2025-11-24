#include "Conditional_Basket.hpp"
#include <iostream>

Conditional_Basket::Conditional_Basket(PnlVect* payment_dates_, PnlVect* strikes_, double interest_rate_, int option_size_) : Option(payment_dates_, strikes_, interest_rate_, option_size_) {
    
};

Conditional_Basket::~Conditional_Basket() 
{
    
};

double Conditional_Basket::calculatePayoff(PnlMat* path) {
    double payoff = 0;
    for(int d = 0; d < payment_dates->size; d++){
        for(int i = 0; i < option_size; i++){
            payoff += MGET(path, d, i);
        }
        payoff /= option_size;
        payoff = std::max(payoff - GET(strikes, d), 0.0);
        payoff *= exp(interest_rate * (GET(payment_dates, payment_dates->size - 1) - GET(payment_dates, d)));

        if(payoff > 0){
            return payoff;
        }
    }
    return payoff;
}