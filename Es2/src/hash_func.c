#include <stdlib.h>
#include "hash_func.h"

#define DEFAULT_CAPACITY 1000   


struct _HashNode {
    const void* key;
    const void* value;
    HashNode* next;
};


struct _HashTable {
    HashNode** nodes;                  
    size_t capacity;                        
    size_t size;                            
    int (*compar)(const void*, const void*);
    unsigned long (*hashFunc)(const void*);
};

void hash_table_resize(HashTable* ht) {
    if (!ht) return;

    size_t old_capacity = ht->capacity;
    HashNode** old_nodes = ht->nodes;

    // nuova capacità (raddoppio)
    size_t new_capacity = old_capacity * 2;

    // alloco il nuovo array di bucket
    HashNode** new_nodes = calloc(new_capacity, sizeof(HashNode*));
    if (!new_nodes) return; // fallimento allocazione, mantengo la vecchia tabella

    // rehash di tutti i nodi
    for (size_t i = 0; i < old_capacity; i++) {
        HashNode* curr = old_nodes[i];

        while (curr) {
            HashNode* next = curr->next; // salvo il next prima di spostare

            // nuovo indice con la nuova capacity
            unsigned long new_index = ht->hashFunc(curr->key) % new_capacity;

            // inserimento in testa nella nuova lista (chaining)
            curr->next = new_nodes[new_index];
            new_nodes[new_index] = curr;

            curr = next;
        }
    }

    // libero solo il vecchio array di bucket (NON i nodi!)
    free(old_nodes);

    // aggiorno la hash table
    ht->nodes = new_nodes;
    ht->capacity = new_capacity;
}

/**
 * @brief Creates a new hash table.
 * @param compar Comparison function for keys
 * @param hash Hash function for keys
 * @return Pointer to the created hash table
 */
HashTable* hash_table_create(int (*compar)(const void*, const void*), unsigned long (*hash)(const void*)) {
    if(compar == NULL || hash == NULL) 
        return NULL;

    HashTable* hashTable = malloc(sizeof(HashTable));
    if (!hashTable){
        free(hashTable);
        return NULL;
    }

    hashTable->capacity = DEFAULT_CAPACITY;
    hashTable->size = 0;
    hashTable->compar = compar;
    hashTable->hashFunc = hash;

    hashTable->nodes = calloc(hashTable->capacity, sizeof(HashNode*));
    if (!hashTable->nodes) {
        free(hashTable);
        return NULL;
    }

    return hashTable;
}

/**
 * @brief Update a key-value pair in the hash table or insert a new one if it doesn't exist.
 * @param hashTable Pointer to the hash table
 * @param key Key to insert
 * @param value Value associated with the key
 */
void hash_table_put(HashTable* hashTable, const void* key, const void* value) {
    if (!hashTable || !key || !value) return;

    unsigned long index = hashTable->hashFunc(key) % hashTable->capacity;
    HashNode* currentNode = hashTable->nodes[index];
    while (currentNode) {
        if (hashTable->compar(currentNode->key, key) == 0) {
            currentNode->value = value;   // Update, already existing value
            return;
        }
        currentNode = currentNode->next;
    }

    if (hashTable->size > hashTable->capacity * 3 / 4) {
        hash_table_resize(hashTable);
    }

    // Key not found, insert new node
    HashNode* node = malloc(sizeof(HashNode));
    node->key = key;
    node->value = value;
    node->next = hashTable->nodes[index];

    hashTable->nodes[index] = node;
    hashTable->size++;
}

/**
 * @brief Retrieves the value associated with a key in the hash table.
 * @param hashTable Pointer to the hash table
 * @param key Key to look up
 * @return Pointer to the value associated with the key, or NULL if not found
 */
void* hash_table_get(const HashTable* hashTable, const void* key) {
    if (!hashTable || !key) return NULL;

    unsigned long index = hashTable->hashFunc(key) % hashTable->capacity;
    HashNode* currentNode = hashTable->nodes[index];
    while (currentNode) {
        if (hashTable->compar(currentNode->key, key) == 0)
            return (void*)currentNode->value;
        currentNode = currentNode->next;
    }
    return NULL;
}

/**
 * @brief Checks if a key exists in the hash table.
 * @param hashTable Pointer to the hash table
 * @param key Key to check
 * @return 1 if the key exists, 0 otherwise
 */
int hash_table_contains_key(const HashTable* hashTable, const void* key) {
  if (!hashTable || !key)
    return -1;

  unsigned long idx = hashTable->hashFunc(key) % hashTable->capacity;
  HashNode* curr = hashTable->nodes[idx];
  while (curr) {
    if (hashTable->compar(curr->key, key) == 0)
      return 1;   
    curr = curr->next;
  }

  return 0;
}

/**
 * @brief Removes a key-value pair from the hash table.
 * @param hashTable Pointer to the hash table
 * @param key Key to remove
 */
void hash_table_remove(HashTable* hashTable, const void* key) {
    if (!hashTable || !key) return;

    unsigned long index = hashTable->hashFunc(key) % hashTable->capacity;
    HashNode* currentNode = hashTable->nodes[index];
    HashNode* previousNode = NULL;

    while (currentNode) {
        if (hashTable->compar(currentNode->key, key) == 0) {
            if (previousNode)
                previousNode->next = currentNode->next;
            else
                hashTable->nodes[index] = currentNode->next;
            free(currentNode);
            hashTable->size--;
            return;
        }
        previousNode = currentNode;
        currentNode = currentNode->next;
    }
}

/**
 * @brief Returns the number of key-value pairs in the hash table.
 * @param hashTable Pointer to the hash table
 * @return Number of key-value pairs
 */
int hash_table_size(const HashTable* hashTable) {
    return hashTable ? (int)hashTable->size : -1;
}

/**
 * @brief Returns an array of all keys in the hash table.
 * @param hashTable Pointer to the hash table
 * @return Array of pointers to keys (NULL-terminated)
 */
void** hash_table_keyset(const HashTable* hashTable) {
    if (!hashTable) return NULL;

    void** keys = malloc((hashTable->size + 1) * sizeof(void*));
    if (!keys) return NULL;

    size_t k = 0;
    for (size_t i = 0; i < hashTable->capacity; i++) {
        HashNode* curr = hashTable->nodes[i];
        while (curr) {
            keys[k++] = (void*)curr->key; // k++ after assignment?
            curr = curr->next;
        }
    }
    keys[k] = NULL; // Null-terminate the array
    return keys;
}

/**
 * @brief Frees the memory allocated for the hash table.
 * @param hashTable Pointer to the hash table to free
 */
void hash_table_free(HashTable* hashTable) {
    if (!hashTable) return;

    for (size_t i = 0; i < hashTable->capacity; i++) {
        HashNode* curr = hashTable->nodes[i];
        while (curr) {
            HashNode* tmp = curr;
            curr = curr->next;
            //free(tmp->key);
            //free(tmp->value);
            free(tmp);
        }
    }

    free(hashTable->nodes);
    free(hashTable);
}




