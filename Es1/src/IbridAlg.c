#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include "IbridAlg.h"
#include "func.h"

#define OUTPUT_FILE "sorted_output.bin"

struct _Record {
    uint64_t id;        // 64-bit unsigned integer (little-endian)
    float field1;       // 32-bit float (IEEE 754, little-endian)
    int64_t field2;     // 64-bit signed integer (little-endian)
    char field3[17];    // Stringa di 16 caratteri, terminata da '\0'
};


static int compare_id(const void *a, const void *b) {
    const Record *rec_a = (const Record *)a;
    const Record *rec_b = (const Record *)b;
    return (rec_a->id > rec_b->id) - (rec_a->id < rec_b->id);
}

static int compare_field1(const void *a, const void *b) {
    const Record *rec_a = (const Record *)a;
    const Record *rec_b = (const Record *)b;
    return (rec_a->field1 > rec_b->field1) - (rec_a->field1 < rec_b->field1);
}

static int compare_field2(const void *a, const void *b) {
    const Record *rec_a = (const Record *)a;
    const Record *rec_b = (const Record *)b;
    if(rec_a->field2 < rec_b->field2) return -1;
    if(rec_a->field2 > rec_b->field2) return 1;
    return 0;
}

static int compare_field3(const void *a, const void *b) {
    const Record *rec_a = (const Record *)a;
    const Record *rec_b = (const Record *)b;
    return strncmp(rec_a->field3, rec_b->field3, 16);
}

/**
 * @brief Returns the appropriate comparison function based on the field index.
 * @param field Field index to sort by
 * @return Pointer to the comparison function
 */
int (*get_compar(size_t field))(const void *, const void *) {
    switch(field) {
        case 1:
            return compare_id;
        case 2:
            return compare_field1;
        case 3:
            return compare_field2;
        case 4:
            return compare_field3;
        default:
            return NULL;
    }
}

/**
 * @brief Swaps two records in an generic array given their indices.
 * @param base Pointer to the array containing the records
 * @param size Size of each record
 * @param index1 Index of the first record to swap
 * @param index2 Index of the second record to swap
 */
void swap_records(void *base, size_t size, size_t index1, size_t index2) {
    if (index1 == index2) return;

    char *temp = (char *)malloc(size);
    if (temp == NULL) {
        return; 
    }

    memcpy(temp, (char *)base + index1 * size, size);
    memcpy((char *)base + index1 * size, (char *)base + index2 * size, size);
    memcpy((char *)base + index2 * size, temp, size);

    free(temp);

}

/**
 * @brief Sorts records from an input file and writes them to an output file.
 * @param infile Pointer to the input file
 * @param outfile Pointer to the output file
 * @param field Field index to sort by
 * @param k Threshold for switching to quick sort
 */
 void sort_records(FILE *infile, FILE *outfile, size_t field, size_t k) {

    assert(infile != NULL && outfile != NULL && (field > 0 && field < 5));

    size_t recordCount;
    Record *records;

    if(load_records_from_file(infile, &records, &recordCount) != 0) {
     //   free(records);
        return;
    }

    hybridsort(records, recordCount, sizeof(Record), k, get_compar(field));

    if(save_records_to_file(outfile, records, recordCount) != 0) {
        free(records);
        return;
    }

    print_records(records, recordCount);
    free(records);

}

/**
 * @brief Finds the median of three elements and arranges them.
 * @param base Pointer to the array
 * @param low Lower index
 * @param high Higher index
 * @param size Size of each item in the array
 * @param compar Comparison function returning negative, zero, or positive value
 * @return Index of the median element
 */
size_t median_of_three(void *base, size_t low, size_t high, size_t size, int (*compar)(const void *, const void *)) {
    
    size_t mid = low + (high - low) / 2;

    void *a = (char *)base + low  * size;
    void *b = (char *)base + mid  * size;
    void *c = (char *)base + high * size;

    if (compar(a, b) > 0) swap_records(base, size, low, mid);
    if (compar(a, c) > 0) swap_records(base, size, low, high);
    if (compar(b, c) > 0) swap_records(base, size, mid, high);

    return mid;
}


/**
 * @brief Partitions the array for quick sort.
 * @param base Pointer to the array to be partitioned
 * @param low Lower index of the partition
 * @param high Higher index of the partition
 * @param size Size of each item in the array
 * @param compar Comparison function returning negative, zero, or positive value
 * @return Index of the pivot after partitioning
 */
size_t partition(void *base, size_t low, size_t high, size_t size, int (*compar)(const void *, const void *)) {
    
    size_t pivot_idx = median_of_three(base, low, high, size, compar);
    swap_records(base, size, low, pivot_idx);
  
    void *pivot = (char *)base + low * size;
    size_t i = low + 1;
    size_t j = high; 

    while (1) {
        while (i <= high && compar((char *)base + i * size, pivot) < 0)
            i++;

        while (j > low && compar((char *)base + j * size, pivot) > 0)
            j--;

        if (i >= j)
          break;

        swap_records(base, size, i, j);
        i++;
        j--;
    }

    swap_records(base, size, low, j);
    return j;
}



void hybrid_sort_rec(void *base, size_t low, size_t high, size_t size, size_t k, size_t n0,
                 int (*compar)(const void *, const void *)) {

    if (low >= high || !base || !compar)
        return;

    size_t n = high - low + 1;

    // If partition small enough,  Selection Sort
    if (n <= k && n < n0) {
        for (size_t i = low; i < high; i++) {
            size_t min = i;
            for (size_t j = i + 1; j <= high; j++) {
                if (compar((char *)base + j * size,
                           (char *)base + min * size) < 0) {
                    min = j;
                }
            }
            swap_records(base, size, i, min);
        }
        return;
    }

    // Altrimenti QuickSort normale
    size_t p = partition(base, low, high, size, compar);

    if (p > 0)  // evita underflow
        hybrid_sort_rec(base, low, p - 1, size, k, n0, compar);
    hybrid_sort_rec(base, p + 1, high, size, k, n0, compar);
}

void hybridsort(void *base, size_t nitems, size_t size, size_t k,
                         int (*compar)(const void *, const void *)) {

    if (!base || !compar || nitems < 2)
        return;

    hybrid_sort_rec(base, 0, nitems - 1, size, k, nitems, compar);
}