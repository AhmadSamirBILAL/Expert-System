#ifndef INFERENCE_H
#define INFERENCE_H

#include "base_connaissances.h"
#include "hach.h"

typedef Liste BaseFaits;

/**
 * @brief Structure storing a deduction and its supporting premise nodes.
 */
typedef struct Dependance {
    char *fait;                      ///< The deduced fact proposition
    char **premisses_utilisees;      ///< Array of premise strings that proved the fact
    size_t nb_premisses;             ///< Number of premises
    struct Dependance *next;
} Dependance;

/**
 * @brief Dependency graph head containing all deductions linkages.
 */
typedef struct {
    Dependance *head;
} GrapheDependances;

bool premisses_satisfaites(const Regle *R, const BaseFaits *BF);
void lancer_inference(const BaseConnaissances *BC, BaseFaits *BF, TableIndex *ht, GrapheDependances *gd);
void dependances_init(GrapheDependances *gd);
void dependances_ajouter(GrapheDependances *gd, const char *fait, const Regle *R);
void dependances_supprimer_fait(GrapheDependances *gd, const char *fait, BaseFaits *BF, TableIndex *ht);
void dependances_vider(GrapheDependances *gd);

void dependances_afficher(const GrapheDependances *gd);

#endif