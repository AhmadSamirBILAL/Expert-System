#include "regle.h"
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

void regle_creer(Regle *R) {
    liste_init(&R->premisses);
    R->conclusion = NULL;
}

void regle_ajouter_premisse(Regle *R, const char *p) {
    liste_ajouter_fin(&R->premisses, p);
}

bool regle_supprimer_premisse(Regle *R, const char *p) {
    return liste_supprimer_premiere(&R->premisses, p);
}

bool regle_premisses_vide(const Regle *R) {
    return liste_est_vide(&R->premisses);
}

void regle_fixer_conclusion(Regle *R, const char *c) {
    free(R->conclusion);
    R->conclusion = xstrdup(c);
}

const char *regle_obtenir_conclusion(const Regle *R) {
    return R->conclusion;
}

void regle_detruire(Regle *R) {
    liste_vider(&R->premisses);
    free(R->conclusion);
    R->conclusion = NULL;
}

void regle_afficher(const Regle *R) {
    printf("IF ");
    for (NoeudListe *p = R->premisses.head; p; p = p->next) {
        printf("%s", p->s);
        if (p->next) printf(" AND ");
    }
    printf(" THEN %s\n", R->conclusion ? R->conclusion : "(none)");
}
