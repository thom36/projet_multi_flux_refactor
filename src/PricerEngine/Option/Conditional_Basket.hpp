#ifndef CONDITIONAL_BASKET_HPP
#define CONDITIONAL_BASKET_HPP

#include "Option.hpp"

class Conditional_Basket:public Option {
   public:
        /**
        * Constructeur de la classe Conditional_Basket
        *
        * @param[in] payment_dates_ Vecteur contenant les dates de paiement
        * @param[in] strikes_ Vecteur contenant les prix d'exercice
        * @param[in] interest_rate_ Taux d'intérêt utilisé pour le calcul
        * @param[in] option_size_ Taille de l'option ou dimension du modèle
        */
        Conditional_Basket(PnlVect* payment_dates_, PnlVect* strikes_, double interest_rate_, int option_size_);

        /**
        * Destructeur de la classe Conditional_Basket
        */
        ~Conditional_Basket();

        /**
        * Calcule le payoff du panier conditionnel
        *
        * @param[in] path Matrice contenant les trajectoires simulée des dates de paiement par le modèle sous-jacent
        * @return Le payoff du panier conditionnel basé sur la trajectoire fournie
        */
        double calculatePayoff(PnlMat* path) override;
};
#endif

