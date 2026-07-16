#ifndef HASH_H
#define HASH_H

#include <stdbool.h>

#define HASH_SIZE 1000  // Size of the hash table map array

/**
 * @brief Node representation inside a single hash bucket.
 */
typedef struct HashNode {
    char *proposition;           ///< The fact proposition string
    struct HashNode *next;       ///< Link to next node in case of collisions
} HashNode;

/**
 * @brief Hash table lookup cache index representation.
 */
typedef struct {
    HashNode *table[HASH_SIZE];  ///< Array of bucket nodes list pointers
} TableIndex;

void hash_table_init(TableIndex *ht);
void hash_table_insert(TableIndex *ht, const char *proposition);
bool hash_table_contains(TableIndex *ht, const char *proposition);
void hash_table_clear(TableIndex *ht);
bool hash_table_remove(TableIndex *ht, const char *proposition);

#endif