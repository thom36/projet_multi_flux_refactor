#pragma once

#include <iostream>
#include "pnl/pnl_vector.h"
#include "pnl/pnl_matrix.h"
#include "pnl/pnl_random.h"
#include "Model/BlackScholesModel.hpp"
#include "Option/Conditional_Basket.hpp"
#include "Option/Conditional_Max.hpp"
#include <nlohmann/json.hpp>


class BlackScholesPricer {
    public:
        PnlMat* volatility; ///< Matrice de Cholesky-volatilité des actifs sous-jacents
        PnlVect* paymentDates; ///< Vecteur contenant les dates de paiement de l'option
        PnlVect* strikes; ///< Vecteur des prix d'exercice pour l'option
        int nAssets; ///< Nombre d'actifs sous-jacents
        double interestRate; ///< Taux d'intérêt utilisé dans le modèle de Black-Scholes
        double fdStep; ///< Pas de discrétisation pour le calcul numérique des dérivées
        int nSamples; ///< Nombre de simulations (échantillons)
        PnlRng* rng; ///< Générateur de nombres aléatoires pour les simulations de trajectoires
        Option* option; ///< Pointeur vers l'option dont on veut calculer le prix
        BlackScholesModel* model; ///< Modèle de Black-Scholes utilisé pour la simulation

        /**
        * Constructeur de la classe BlackScholesPricer
        *
        * @param[in] jsonParams Paramètres nécessaires à l'initialisation de l'option et du modèle
        */
        BlackScholesPricer(nlohmann::json &jsonParams);

        /**
        * Destructeur de la classe BlackScholesPricer
        * Libère les ressources allouées pour la simulation
        */
        ~BlackScholesPricer();

        /**
        * Calcule le prix de l'option, sa variance, ainsi que les deltas sur une trajectoire donnée
        *
        * @param[in] past Matrice représentant les trajectoires historiques des actifs sous-jacents, 
                            incluant les prix à la date courante ainsi que les prix aux dates de paiement passées.
        * @param[in] currentDate Date courante sur laquelle les calculs doivent être effectués
        * @param[in] isMonitoringDate Booléen indiquant si on se trouve sur une date de paiement
        * @param[out] price Le prix de l'option calculé
        * @param[out] priceStdDev L'écart-type du prix de l'option calculé
        * @param[out] deltas Les deltas de l'option, calculés sur la base de la trajectoire
        * @param[out] deltasStdDev L'écart-type des deltas calculés
        */
        void priceAndDeltas(const PnlMat *past, double currentDate, bool isMonitoringDate, double &price, double &priceStdDev, 
                                PnlVect* &deltas, PnlVect* &deltasStdDev);

        /**
        * Calcule les deltas de l'option à une date donnée
        *
        * @param[in,out] deltas Vecteur dans lequel seront stockés les deltas calculés
        * @param[in,out] deltasStdDev Vecteur dans lequel seront stockés les écarts-types des deltas
        * @param[in] St Vecteur des valeurs des actifs sous-jacents à la date courante
        * @param[in] currentDate La date courante à laquelle les deltas doivent être calculés
        */
        void calculateDeltas(PnlVect* deltas, PnlVect* deltasStdDev, PnlVect* St, double currentDate);

        /**
        * Calcule la différence de payoff sous un petit déplacement (méthode des différences finies)
        *
        * @param[in] model Modèle de Black-Scholes utilisé pour la simulation
        * @param[in] shift_plus Matrice contenant les trajectoires avec un déplacement positif
        * @param[in] shift_minus Matrice contenant les trajectoires avec un déplacement négatif
        * @param[in] shift_payoff Vecteur contenant le payoff sous les deux déplacements
        * @param[in] path Matrice contenant la trajectoire simulée complète
        * @param[in] currentDate Date courante dans la simulation
        * @param[in] index Indice de la ligne dans la matrice des actifs à utiliser la méthode
        */
        void payoffDifference(BlackScholesModel* model, PnlMat *shift_plus, PnlMat *shift_minus, PnlVect *shift_payoff, 
                                PnlMat *path, double currentDate, int index);

        /**
        * Affiche les paramètres du pricer et de l'option
        */
        void print();
};
