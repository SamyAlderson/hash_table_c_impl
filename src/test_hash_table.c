#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hash_table.h"

void test_insert_and_lookup(void) {
    // Create a new hash table with size 10
    HashTable *ht = hash_table_new(10);

    // Insert some elements
    int keys[] = {1, 2, 3, 4, 5};
    int values[] = {10, 20, 30, 40, 50};
    for (int i = 0; i < 5; i++) {
        hash_table_insert(ht, keys[i], values[i]);
    }

    // Lookup some elements
    for (int i = 0; i < 5; i++) {
        int result = hash_table_lookup(ht, keys[i]);
        if (result != values[i]) {
            printf("Lookup failed for key %d\n", keys[i]);
            exit(1);
        }
    }

    // Clean up
    hash_table_free(ht);
}

void test_delete_and_lookup(void) {
    // Create a new hash table with size 10
    HashTable *ht = hash_table_new(10);

    // Insert some elements
    int keys[] = {1, 2, 3, 4, 5};
    int values[] = {10, 20, 30, 40, 50};
    for (int i = 0; i < 5; i++) {
        hash_table_insert(ht, keys[i], values[i]);
    }

    // Delete some elements
    for (int i = 2; i < 5; i++) {
        hash_table_delete(ht, keys[i]);
    }

    // Lookup some elements
    for (int i = 0; i < 5; i++) {
        int result = hash_table_lookup(ht, keys[i]);
        if (result != (i < 2 ? values[i] : -1)) {
            printf("Lookup failed for key %d\n", keys[i]);
            exit(1);
        }
    }

    // Clean up
    hash_table_free(ht);
}

int main(void) {
    test_insert_and_lookup();
    test_delete_and_lookup();

    return 0;
}
```

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hash_table.h"

int test_hash_function(int key) {
    // Simple hash function for demonstration purposes
    return key % 10;
}

int main(void) {
    HashTable *ht = hash_table_new(10);

    int keys[] = {1, 2, 3, 4, 5};
    int values[] = {10, 20, 30, 40, 50};
    for (int i = 0; i < 5; i++) {
        hash_table_insert(ht, keys[i], values[i]);
    }

    for (int i = 0; i < 5; i++) {
        int result = hash_table_lookup(ht, keys[i]);
        if (result != values[i]) {
            printf("Lookup failed for key %d\n", keys[i]);
            exit(1);
        }
    }

    hash_table_free(ht);

    return 0;
}
```

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hash_table.h"

int test_hash_function(char *key) {
    // Simple hash function for demonstration purposes
    int hash = 0;
    for (int i = 0; key[i]; i++) {
        hash += key[i];
    }
    return hash % 10;
}

int main(void) {
    HashTable *ht = hash_table_new(10);

    char keys[][10] = {"apple", "banana", "cherry", "date", "elderberry"};
    int values[] = {10, 20, 30, 40, 50};
    for (int i = 0; i < 5; i++) {
        hash_table_insert(ht, keys[i], values[i]);
    }

    for (int i = 0; i < 5; i++) {
        int result = hash_table_lookup(ht, keys[i]);
        if (result != values[i]) {
            printf("Lookup failed for key %s\n", keys[i]);
            exit(1);
        }
    }

    hash_table_free(ht);

    return 0;
}