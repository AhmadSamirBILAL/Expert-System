#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "liste_chaine.h"
#include "hach.h"
#include "base_connaissances.h"
#include "moteur.h"

// ANSI Color Codes for terminal
#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_RESET   "\x1b[0m"

static void test_list_operations(void) {
    printf("Testing List Operations... ");
    Liste L;
    liste_init(&L);
    assert(liste_est_vide(&L));

    liste_ajouter_fin(&L, "a");
    liste_ajouter_fin(&L, "b");
    liste_ajouter_fin(&L, "c");
    assert(!liste_est_vide(&L));
    assert(L.size == 3);

    assert(liste_contient(&L, "b"));
    assert(!liste_contient(&L, "z"));

    bool deleted = liste_supprimer_premiere(&L, "b");
    assert(deleted);
    assert(L.size == 2);
    assert(!liste_contient(&L, "b"));
    assert(liste_contient(&L, "a"));
    assert(liste_contient(&L, "c"));

    liste_vider(&L);
    assert(liste_est_vide(&L));
    printf(ANSI_COLOR_GREEN "PASSED\n" ANSI_COLOR_RESET);
}

static void test_hash_table(void) {
    printf("Testing Hash Table Index... ");
    TableIndex ht;
    hash_table_init(&ht);

    hash_table_insert(&ht, "fever");
    hash_table_insert(&ht, "cough");

    assert(hash_table_contains(&ht, "fever"));
    assert(hash_table_contains(&ht, "cough"));
    assert(!hash_table_contains(&ht, "flu"));

    hash_table_remove(&ht, "fever");
    assert(!hash_table_contains(&ht, "fever"));
    assert(hash_table_contains(&ht, "cough"));

    hash_table_clear(&ht);
    assert(!hash_table_contains(&ht, "cough"));
    printf(ANSI_COLOR_GREEN "PASSED\n" ANSI_COLOR_RESET);
}

static void test_dependency_graph_and_cascading(void) {
    printf("Testing Dependency Graph & Cascading Deletions... ");
    GrapheDependances gd;
    dependances_init(&gd);

    Regle r;
    regle_creer(&r);
    regle_ajouter_premisse(&r, "a");
    regle_ajouter_premisse(&r, "b");
    regle_fixer_conclusion(&r, "c");

    dependances_ajouter(&gd, "c", &r);
    assert(gd.head != NULL);
    assert(strcmp(gd.head->fait, "c") == 0);
    assert(gd.head->nb_premisses == 2);

    // Setup fact list & hash table
    BaseFaits BF;
    liste_init(&BF);
    liste_ajouter_fin(&BF, "a");
    liste_ajouter_fin(&BF, "b");
    liste_ajouter_fin(&BF, "c");

    TableIndex ht;
    hash_table_init(&ht);
    hash_table_insert(&ht, "a");
    hash_table_insert(&ht, "b");
    hash_table_insert(&ht, "c");

    // Deleting "a" should cascade delete "c" since c depends on a
    dependances_supprimer_fait(&gd, "a", &BF, &ht);
    assert(!liste_contient(&BF, "a"));
    assert(!liste_contient(&BF, "c")); // cascaded
    assert(liste_contient(&BF, "b"));

    regle_detruire(&r);
    liste_vider(&BF);
    dependances_vider(&gd);
    printf(ANSI_COLOR_GREEN "PASSED\n" ANSI_COLOR_RESET);
}

static void test_inference_engine(void) {
    printf("Testing Inference Engine Forward Chaining... ");
    BaseConnaissances BC;
    bc_init(&BC);

    // R0: IF a & b => c
    Regle r0;
    regle_creer(&r0);
    regle_ajouter_premisse(&r0, "a");
    regle_ajouter_premisse(&r0, "b");
    regle_fixer_conclusion(&r0, "c");
    bc_ajouter_regle_en_queue(&BC, &r0);
    regle_detruire(&r0);

    // R1: IF a & c => d
    Regle r1;
    regle_creer(&r1);
    regle_ajouter_premisse(&r1, "a");
    regle_ajouter_premisse(&r1, "c");
    regle_fixer_conclusion(&r1, "d");
    bc_ajouter_regle_en_queue(&BC, &r1);
    regle_detruire(&r1);

    // Init Base Facts = {a, b}
    BaseFaits BF;
    liste_init(&BF);
    liste_ajouter_fin(&BF, "a");
    liste_ajouter_fin(&BF, "b");

    TableIndex ht;
    hash_table_init(&ht);
    hash_table_insert(&ht, "a");
    hash_table_insert(&ht, "b");

    GrapheDependances gd;
    dependances_init(&gd);

    // Run inference
    lancer_inference(&BC, &BF, &ht, &gd);

    // Assertions
    assert(liste_contient(&BF, "c"));
    assert(liste_contient(&BF, "d"));
    assert(BF.size == 4);

    bc_vider(&BC);
    liste_vider(&BF);
    dependances_vider(&gd);
    printf(ANSI_COLOR_GREEN "PASSED\n" ANSI_COLOR_RESET);
}

int main(void) {
    printf("===========================================\n");
    printf("       LO21 EXPERT SYSTEM UNIT TESTS       \n");
    printf("===========================================\n");

    test_list_operations();
    test_hash_table();
    test_dependency_graph_and_cascading();
    test_inference_engine();

    printf("===========================================\n");
    printf(ANSI_COLOR_GREEN "ALL BACKEND TESTS PASSED SUCCESSFULLY!\n" ANSI_COLOR_RESET);
    printf("===========================================\n");
    return 0;
}
