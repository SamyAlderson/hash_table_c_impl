#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Hash table implementation
struct hash_table {
    unsigned int size;
    unsigned int capacity;
    char **keys;
    char **values;
};

// Initialize hash table
struct hash_table *hash_table_init(unsigned int capacity) {
    struct hash_table *ht = malloc(sizeof(struct hash_table));
    if (!ht) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    ht->size = 0;
    ht->capacity = capacity;
    ht->keys = malloc(capacity * sizeof(char *));
    if (!ht->keys) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    ht->values = malloc(capacity * sizeof(char *));
    if (!ht->values) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    return ht;
}

// Hash function (simple modulo)
unsigned int hash_function(const char *key, unsigned int capacity) {
    unsigned int hash = 0;
    while (*key) {
        hash = (hash + *key) % capacity;
        key++;
    }
    return hash;
}

// Insert key-value pair into hash table
int hash_table_insert(struct hash_table *ht, const char *key, const char *value) {
    unsigned int index = hash_function(key, ht->capacity);
    if (ht->size >= ht->capacity) {
        fprintf(stderr, "Hash table is full. Rehashing...\n");
        // Simple rehashing by doubling capacity (not optimal but simple)
        ht->capacity *= 2;
        ht->keys = realloc(ht->keys, ht->capacity * sizeof(char *));
        if (!ht->keys) {
            fprintf(stderr, "Memory reallocation failed\n");
            exit(EXIT_FAILURE);
        }
        ht->values = realloc(ht->values, ht->capacity * sizeof(char *));
        if (!ht->values) {
            fprintf(stderr, "Memory reallocation failed\n");
            exit(EXIT_FAILURE);
        }
    }

    for (unsigned int i = index; ht->keys[i]; i = (i + 1) % ht->capacity) {
        if (strcmp(ht->keys[i], key) == 0) {
            // Key already exists, update value
            free(ht->values[i]);
            ht->values[i] = strdup(value);
            return 0;
        }
    }

    // Key not found, insert new pair
    ht->keys[index] = strdup(key);
    ht->values[index] = strdup(value);
    ht->size++;
    return 0;
}

// Lookup key in hash table
char *hash_table_lookup(struct hash_table *ht, const char *key) {
    unsigned int index = hash_function(key, ht->capacity);
    for (unsigned int i = index; ht->keys[i]; i = (i + 1) % ht->capacity) {
        if (strcmp(ht->keys[i], key) == 0) {
            return ht->values[i];
        }
    }
    return NULL;
}

// Delete key-value pair from hash table
int hash_table_delete(struct hash_table *ht, const char *key) {
    unsigned int index = hash_function(key, ht->capacity);
    for (unsigned int i = index; ht->keys[i]; i = (i + 1) % ht->capacity) {
        if (strcmp(ht->keys[i], key) == 0) {
            free(ht->keys[i]);
            free(ht->values[i]);
            ht->keys[i] = NULL;
            ht->values[i] = NULL;
            for (unsigned int j = i; ht->keys[j]; j = (j + 1) % ht->capacity) {
                if (ht->keys[j] != NULL) {
                    ht->keys[i] = ht->keys[j];
                    ht->values[i] = ht->values[j];
                    ht->keys[j] = NULL;
                    ht->values[j] = NULL;
                    i = j;
                    break;
                }
            }
            ht->size--;
            return 0;
        }
    }
    return -1;
}

// Free hash table resources
void hash_table_free(struct hash_table *ht) {
    for (unsigned int i = 0; i < ht->capacity; i++) {
        if (ht->keys[i]) {
            free(ht->keys[i]);
        }
        if (ht->values[i]) {
            free(ht->values[i]);
        }
    }
    free(ht->keys);
    free(ht->values);
    free(ht);
}