#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct HashTable {
    int size;
    int count;
    char** keys;
    char** values;
} HashTable;

HashTable* createHashTable() {
    HashTable* table = malloc(sizeof(HashTable));
    table->size = MAX_SIZE;
    table->count = 0;
    table->keys = malloc(MAX_SIZE * sizeof(char*));
    table->values = malloc(MAX_SIZE * sizeof(char*));
    return table;
}

void hashTableInsert(HashTable* table, char* key, char* value) {
    int index = hashFunction(key) % table->size;
    if (table->keys[index] == NULL) {
        table->keys[index] = strdup(key);
        table->values[index] = strdup(value);
        table->count++;
    }
}

int hashFunction(char* key) {
    int hash = 0;
    for (int i = 0; i < strlen(key); i++) {
        hash += key[i];
    }
    return hash;
}

int main() {
    HashTable* table = createHashTable();
    hashTableInsert(table, "key1", "value1");
    hashTableInsert(table, "key2", "value2");
    return 0;
}