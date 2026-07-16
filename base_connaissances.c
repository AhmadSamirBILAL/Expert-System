#include "base_connaissances.h"
#include <stdlib.h>
#include <stdio.h>

static void *xmalloc(size_t n) {
    void *p = malloc(n);
    if (!p) { perror("malloc"); exit(EXIT_FAILURE); }
    return p;
}

void bc_init(BaseConnaissances *BC) {
    BC->head = NULL;
    BC->tail = NULL;
    BC->size = 0;
}

bool bc_est_vide(const BaseConnaissances *BC) {
    return BC->head == NULL;
}

void bc_ajouter_regle_en_queue(BaseConnaissances *BC, const Regle *R) {
    BCNode *n = (BCNode *)xmalloc(sizeof(BCNode));
    regle_creer(&n->regle);

    for (NoeudListe *p = R->premisses.head; p; p = p->next) {
        regle_ajouter_premisse(&n->regle, p->s);
    }
    if (R->conclusion) regle_fixer_conclusion(&n->regle, R->conclusion);

    n->next = NULL;
    if (BC->tail == NULL) {
        BC->head = BC->tail = n;
    } else {
        BC->tail->next = n;
        BC->tail = n;
    }
    BC->size++;
}

const Regle *bc_tete(const BaseConnaissances *BC) {
    return BC->head ? &BC->head->regle : NULL;
}

bool bc_supprimer_regle_index(BaseConnaissances *BC, size_t idx) {
    if (idx >= BC->size) return false;

    BCNode *prev = NULL;
    BCNode *cur = BC->head;

    for (size_t i = 0; i < idx; i++) {
        prev = cur;
        cur = cur->next;
    }

    if (prev) prev->next = cur->next;
    else BC->head = cur->next;

    if (cur == BC->tail) BC->tail = prev;

    regle_detruire(&cur->regle);
    free(cur);
    BC->size--;
    return true;
}

void bc_vider(BaseConnaissances *BC) {
    BCNode *cur = BC->head;
    while (cur) {
        BCNode *nxt = cur->next;
        regle_detruire(&cur->regle);
        free(cur);
        cur = nxt;
    }
    bc_init(BC);
}

void bc_afficher(const BaseConnaissances *BC) {
    size_t i = 0;
    for (BCNode *n = BC->head; n; n = n->next) {
        printf("[%zu] ", i++);
        regle_afficher(&n->regle);
    }
}
