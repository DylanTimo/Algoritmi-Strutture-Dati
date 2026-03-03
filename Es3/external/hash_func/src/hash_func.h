#ifndef HASH_FUNC_H
#define HASH_FUNC_H

typedef struct _HashTable HashTable;
typedef struct _HashNode HashNode;

/**
 * @brief Creates a new hash table.
 * @param compar Comparison function for keys
 * @param hash Hash function for keys
 * @return Pointer to the created hash table
 */
HashTable* hash_table_create(int (*compar)(const void*, const void*), unsigned long (*hash)(const void*));

/**
 * @brief Inserts a key-value pair into the hash table.
 * @param hashTable Pointer to the hash table
 * @param key Key to insert
 * @param value Value associated with the key
 */
void hash_table_put(HashTable* hashTable, const void* key, const void* value);

/**
 * @brief Retrieves the value associated with a key in the hash table.
 * @param hashTable Pointer to the hash table
 * @param key Key to look up
 * @return Pointer to the value associated with the key, or NULL if not found
 */
void* hash_table_get(const HashTable* hashTable, const void* key);

/**
 * @brief Checks if a key exists in the hash table.
 * @param hashTable Pointer to the hash table
 * @param key Key to check
 * @return 0 if the key exists, -1 otherwise
 */
int hash_table_contains_key(const HashTable* hashTable, const void* key);

/**
 * @brief Removes a key-value pair from the hash table.
 * @param hashTable Pointer to the hash table
 * @param key Key to remove
 */
void hash_table_remove(HashTable* hashTable, const void* key);

/**
 * @brief Returns the number of key-value pairs in the hash table.
 * @param hashTable Pointer to the hash table
 * @return Number of key-value pairs
 */
int hash_table_size(const HashTable* hashTable);

/**
 * @brief Returns an array of all keys in the hash table.
 * @param hashTable Pointer to the hash table
 * @return Array of pointers to keys (NULL-terminated)
 */
void** hash_table_keyset(const HashTable* hashTable);

/**
 * @brief Frees the memory allocated for the hash table.
 * @param hashTable Pointer to the hash table to free
 */
void hash_table_free(HashTable* hashTable);

#endif