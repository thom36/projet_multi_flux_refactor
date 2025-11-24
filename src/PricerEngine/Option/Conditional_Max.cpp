#include "Conditional_Max.hpp"

Conditional_Max::Conditional_Max(PnlVect* payment_dates_, PnlVect* strikes_, double interest_rate_, int option_size_) : Option(payment_dates_, strikes_, interest_rate_, option_size_) {
    this->row = pnl_vect_create_from_zero(option_size_);
};

Conditional_Max::~Conditional_Max()
{
    pnl_vect_free(&row);
};

double Conditional_Max::calculatePayoff(PnlMat* path) 
{
    double payoff = 0;
    double payoff_prev = 0;
    for(int d = 0; d < payment_dates->size; d++){
        if(payoff_prev == 0){
            pnl_mat_get_row(row, path, d);
            double current_payoff = std::max(pnl_vect_max(row) - GET(strikes, d), 0.0);
            payoff += exp(interest_rate * (GET(payment_dates, payment_dates->size - 1) - GET(payment_dates, d))) * current_payoff;
            payoff_prev = current_payoff;
        }else{
            payoff_prev = 0;
        }
    }
    return payoff;
}