# Makefile for hash_table_c_impl project

CFLAGS = -Wall -Wextra -pedantic -O2
LDFLAGS = -lm

TARGET = hash_table

SRC = src/hash_table.c src/test_hash_table.c

# Rule to build the target executable
$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $(TARGET) $(SRC)

# Rule to clean up
clean:
	rm -f $(TARGET)

# Rule to run unit tests
test: $(TARGET)
	./$(TARGET) -t

# Rule to run hash table with test inputs
test_hash_table: $(TARGET)
	./$(TARGET) -h

# Default rule
all: $(TARGET)

# Rule to show help message
help:
	@echo "Makefile for hash_table_c_impl project"
	@echo "Usage: make [target]"
	@echo "  all    Build the target executable"
	@echo "  clean  Clean up the target executable"
	@echo "  test   Run unit tests"
	@echo "  test_hash_table  Run hash table with test inputs"
	@echo "  help   Show this help message"

# Default target
.PHONY: all clean test test_hash_table help
```

```c
// src/hash_table.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define TABLE_SIZE 10

// Structure to represent a hash table entry
typedef struct entry {
    char* key;
    char* value;
    struct entry* next;
} entry_t;

// Structure to represent a hash table
typedef struct hash_table {
    entry_t** table;
} hash_table_t;

// Function to create a new entry
entry_t* new_entry(char* key, char* value) {
    entry_t* entry = malloc(sizeof(entry_t));
    entry->key = strdup(key);
    entry->value = strdup(value);
    entry->next = NULL;
    return entry;
}

// Function to create a new hash table
hash_table_t* new_hash_table() {
    hash_table_t* table = malloc(sizeof(hash_table_t));
    table->table = calloc(TABLE_SIZE, sizeof(entry_t*));
    return table;
}

// Function to hash a key
unsigned int hash_function(char* key) {
    unsigned int hash = 0;
    for (int i = 0; i < strlen(key); i++) {
        hash += key[i];
    }
    return hash % TABLE_SIZE;
}

// Function to insert a key-value pair into the hash table
void insert(hash_table_t* table, char* key, char* value) {
    unsigned int index = hash_function(key);
    entry_t* entry = new_entry(key, value);
    entry_t* current = table->table[index];
    if (current == NULL) {
        table->table[index] = entry;
    } else {
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = entry;
    }
}

// Function to retrieve the value associated with a key
char* lookup(hash_table_t* table, char* key) {
    unsigned int index = hash_function(key);
    entry_t* current = table->table[index];
    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {
            return current->value;
        }
        current = current->next;
    }
    return NULL;
}

// Function to remove a key-value pair from the hash table
void remove(hash_table_t* table, char* key) {
    unsigned int index = hash_function(key);
    entry_t* current = table->table[index];
    entry_t* previous = NULL;
    while (current != NULL && strcmp(current->key, key) != 0) {
        previous = current;
        current = current->next;
    }
    if (current == NULL) {
        return;
    }
    if (previous == NULL) {
        table->table[index] = current->next;
    } else {
        previous->next = current->next;
    }
    free(current->key);
    free(current->value);
    free(current);
}

// Function to print the contents of the hash table
void print(hash_table_t* table) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        entry_t* current = table->table[i];
        printf("Bucket %d:\n", i);
        while (current != NULL) {
            printf("  Key: %s, Value: %s\n", current->key, current->value);
            current = current->next;
        }
    }
}

// Function to free the memory allocated for the hash table
void free_hash_table(hash_table_t* table) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        entry_t* current = table->table[i];
        while (current != NULL) {
            entry_t* next = current->next;
            free(current->key);
            free(current->value);
            free(current);
            current = next;
        }
    }
    free(table->table);
    free(table);
}