#include "moteur.h"
#include "hach.h"
#include <stdio.h>

bool premisses_satisfaites(const Regle *R, const BaseFaits *BF) {
    for (NoeudListe *p = R->premisses.head; p; p = p->next) {
        if (!liste_contient(BF, p->s)) return false;
    }
    return true;
}

void lancer_inference(const BaseConnaissances *BC, BaseFaits *BF, TableIndex *ht, GrapheDependances *gd) {
    bool nouveau = true;

    while (nouveau) {
        nouveau = false;

        // Traverse each rule inside the knowledge base
        for (BCNode *n = BC->head; n != NULL; n = n->next) {
            const Regle *R = &n->regle;
            const char *c = regle_obtenir_conclusion(R);
            if (!c) continue;

            // Check if premises are satisfied and the conclusion is not already known (using hash table)
            if (premisses_satisfaites(R, BF) && !hash_table_contains(ht, c)) {
                liste_ajouter_fin(BF, c);
                hash_table_insert(ht, c);
                dependances_ajouter(gd, c, R);
                printf(">> New Deduction: %s\n", c);
                nouveau = true; // Flag to repeat forward chaining because a new fact was inferred
            }
        }
    }
}