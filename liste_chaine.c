#include "liste_chaine.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static void *xmalloc(size_t n) {
    void *p = malloc(n);
    if (!p) { perror("malloc"); exit(EXIT_FAILURE); }
    return p;
}

static char *xstrdup(const char *s) {
    size_t n = strlen(s) + 1;
    char *p = (char *)xmalloc(n);
    memcpy(p, s, n);
    return p;
}

void liste_init(Liste *L) {
    L->head = NULL;
    L->tail = NULL;
    L->size = 0;
}

bool liste_est_vide(const Liste *L) {
    return L->head == NULL;
}

void liste_ajouter_fin(Liste *L, const char *s) {
    NoeudListe *n = (NoeudListe *)xmalloc(sizeof(NoeudListe));
    n->s = xstrdup(s);
    n->next = NULL;

    if (L->tail == NULL) {
        L->head = L->tail = n;
    } else {
        L->tail->next = n;
        L->tail = n;
    }
    L->size++;
}

// Recursive helper to check if list contains string (as requested by rule definitions)
static bool contient_rec_node(const NoeudListe *node, const char *s) {
    if (!node) return false;
    if (strcmp(node->s, s) == 0) return true;
    return contient_rec_node(node->next, s);
}

bool liste_contient(const Liste *L, const char *s) {
    return contient_rec_node(L->head, s);
}

bool liste_supprimer_premiere(Liste *L, const char *s) {
    NoeudListe *prev = NULL;
    NoeudListe *cur = L->head;

    while (cur) {
        if (strcmp(cur->s, s) == 0) {
            if (prev) prev->next = cur->next;
            else L->head = cur->next;

            if (cur == L->tail) L->tail = prev;

            free(cur->s);
            free(cur);
            L->size--;
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}

void liste_vider(Liste *L) {
    NoeudListe *cur = L->head;
    while (cur) {
        NoeudListe *nxt = cur->next;
        free(cur->s);
        free(cur);
        cur = nxt;
    }
    liste_init(L);
}

void liste_afficher(const Liste *L, const char *prefix) {
    for (NoeudListe *p = L->head; p; p = p->next) {
        printf("%s%s\n", prefix, p->s);
    }
}
