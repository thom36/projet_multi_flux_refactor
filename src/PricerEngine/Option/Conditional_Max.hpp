#ifndef CONDITIONAL_MAX_HPP
#define CONDITIONAL_MAX_HPP

#include "Option.hpp"

class Conditional_Max:public Option {
    protected:
        PnlVect* row; ///< Vecteur pour contenir les éléments intermédiaires nécessaires au calcul

    public:
        /**
        * Constructeur de la classe Conditional_Max
        *
        * @param[in] payment_dates_ Vecteur contenant les dates de paiement
        * @param[in] strikes_ Vecteur contenant les prix d'exercice
        * @param[in] interest_rate_ Taux d'intérêt utilisé pour le calcul
        * @param[in] option_size_ Taille de l'option ou dimension du modèle
        */
        Conditional_Max(PnlVect* payment_dates_, PnlVect* strikes_, double interest_rate_, int option_size_);

        /**
        * Destructeur de la classe Conditional_Max
        */
        ~Conditional_Max();

        /**
        * Calcule le payoff conditionnel maximal
        *
        * @param[in] path Matrice contenant les trajectoires simulée des dates de paiement par le modèle sous-jacent
        * @return Le payoff conditionnel maximal basé sur la trajectoire fournie
        */
        double calculatePayoff(PnlMat* path) override;
};

#endif