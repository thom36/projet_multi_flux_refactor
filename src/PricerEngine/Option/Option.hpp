#ifndef OPTION_HPP
#define OPTION_HPP

#include <pnl/pnl_vector.h>
#include <pnl/pnl_matrix.h>
#include <algorithm>
#include <cmath>
#include <iostream> 


class Option {
    protected :
        PnlVect* payment_dates; ///< Dates de paiement de l'option
        PnlVect* strikes; ///< Les prix d'exercice (strikes) correspondants
        double interest_rate; ///< Taux d'intérêt utilisé pour le calcul
        int option_size; ///< Nombre de sous_jacent dans l'option

    public :
        /**
        * Constructeur de la classe Option
        *
        * @param[in] payment_dates Vecteur contenant les dates de paiement
        * @param[in] strikes Vecteur contenant les prix d'exercice
        * @param[in] interest_rate Taux d'intérêt utilisé pour le calcul des prix
        * @param[in] option_size Taille de l'option ou dimension du modèle
        */
        Option(PnlVect* payment_dates, PnlVect* strikes, double interest_rate, int option_size_);

        /**
        * Destructeur virtuel de la classe Option
        */
        virtual ~Option();

        /**
        * Calcule le payoff de l'option
        *
        * @param[in] path Matrice contenant les trajectoires simulée des dates de paiement par le modèle sous-jacent
        * @return Le payoff de l'option basé sur la trajectoire fournie
        */
        virtual double calculatePayoff(PnlMat* path) = 0;
};




#endif
        
        
