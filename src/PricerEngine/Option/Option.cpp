#include "Option.hpp"

Option::Option(PnlVect* payment_dates_, PnlVect* strikes_, double interest_rate_, int option_size_){
    this->payment_dates = payment_dates_;
    this->strikes = strikes_;
    this->interest_rate = interest_rate_;
    this->option_size = option_size_;
}

Option::~Option(){}