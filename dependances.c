#include "moteur.h"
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

void dependances_init(GrapheDependances *gd) {
    gd->head = NULL;
}

void dependances_ajouter(GrapheDependances *gd, const char *fait, const Regle *R) {
    Dependance *d = (Dependance *)xmalloc(sizeof(Dependance));
    d->fait = xstrdup(fait);

    // Count premises
    size_t count = 0;
    for (NoeudListe *p = R->premisses.head; p; p = p->next) count++;

    d->premisses_utilisees = (char **)xmalloc(count * sizeof(char *));
    d->nb_premisses = count;

    size_t i = 0;
    for (NoeudListe *p = R->premisses.head; p; p = p->next, i++) {
        d->premisses_utilisees[i] = xstrdup(p->s);
    }

    d->next = gd->head;
    gd->head = d;
}

// Recursive helper to remove a fact and all other facts derived from it
static void supprimer_fait_et_dependances(GrapheDependances *gd, const char *fait, BaseFaits *BF, TableIndex *ht) {
    // 1. Remove the fact itself
    liste_supprimer_premiere(BF, fait);
    hash_table_remove(ht, fait);

    // 2. Find all facts which directly depend on this deleted fact
    Dependance *curr = gd->head;
    while (curr) {
        int depends_on_deleted = 0;

        for (size_t i = 0; i < curr->nb_premisses; i++) {
            if (strcmp(curr->premisses_utilisees[i], fait) == 0) {
                depends_on_deleted = 1;
                break;
            }
        }

        // If the fact depends on the deleted one, recursively remove it too
        if (depends_on_deleted) {
            char *fact_to_delete = curr->fait;
            curr = curr->next; // Advance iterator before deletion

            supprimer_fait_et_dependances(gd, fact_to_delete, BF, ht);
        } else {
            curr = curr->next;
        }
    }
}

void dependances_supprimer_fait(GrapheDependances *gd, const char *fait, BaseFaits *BF, TableIndex *ht) {
    if (!liste_contient(BF, fait)) {
        printf("Fact '%s' not present.\n", fait);
        return;
    }

    printf("Removing '%s' and all other facts depending on it...\n", fait);
    supprimer_fait_et_dependances(gd, fait, BF, ht);
}

void dependances_vider(GrapheDependances *gd) {
    Dependance *curr = gd->head;
    while (curr) {
        Dependance *next = curr->next;
        free(curr->fait);
        for (size_t i = 0; i < curr->nb_premisses; i++) {
            free(curr->premisses_utilisees[i]);
        }
        free(curr->premisses_utilisees);
        free(curr);
        curr = next;
    }
    gd->head = NULL;
}

void dependances_afficher(const GrapheDependances *gd) {
    printf("\n=== Dependency Graph ===\n");
    if (gd->head == NULL) {
        printf("(empty - no deductions have been made yet)\n");
        return;
    }

    int count = 0;
    for (Dependance *d = gd->head; d; d = d->next) {
        printf("%d) %s <= ", ++count, d->fait);
        for (size_t i = 0; i < d->nb_premisses; i++) {
            printf("%s", d->premisses_utilisees[i]);
            if (i < d->nb_premisses - 1) printf(" & ");
        }
        printf("\n");
    }
    printf("=========================\n");
}