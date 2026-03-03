#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "hash_func.h"

/**
 * @brief Compare function for strings
 * @param a Generic type
 * @param b Generic type
 * @return 0 if equals, negative if less, postive if greater
 */
int string_compare(const void* a, const void* b) {
    return strcmp((const char*)a, (const char*)b);
}

/**
 * @brief Hash function 
 * @param s Generic type to hash
 * @return Hash value from s
 */
unsigned long string_hash(const void* s) {
    const char* str = (const char*)s;
    unsigned long hash = 5381;
    int c;

    while ((c = *str++))
        hash = ((hash << 5) + hash) + (unsigned long)c;

    return hash;
}

/**
 * @brief Normalize words to lowercase and removes punctuation
 * @param s String to normalize
 */
void normalize(char* s) {
    size_t i = 0, j = 0;
    size_t len = strlen(s);

    // Removes initial "" or ''
    while (i < len && ispunct((unsigned char)s[i]))
        i++;

    for (; i < len; i++) {
        char c = s[i];

        // Letter
        if (isalpha(c)) {
            s[j++] = (char)tolower(c);
        }
        // Only if - is inside
        else if (c == '-' && j > 0 && i + 1 < len && isalpha((unsigned char)s[i + 1])) {
            s[j++] = (char)c;
        }
        // everything else removed
    }

    // Removes - if is outside
    if (j > 0 && s[j - 1] == '-')
        j--;

    s[j] = '\0';
}

/**
 * @brief Fill hashTable with words from a .txt File and stores its occurence
 * @param fp Pointer to the file
 * @param ht Pointer to the hashtable to be filled
 * @param min_len Minimum length of a word
 */
void txt_to_hash_table(FILE* fp, HashTable* ht, int min_len){
char line[1024];

while (fgets(line, sizeof(line), fp)) {

    
  for (int i = 0; line[i]; i++) {
    if (isalpha((unsigned char)line[i])) {
        line[i] = (char)tolower((unsigned char)line[i]);
    } else {
        line[i] = ' ';
    }
}

  
    char* tok = strtok(line, " ");
    while (tok) {
        if ((int)strlen(tok) >= min_len) {
            int* count = hash_table_get(ht, tok);
            if (count) (*count)++;
            else {
                char* word = malloc(strlen(tok) + 1);
                strcpy(word, tok);
                int* value = malloc(sizeof(int));
                *value = 1;
                hash_table_put(ht, word, value);
            }
        }
        tok = strtok(NULL, " ");
    }
}
}

/**
 * @brief Finds the most frequent word by its value
 * @param ht Pointer to the hashtable to be filled
 * @return Most frequent word if found, NULL otherwise
 */
char* most_frequent_word(HashTable* ht){
    char** keys = (char**)hash_table_keyset(ht);
    char* best_word = NULL;
    int max_count = 0;

    for (int i = 0; keys[i] != NULL; i++) {
        int* count = hash_table_get(ht, keys[i]); //printf("\n key: %s -", keys[i]); fflush(stdout);
        if (*count > max_count) {
            max_count = *count;
            best_word = keys[i];
        }
    }

    free(keys);

    return best_word;
}

void value_key_free(HashTable *ht){
    void** keys = hash_table_keyset(ht);
    int size = hash_table_size(ht);

    for (int i = 0; i < size ; i++) {
        void* key = keys[i];
        int* value = hash_table_get(ht, key);

        hash_table_remove(ht, key);

        free(key);
        free(value);
    }

        free(keys);
}



int main(int argc, char** argv) {
    if (argc < 3) {
        fprintf(stderr, "Uso: %s <file.txt> <lunghezza_minima>\n", argv[1]);
        return 1;
    }

    int min_len = atoi(argv[2]);
    FILE* fp = fopen(argv[1], "r");
    if (!fp) {
        perror("Errore apertura file");
        return 1;
    }

    HashTable* ht = hash_table_create(string_compare, string_hash);
    txt_to_hash_table(fp, ht, min_len);
    
    fclose(fp);

    char* best_word = most_frequent_word(ht);
    if(best_word)
        printf("\nThe most frequent word in %s is: '%s'\n", argv[1], best_word);
    else
        printf("\nNot Found");

    value_key_free(ht);
    hash_table_free(ht);

  return 0;
}