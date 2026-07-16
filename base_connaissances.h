#ifndef KB_H
#define KB_H

#include "regle.h"
#include <stdbool.h>
#include <stddef.h>

/**
 * @brief Node element inside the knowledge base (BC) linked list.
 */
typedef struct BCNode {
    Regle regle;                  ///< The expert rule
    struct BCNode *next;          ///< Pointer to next node
} BCNode;

/**
 * @brief Represents a Knowledge Base (BC) containing a list of rules.
 */
typedef struct {
    BCNode *head;                 ///< First node pointer
    BCNode *tail;                 ///< Last node pointer
    size_t size;                  ///< Total rules count
} BaseConnaissances;

void bc_init(BaseConnaissances *BC);
bool bc_est_vide(const BaseConnaissances *BC);

void bc_ajouter_regle_en_queue(BaseConnaissances *BC, const Regle *R); // Deep copy insertion
const Regle *bc_tete(const BaseConnaissances *BC);

bool bc_supprimer_regle_index(BaseConnaissances *BC, size_t idx);
void bc_vider(BaseConnaissances *BC);

void bc_afficher(const BaseConnaissances *BC);

#endif
