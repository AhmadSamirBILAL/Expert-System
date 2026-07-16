#ifndef RULE_H
#define RULE_H

#include "liste_chaine.h"
#include <stdbool.h>

/**
 * @brief Structure modeling an expert system rule (IF premise_list THEN conclusion).
 */
typedef struct {
    Liste premisses;      ///< Linked list of premise propositions (AND logic)
    char *conclusion;     ///< Conclusion proposition string (NULL if not defined)
} Regle;

void regle_creer(Regle *R);
void regle_ajouter_premisse(Regle *R, const char *p);
bool regle_supprimer_premisse(Regle *R, const char *p);
bool regle_premisses_vide(const Regle *R);

void regle_fixer_conclusion(Regle *R, const char *c);
const char *regle_obtenir_conclusion(const Regle *R);

void regle_detruire(Regle *R);
void regle_afficher(const Regle *R);

#endif
