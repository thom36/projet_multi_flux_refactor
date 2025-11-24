#include <iostream>
#include "pricer.hpp"
#include "json_reader.hpp"


BlackScholesPricer::BlackScholesPricer(nlohmann::json &jsonParams) {
    // récupération des paramètres dans le fichier json
    jsonParams.at("VolCholeskyLines").get_to(volatility);
    jsonParams.at("MathPaymentDates").get_to(paymentDates);
    jsonParams.at("Strikes").get_to(strikes);
    jsonParams.at("DomesticInterestRate").get_to(interestRate);
    jsonParams.at("RelativeFiniteDifferenceStep").get_to(fdStep);
    jsonParams.at("SampleNb").get_to(nSamples);
    nAssets = volatility->n;

    // Détermination du type de payoff
    std::string payoff;
    jsonParams.at("PayoffType").get_to(payoff);
    if (payoff == "ConditionalBasket"){
        option = new Conditional_Basket(paymentDates, strikes, interestRate, nAssets);
    }
    else if (payoff == "ConditionalMax"){
        option = new Conditional_Max(paymentDates, strikes, interestRate, nAssets);
    }

    model = new BlackScholesModel(nAssets, interestRate, volatility);

    rng = pnl_rng_create(PNL_RNG_MERSENNE);
    pnl_rng_sseed(rng, time(NULL));

}

BlackScholesPricer::~BlackScholesPricer() {
    pnl_vect_free(&paymentDates);
    pnl_vect_free(&strikes);
    pnl_mat_free(&volatility);
    pnl_rng_free(&rng);
    model->~BlackScholesModel();
    option->~Option();

}

void BlackScholesPricer::print() {
    std::cout << "nAssets: " << nAssets << std::endl;
    std::cout << "fdStep: " << fdStep << std::endl;
    std::cout << "nSamples: " << nSamples << std::endl;
    std::cout << "strikes: ";
    pnl_vect_print_asrow(strikes);
    std::cout << "paymentDates: ";
    pnl_vect_print_asrow(paymentDates);
    std::cout << "volatility: ";
    pnl_mat_print(volatility);
}

void BlackScholesPricer::priceAndDeltas(const PnlMat *past, double currentDate, bool isMonitoringDate, double &price, double &priceStdDev, PnlVect* &deltas, PnlVect* &deltasStdDev) {
    price = 0.;
    priceStdDev = 0.;
    deltas = pnl_vect_create_from_zero(nAssets);
    deltasStdDev = pnl_vect_create_from_zero(nAssets);

    PnlMat* path = pnl_mat_create(paymentDates->size, nAssets);
    PnlMat* shift_plus = pnl_mat_create(paymentDates->size, nAssets); 
    PnlMat* shift_minus = pnl_mat_create(paymentDates->size, nAssets);
    PnlVect* shift_payoff = pnl_vect_create(nAssets);
    PnlVect* St = pnl_vect_create(nAssets);
    pnl_mat_get_row(St, past, past->m - 1);

    PnlVect* G = pnl_vect_create(nAssets);
    PnlVect* Ld = pnl_vect_create(nAssets);

    for(int i = 0; i < nSamples; i++){
        model->asset(past, path, currentDate, isMonitoringDate, paymentDates, rng, G, Ld);
        double flux = option->calculatePayoff(path);
        price += flux;
        priceStdDev += pow(flux, 2);

        payoffDifference(model, shift_plus, shift_minus, shift_payoff, path, currentDate, past->m - 1);
        pnl_vect_plus_vect(deltas, shift_payoff);
        pnl_vect_mult_vect_term(shift_payoff, shift_payoff);
        pnl_vect_plus_vect(deltasStdDev, shift_payoff);
    }

    price /= nSamples;
    priceStdDev /= nSamples;
    priceStdDev = sqrt(abs((priceStdDev - pow(price, 2))) / nSamples);

    price *= exp(-interestRate * (GET(paymentDates, paymentDates->size-1) - currentDate));
    priceStdDev *= exp(-2 * interestRate * (GET(paymentDates, paymentDates->size-1) - currentDate));
    calculateDeltas(deltas, deltasStdDev, St, currentDate);

    pnl_mat_free(&path);
    pnl_mat_free(&shift_plus);
    pnl_mat_free(&shift_minus);
    pnl_vect_free(&shift_payoff);
    pnl_vect_free(&St);
    pnl_vect_free(&G);
    pnl_vect_free(&Ld);
}

void BlackScholesPricer::calculateDeltas(PnlVect* deltas, PnlVect* deltasStdDev, PnlVect* St, double currentDate) {
    double coeff = exp(-interestRate * (GET(paymentDates, paymentDates->size-1) - currentDate)) / (nSamples* 2 * fdStep);
    double coeff_stdev = exp(-2 * interestRate * (GET(paymentDates, paymentDates->size-1) - currentDate)) / (nSamples* 4 * pow(fdStep, 2));

    pnl_vect_mult_scalar(deltas, coeff);
    pnl_vect_mult_scalar(deltasStdDev, coeff_stdev);

    pnl_vect_div_vect_term(deltas, St);
    pnl_vect_mult_vect_term(St, St);
    pnl_vect_div_vect_term(deltasStdDev, St);

    PnlVect* deltas_squared = pnl_vect_copy(deltas);
    pnl_vect_mult_vect_term(deltas_squared, deltas_squared);

    pnl_vect_minus_vect(deltasStdDev, deltas_squared);
    pnl_vect_map_inplace(deltasStdDev, abs);
    pnl_vect_map_inplace(deltasStdDev, sqrt);

    pnl_vect_div_scalar(deltasStdDev, sqrt(nSamples));


    pnl_vect_free(&deltas_squared);
}

void BlackScholesPricer::payoffDifference(BlackScholesModel* model, PnlMat* shift_plus, PnlMat* shift_minus, PnlVect *shift_payoff, PnlMat *path, double currentDate, int index) {
    double payoff_plus = 0.;
    double payoff_minus = 0.;
    
    for(int i = 0; i < nAssets; i++){
       model->shift_asset(index, shift_plus, shift_minus, path, i, fdStep, paymentDates, currentDate);
       payoff_plus = option->calculatePayoff(shift_plus);
       payoff_minus = option->calculatePayoff(shift_minus);
       LET(shift_payoff, i) = (payoff_plus - payoff_minus);
    }
}