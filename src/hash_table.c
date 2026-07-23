/*
 * hash_table.c
 * A simple hash table implementation in C
 *
 * Author: Samy Alderson
 * Date: 2026
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024

typedef struct Node {
    char key[MAX_SIZE];
    char value[MAX_SIZE];
    struct Node* next;
} Node;

typedef struct HashTable {
    Node** buckets;
    int size;
} HashTable;

HashTable* createHashTable(int size) {
    HashTable* table = malloc(sizeof(HashTable));
    table->buckets = malloc(size * sizeof(Node*));
    table->size = size;
    for (int i = 0; i < size; i++) {
        table->buckets[i] = NULL;
    }
    return table;
}

int hash(const char* key, int size) {
    int hash = 0;
    for (int i = 0; i < strlen(key); i++) {
        hash += key[i];
    }
    return hash % size;
}

void insert(HashTable* table, const char* key, const char* value) {
    int index = hash(key, table->size);
    Node* node = table->buckets[index];
    while (node != NULL) {
        if (strcmp(node->key, key) == 0) {
            strcpy(node->value, value);
            return;
        }
        node = node->next;
    }
    Node* new_node = malloc(sizeof(Node));
    strcpy(new_node->key, key);
    strcpy(new_node->value, value);
    new_node->next = table->buckets[index];
    table->buckets[index] = new_node;
}

void printHashTable(HashTable* table) {
    for (int i = 0; i < table->size; i++) {
        Node* node = table->buckets[i];
        while (node != NULL) {
            printf("%s: %s\n", node->key, node->value);
            node = node->next;
        }
    }
}

int main() {
    HashTable* table = createHashTable(MAX_SIZE);
    insert(table, "key1", "value1");
    insert(table, "key2", "value2");
    printHashTable(table);
    return 0;
}