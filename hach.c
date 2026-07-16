#include "hach.h"
#include <stdlib.h>
#include <string.h>

// Simple djb2-like string hashing function
size_t hash_function(const char *str) {
    size_t hash = 0;
    while (*str) {
        hash = (hash * 31) + (unsigned char)(*str++);
    }
    return hash % HASH_SIZE;
}

void hash_table_init(TableIndex *ht) {
    for (size_t i = 0; i < HASH_SIZE; i++) {
        ht->table[i] = NULL;
    }
}

// Inserts a fact proposition into the lookup cache index
void hash_table_insert(TableIndex *ht, const char *proposition) {
    size_t index = hash_function(proposition);
    HashNode *new_node = malloc(sizeof(HashNode));
    new_node->proposition = strdup(proposition);
    new_node->next = ht->table[index];
    ht->table[index] = new_node;
}

// Checks if a fact is present in the hash lookup cache index
bool hash_table_contains(TableIndex *ht, const char *proposition) {
    size_t index = hash_function(proposition);
    HashNode *current = ht->table[index];
    while (current) {
        if (strcmp(current->proposition, proposition) == 0) {
            return true;
        }
        current = current->next;
    }
    return false;
}

void hash_table_clear(TableIndex *ht) {
    for (size_t i = 0; i < HASH_SIZE; i++) {
        HashNode *current = ht->table[i];
        while (current) {
            HashNode *next = current->next;
            free(current->proposition);
            free(current);
            current = next;
        }
        ht->table[i] = NULL;
    }
}

// Removes a single fact from the lookup table
bool hash_table_remove(TableIndex *ht, const char *proposition) {
    size_t index = hash_function(proposition);
    HashNode *prev = NULL;
    HashNode *current = ht->table[index];

    while (current) {
        if (strcmp(current->proposition, proposition) == 0) {
            if (prev) {
                prev->next = current->next;
            } else {
                ht->table[index] = current->next;
            }
            free(current->proposition);
            free(current);
            return true;
        }
        prev = current;
        current = current->next;
    }
    return false;
}