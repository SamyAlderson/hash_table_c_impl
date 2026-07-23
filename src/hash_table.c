// Include necessary header files
#include <stdio.h>
#include <stdlib.h>

// Function to create a new hash table
hash_table* create_hash_table(int size) {
    hash_table* table = malloc(sizeof(hash_table));
    table->size = size;
    table->buckets = malloc(size * sizeof(bucket*));
    for (int i = 0; i < size; i++) {
        table->buckets[i] = NULL;
    }
    return table;
}

// Function to insert a key-value pair into the hash table
void insert_hash_table(hash_table* table, char* key, int value) {
    int index = hash_function(key, table->size);
    bucket* bucket = table->buckets[index];
    if (bucket == NULL) {
        bucket = malloc(sizeof(bucket));
        table->buckets[index] = bucket;
    }
    while (bucket->next != NULL) {
        bucket = bucket->next;
    }
    bucket->key = key;
    bucket->value = value;
    bucket->next = NULL;
}
