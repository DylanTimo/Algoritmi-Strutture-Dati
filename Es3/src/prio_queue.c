#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "prio_queue.h"
#include "hash_func.h"

#define DEFAULT_CAPACITY 16

struct PriorityQueue{
    void **tasks;
    int size;
    int capacity;
    HashTable *map;

    int (*compar)(const void*, const void*);
};

typedef struct {
    int index;
}PQIndex;



static int get_parent(int i) {
    return (i - 1) / 3;
}

static int get_child(int i, int k) {
    return 3 * i + k;
}

/**
 * @brief Swaps two elements in the priority queue and updates their indices in the hash table.
 * @param pq Pointer to the priority queue
 * @param i Index of the first element
 * @param j Index of the second element
 */
static void swap(PriorityQueue *pq, int i, int j) {

    void *ei = pq->tasks[i];
    void *ej = pq->tasks[j];

    PQIndex *idx_i = hash_table_get(pq->map, ei);
    PQIndex *idx_j = hash_table_get(pq->map, ej);

    // swap array
    pq->tasks[i] = ej;
    pq->tasks[j] = ei;

    // update indices
    idx_i->index = j;
    idx_j->index = i;
}

/**
 * @brief Restores the heap property by moving the element at index i up the heap.
 * @param pq Pointer to the priority queue
 * @param i Index of the element to move up
 */
static void heapify_up(PriorityQueue *pq, int i) {
    assert(pq->size > 0);
    assert(i >= 0 && i < pq->size);

    while (i > 0) {
        int parent = get_parent(i);
        if (pq->compar(pq->tasks[i], pq->tasks[parent]) <= 0) // If parent is greater, break
            break;
        swap(pq, i, parent);
        i = parent;
    }
}

/**
 * @brief Restores the heap property by moving the element at index i down the heap.
 * @param pq Pointer to the priority queue
 * @param i Index of the element to move down
 */
static void heapify_down(PriorityQueue *pq, int i) {
    assert(pq->size > 0);
    assert(i >= 0 && i < pq->size);

    while (1) {
        int best = i;

        for (int k = 1; k <= 3; k++) {
            int child = get_child(i, k);
            if (child < pq->size &&
                pq->compar(pq->tasks[child], pq->tasks[best]) > 0) { // If child is greater, save index
                best = child;
            }
        }

        if (best == i) // If same values, its already the minimum
            break;

        swap(pq, i, best);
        i = best;
    }
}

/**
 * @brief Creates a new priority queue.
 * @param f1 Comparison function for elements
 * @param f2 Hash function for elements
 * @return Pointer to the created priority queue
 */
PriorityQueue* priority_queue_create(
    int (*f1)(const void*, const void*),
    unsigned long (*f2)(const void*)) {

    if (!f1 || !f2) return NULL;

    PriorityQueue *pq = malloc(sizeof(PriorityQueue));
    if(!pq) return NULL;  
    
    pq->capacity = DEFAULT_CAPACITY;
    pq->size = 0;
    pq->tasks = malloc(sizeof(void*) * (long unsigned int)pq->capacity);
    pq->compar = f1;

    pq->map = hash_table_create(f1, f2);

    if(!pq->tasks || !pq->map){
      if(pq->tasks)
        free(pq->tasks);
      if(pq->map)
        hash_table_free(pq->map);  
      free(pq);
      return NULL;
    }

    return pq;
}

/**
 * @brief Push an element into the priority queue.
 * @param pq Pointer to the priority queue
 * @param elem Element to insert
 * @return 1 on success, 0 on failure
 */
int priority_queue_push(PriorityQueue *pq, void *elem) {
    if (!pq || !elem) return -1;

     if (priority_queue_contains(pq, elem)) 
        return 0;
    
    // Resize if needed
    if (pq->size == pq->capacity) {
        pq->capacity *= 2;
        void **tmp = realloc(pq->tasks, (long unsigned int)pq->capacity * sizeof(void*));
        if (!tmp) return -1;
        pq->tasks = tmp;
      }

    pq->tasks[pq->size] = elem; 
    
    PQIndex *idx = malloc(sizeof(PQIndex));
    if(!idx)
      return -1;
    
    idx->index = pq->size;
    hash_table_put(pq->map, elem, idx);
    pq->size++; 
    heapify_up(pq, pq->size - 1); 

    return 1;
}

/**
 * @brief Checks if an element exists in the priority queue.
 * @param pq Pointer to the priority queue
 * @param elem Element to check
 * @return 1 if the element exists, 0 otherwise
 */
int priority_queue_contains(const PriorityQueue *pq, const void *elem) {
    if (!pq || !elem) return 0;

    return hash_table_contains_key(pq->map, elem);
}

/**
 * @brief Returns the top element of the priority queue without removing it.
 * @param pq Pointer to the priority queue
 * @return Pointer to the top element, or NULL if the queue is empty
 */
void* priority_queue_top(const PriorityQueue *pq) {
    if (!pq || pq->size == 0) return NULL;
    return pq->tasks[0];
}

/**
 * @brief Removes the top element from the priority queue.
 * @param pq Pointer to the priority queue
 */
void priority_queue_pop(PriorityQueue *pq) {
    if (!pq || pq->size == 0) return;

    void *top = pq->tasks[0];
    PQIndex *top_idx = hash_table_get(pq->map, top);
    if(top_idx) free(top_idx);
    hash_table_remove(pq->map, top);

    size_t last_Idx = (size_t)pq->size - 1;
    

    if (last_Idx > 0) { 
        pq->tasks[0] = pq->tasks[last_Idx];

        PQIndex *moved_idx = hash_table_get(pq->map, pq->tasks[0]);
        if(moved_idx) moved_idx->index = 0;

        pq->size--;
        heapify_down(pq, 0);
    }else
      pq->size--;
}

/**
 * @brief Removes a specific element from the priority queue.
 * @param pq Pointer to the priority queue
 * @param elem Element to remove
 * @return 1 on success, 0 if the element was not found
 */
int priority_queue_remove(PriorityQueue *pq, const void *elem) {
    if (!pq || !elem) return 0; 

    PQIndex *idx = hash_table_get(pq->map, elem);
    if (!idx) return 0;

    // Get the index of the element to remove and remove it from the hash table
    int i = idx->index;
    
    free(idx);
    hash_table_remove(pq->map, elem);

    // Removed last element if only one left
    if(i == pq->size - 1){
      pq->size--;
      return 1;
    }
    

    // Move the last element to the position of the removed element and heapify   
    size_t last_idx = (size_t)pq->size - 1; 
    void *moved = pq->tasks[last_idx];
    pq->tasks[i] = moved;

    PQIndex *moved_idx = hash_table_get(pq->map, moved);
    if(moved_idx) 
      moved_idx->index = i;

    pq->size--;

    heapify_down(pq, i);
    heapify_up(pq, i);
        
    return 1;
}

/**
 * @brief Returns the number of elements in the priority queue.
 * @param pq Pointer to the priority queue
 * @return Number of elements, 0 if empty
 */
int priority_queue_size(const PriorityQueue *pq) {
    if (!pq) return 0;
    return pq->size;
}

/**
 * @brief Frees the memory allocated for the priority queue and its associated hash table.
 * @param pq Pointer to the priority queue to free
 */
void priority_queue_free(PriorityQueue *pq) {
    if (!pq) return;

    for(int i = 0; i < pq->size; i++) {
        PQIndex *idx = hash_table_get(pq->map, pq->tasks[i]);
        if(idx)
          free(idx);
    }
    
    hash_table_free(pq->map);
    free(pq->tasks);
    free(pq);
}