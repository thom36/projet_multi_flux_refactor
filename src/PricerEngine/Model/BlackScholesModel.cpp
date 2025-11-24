#include "BlackScholesModel.hpp"

BlackScholesModel::BlackScholesModel(int size, double r, PnlMat *vol_cholesky)
{
    size_ = size;
    r_ = r;
    vol_cholesky_ = vol_cholesky;
    PnlMat* vol_cholesky_transpo = pnl_mat_copy(vol_cholesky);
    pnl_mat_transpose(vol_cholesky_transpo);
    vol_cholesky_transpo = pnl_mat_mult_mat(vol_cholesky, vol_cholesky_transpo);
    volatility = pnl_vect_create_from_zero(size_);
    for(int i = 0; i < size_; i++){
        pnl_vect_set(volatility, i, (MGET(vol_cholesky_transpo, i, i)));
    }

    pnl_mat_free(&vol_cholesky_transpo);

    S_prev = pnl_vect_create_from_zero(size_);
}

BlackScholesModel::~BlackScholesModel()
{
    pnl_vect_free(&volatility);
    pnl_vect_free(&S_prev);
}

void BlackScholesModel::asset(const PnlMat* spot_, PnlMat* path, double actual_date, bool isMonitoringDate, 
                                PnlVect* payment_dates, PnlRng* rng, PnlVect* G, PnlVect* Ld) 
{

        int index = path_fill(isMonitoringDate, path, spot_);

        if (actual_date < GET(payment_dates, payment_dates->size - 1)) {
            pnl_vect_rng_normal(G, size_, rng);
            
            pnl_mat_get_row(S_prev, spot_, spot_->m - 1);

            double dt = GET(payment_dates, index) - actual_date;

            for (int i = index; i < payment_dates->size; i++) {
                for (int d = 0; d < size_; d++) {
                    double drift = r_ - 0.5 * GET(volatility, d);
                    pnl_mat_get_row(Ld, vol_cholesky_, d);
                    double diffusion = pnl_vect_scalar_prod(Ld, G);

                    double new_price = GET(S_prev, d) * exp(drift * dt + diffusion * sqrt(dt));
                    pnl_mat_set(path, i, d, new_price);
                }

                pnl_mat_get_row(S_prev, path, i);

                if (i < payment_dates->size - 1) {
                    dt = GET(payment_dates, i + 1) - GET(payment_dates, i);
                }

                pnl_vect_rng_normal(G, size_, rng);
            }
        }
}

void BlackScholesModel::shift_asset(int size_spot, PnlMat *shift_plus, PnlMat* shift_minus, const PnlMat *path, int col, 
                                        double fdstep, PnlVect* payment_dates, double actual_date)
{
    pnl_mat_clone(shift_plus, path);
    pnl_mat_clone(shift_minus, path);

    double shift_plus_ = 1 + fdstep;
    double shift_minus_ = 1 - fdstep;

    if(actual_date <= GET(payment_dates, payment_dates->size-1))
    {
        for(int i = 0; i < payment_dates->size; i++){
            if(i >= size_spot){
                MLET(shift_plus, i, col) = MGET(path, i, col) * shift_plus_;
                MLET(shift_minus, i, col) = MGET(path, i, col) * shift_minus_;
            }
        }
    }
}

int BlackScholesModel::path_fill(bool isMonitoringDate, PnlMat* path, const PnlMat* past)
{
    int index = 0;
    if (isMonitoringDate) {
        for (int i = 0; i < past->m; i++) {
            PnlVect row_i = pnl_vect_wrap_mat_row(past, i);
            pnl_mat_set_row(path, &row_i, i);
            index++;
        }
    } else {
        for (int i = 0; i < past->m - 1; i++) {
            PnlVect row_i = pnl_vect_wrap_mat_row(past, i);
            pnl_mat_set_row(path, &row_i, i);
            index++;
        }
    }
    return index;
}
