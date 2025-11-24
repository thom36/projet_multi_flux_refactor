#pragma once

#include <iostream>
#include "pnl/pnl_random.h"
#include "pnl/pnl_vector.h"
#include "pnl/pnl_matrix.h"
#include <math.h>

/// \brief Modèle de Black Scholes
class BlackScholesModel
{
    protected :
        int size_; ///< Nombre d'actifs sous-jacents
        double r_; ///< Taux d'intérêt utilisé dans le modèle
        PnlMat* vol_cholesky_; ///< Matrice de Cholesky de la volatilité des actifs sous-jacents (sigma * L)
        PnlVect* volatility; ///< Vecteur contenant les volatilités des actifs sous-jacents
        PnlVect* S_prev; ///< Vecteur des prix des actifs à la date précédente

    public :
        /**
        * Constructeur de la classe BlackScholesModel
        *
        * @param[in] size Taille du modèle, c'est-à-dire le nombre d'actifs sous-jacents
        * @param[in] r Taux d'intérêt utilisé pour les calculs
        * @param[in] vol_cholesky Matrice de Cholesky de la volatilité (sigma * L)
        */
        BlackScholesModel(int size, double r, PnlMat* vol_cholesky);

        /**
        * Destructeur de la classe BlackScholesModel
        * Libère les ressources allouées dans le modèle
        */
        ~BlackScholesModel();

        /**
        * Simule l'évolution des actifs sous-jacents aux dates e paiement en fonction du modèle de Black-Scholes
        *
        * @param[in] spot_ Matrice contenant les prix des actifs à la date actuelle
        * @param[out] path Matrice de sortie, représentant les trajectoires simulées des actifs aux dates de paiement
        * @param[in] actual_date Date actuelle pour la simulation
        * @param[in] isMonitoringDate Booléen indiquant si la simulation se déroule sur une date de paiement
        * @param[in] payment_dates Vecteur des dates de paiement
        * @param[in] rng Générateur de nombres aléatoires pour la simulation
        * @param[in] G Vecteur de la loi normal utilisé pour le calcul du mouvement brownien
        * @param[in] Ld Vecteur utilisé pour le calcul du mouvement brownien
        */
        void asset(const PnlMat* spot_, PnlMat* path, double actual_date, bool isMonitoringDate, PnlVect* payment_dates, 
                    PnlRng* rng, PnlVect* G, PnlVect* Ld);

        /**
        * Calcule les valeurs de l'actif sous-jacent avec un déplacement (pour les calculs de différence finie)
        *
        * @param[in] size_spot Taille de l'espace des spots
        * @param[out] shift_plus Matrice de trajectoires avec un déplacement positif
        * @param[out] shift_minus Matrice de trajectoires avec un déplacement négatif
        * @param[in] path Matrice représentant le chemin simulé des prix des actifs sous-jacents
        * @param[in] col Indice de la colonne dans la matrice des actifs
        * @param[in] fdstep Pas utilisé pour les calculs de différences finies
        * @param[in] payment_dates Dates de paiement utilisées pour déterminer l'intervalle de temps
        * @param[in] actual_date Date actuelle sur laquelle le calcul doit être effectué
        */
        void shift_asset(int size_spot, PnlMat* shift_plus, PnlMat* shift_minus, const PnlMat* path, int col, double fdstep, 
                         PnlVect* payment_dates, double actual_date);
 /**
     * Remplit la matrice `path` avec les prix des actifs sous-jacents aux dates de paiement passées
     *
     * @param[in] isMonitoringDate Indique si l'on est sur une date de surveillance pour la trajectoire
     * @param[out] path Matrice contenant les prix des actifs sous-jacents aux dates de paiement
     * @param[in] past Matrice des prix passés des actifs à utiliser pour initialiser la trajectoire
     * @return Indice indiquant l'index de la prochaine date de paiement
     */
        int path_fill(bool isMonitoringDate, PnlMat* path, const PnlMat* past);
};
