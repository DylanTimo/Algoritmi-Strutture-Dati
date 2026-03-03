#ifndef IbridAlg_H
#define IbridAlg_H

#include <stddef.h>
#include <stdio.h>

typedef struct _Record Record; 

/**
 * @brief Sorts records from an input file and writes them to an output file.
 * @param infile Pointer to the input file
 * @param outfile Pointer to the output file
 * @param field Field index to sort by
 * @param k Threshold for switching to quick sort
 * @return 
 */
void sort_records(FILE *infile, 
                         FILE *outfile, 
                         size_t field, 
                         size_t k);


int (*get_compar(size_t field))(const void *, const void *);

/**
 * @brief Swaps two records in an array.
 * @param base Pointer to the array containing the records
 * @param size Size of each record
 * @param index1 Index of the first record to swap
 * @param index2 Index of the second record to swap
 */
void swap_records(void *base, size_t size, size_t index1, size_t index2);

/**
 * @brief Partitions the array for quick sort.
 * @param base Pointer to the array to be partitioned
 * @param low Lower index of the partition
 * @param high Higher index of the partition
 * @param size Size of each item in the array
 * @param compar Comparison function returning negative, zero, or positive value
 * @return Index of the pivot after partitioning
 */
size_t partition(void *base, size_t low, size_t high, size_t size, int (*compar)(const void *, const void *));

/**
 * @brief Quick sort algorithm.
 * @param base Pointer to the array to be sorted
 * @param nitems Number of items in the array
 * @param size Size of each item in the array
 * @param compar Comparison function returning negative, zero, or positive value
 */
//void quick_sort(void *base, size_t low, size_t high, size_t size, int (*compar)(const void *, const void *));

/**
 * @brief Hybrid sorting algorithm combining selection sort and quick sort.
 * @param base Pointer to the array to be sorted
 * @param nitems Number of items in the array
 * @param size Size of each item in the array
 * @param k Threshold for switching to quick sort
 * @param compar Comparison function returning negative, zero, or positive value
 */
void hybridsort(void *base, size_t nitems, size_t size, size_t k, int (*compar)(const void *, const void *));




#endif // IbridAlg_H

