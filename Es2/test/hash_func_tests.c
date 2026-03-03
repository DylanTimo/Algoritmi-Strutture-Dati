#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "unity.h"
#include "hash_func.h"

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

unsigned long simple_hash(const void *key) {
    return (unsigned long)(*(const int *)key) % 101; 
}

int int_compar(const void *a, const void *b) {
    return (*(const int *)a - *(const int *)b);
}

HashTable* hashTable;
int* key1, *key2;
int* value1, *value2;

void setUp(void){
    hashTable = malloc(sizeof(HashTable));
    hashTable->capacity = 10;
    hashTable->size = 0;
    hashTable->compar = int_compar;
    hashTable->hashFunc = simple_hash;
    hashTable->nodes = calloc(hashTable->capacity, sizeof(HashNode*));

    HashNode* node1 = malloc(sizeof(HashNode));
    key1 = malloc(sizeof(int));
    value1 = malloc(sizeof(int));
    *key1 = 1;
    *value1 = 100;
    node1->key = key1;
    node1->value = value1;
    node1->next = hashTable->nodes[hashTable->hashFunc(key1) % hashTable->capacity];
    hashTable->nodes[hashTable->hashFunc(key1) % hashTable->capacity] = node1;
    hashTable->size++;

    HashNode* node2 = malloc(sizeof(HashNode));
    key2 = malloc(sizeof(int));
    value2 = malloc(sizeof(int));
    *key2 = 2;
    *value2 = 200;
    node2->key = key2;
    node2->value = value2;
    node2->next = hashTable->nodes[hashTable->hashFunc(key2) % hashTable->capacity];
    hashTable->nodes[hashTable->hashFunc(key2) % hashTable->capacity] = node2;
    hashTable->size++;
}

void tearDown(void){
    for (size_t i = 0; i < hashTable->capacity; i++) {
        HashNode* curr = hashTable->nodes[i];
        while (curr) {
            HashNode* tmp = curr;
            curr = curr->next;
            free(tmp);   
        }
    }
    free(key1); free(value1);
    free(key2); free(value2);
    free(hashTable->nodes);
    free(hashTable);
}


void test_hash_table_create_null(void){
    HashTable *ht = hash_table_create(NULL, NULL);
    TEST_ASSERT_NULL(ht);
}

void test_hash_table_create_valid(void){
    HashTable *ht = hash_table_create(int_compar, simple_hash);
    TEST_ASSERT_NOT_NULL(ht);
    TEST_ASSERT_EQUAL_INT(0, hash_table_size(ht));

    free(ht->nodes);
    free(ht);
}

void test_hash_table_put(void){

    int* key3 = malloc(sizeof(int));
    *key3 = 30;
    int* value3 = malloc(sizeof(int));
    *value3 = 300;

    hash_table_put(hashTable, (void*)key3, (void*)value3);

    unsigned long index = hashTable->hashFunc(key3) % hashTable->capacity;
    HashNode* currentNode = hashTable->nodes[index];
    while (currentNode) {
        if (hashTable->compar(currentNode->key, key3) == 0) {
            TEST_ASSERT_EQUAL_INT(300, *(int*)currentNode->value);
            break;
        }
        currentNode = currentNode->next;
    }

    free(key3);
    free(value3);
}

void test_hash_table_get_null(void){
    int* value = (int*)hash_table_get(NULL, NULL);
    TEST_ASSERT_NULL(value);
}

void test_hash_table_get_not_found(void){

    int key_to_get = 3;
    int* value = (int*)hash_table_get(hashTable, (void*)&key_to_get);
    TEST_ASSERT_NULL(value);
}

void test_hash_table_get_found(void){

    int key_to_get = 1;
    int* value = (int*)hash_table_get(hashTable, (void*)&key_to_get);
    TEST_ASSERT_NOT_NULL(value);
    TEST_ASSERT_EQUAL_INT(100, *value);
}

void test_hash_table_remove_not_found(void){

    int key_to_remove = 3;
    hash_table_remove(hashTable, (void*)&key_to_remove);

    unsigned long index = hashTable->hashFunc((void*)&key_to_remove) % hashTable->capacity;
    HashNode* currentNode = hashTable->nodes[index];
    int found = 0;
    while (currentNode) {
        if (hashTable->compar(currentNode->key, (void*)&key_to_remove) == 0) {
            found = 1;
            break;
        }
        currentNode = currentNode->next;
    }
    TEST_ASSERT_EQUAL_INT(0, found);
}

void test_hash_table_remove_found(void){

    int key_to_remove = 2;
    hash_table_remove(hashTable, (void*)&key_to_remove);

    unsigned long index = hashTable->hashFunc((void*)&key_to_remove) % hashTable->capacity;
    HashNode* currentNode = hashTable->nodes[index];
    while (currentNode) {
        if (hashTable->compar(currentNode->key, (void*)&key_to_remove) == 0) {
            TEST_ASSERT_NOT_EQUAL_INT(200, *(int*)currentNode->value);
            break;
        }
        currentNode = currentNode->next;
    }
}

void test_hash_table_size_null(void){

    int size = hash_table_size(NULL);
    TEST_ASSERT_EQUAL_INT(-1, size);
}

void test_hash_table_size(void){

    int size = hash_table_size(hashTable);
    TEST_ASSERT_EQUAL_INT(2, size);
}

void test_hash_table_keyset_null(void){

    void** keys = hash_table_keyset(NULL);
    TEST_ASSERT_NULL(keys);
}

void test_hash_table_keyset(void){

    void** keys = hash_table_keyset(hashTable);
    TEST_ASSERT_NOT_NULL(keys);

    int found_key1 = 0;
    int found_key2 = 0;

    for (int i = 0; keys[i] != NULL; i++) {
        int key = *(int*)keys[i];
        if (key == 1) found_key1 = 1;
        if (key == 2) found_key2 = 1;
    }

    TEST_ASSERT_EQUAL_INT(1, found_key1);
    TEST_ASSERT_EQUAL_INT(1, found_key2);

    free(keys);
}




int main(void){
    UNITY_BEGIN();

    RUN_TEST(test_hash_table_create_null);
    RUN_TEST(test_hash_table_create_valid);

    RUN_TEST(test_hash_table_put);

    RUN_TEST(test_hash_table_get_null);
    RUN_TEST(test_hash_table_get_not_found);
    RUN_TEST(test_hash_table_get_found);

    RUN_TEST(test_hash_table_remove_not_found);
    RUN_TEST(test_hash_table_remove_found);

    RUN_TEST(test_hash_table_size_null);
    RUN_TEST(test_hash_table_size);

    RUN_TEST(test_hash_table_keyset_null);
    RUN_TEST(test_hash_table_keyset);

    return UNITY_END();
}