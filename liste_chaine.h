#ifndef LIST_H
#define LIST_H

#include <stdbool.h>
#include <stddef.h>

/**
 * @brief Represents a single node in a linked list of strings.
 */
typedef struct NoeudListe {
    char *s;                       ///< String value of the node
    struct NoeudListe *next;       ///< Pointer to the next node in the list
} NoeudListe;

/**
 * @brief Represents a linked list of strings.
 */
typedef struct {
    NoeudListe *head;              ///< Pointer to the first element
    NoeudListe *tail;              ///< Pointer to the last element
    size_t size;                   ///< Number of elements in the list
} Liste;

void liste_init(Liste *L);
bool liste_est_vide(const Liste *L);

void liste_ajouter_fin(Liste *L, const char *s);
bool liste_contient(const Liste *L, const char *s);
bool liste_supprimer_premiere(Liste *L, const char *s);

void liste_vider(Liste *L);

void liste_afficher(const Liste *L, const char *prefix);

#endif
