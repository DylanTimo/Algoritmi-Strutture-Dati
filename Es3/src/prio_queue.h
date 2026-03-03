#ifndef PRIO_QUEUE_H
#define PRIO_QUEYE_H

typedef struct PriorityQueue PriorityQueue;
typedef struct Task Task;

/**
 * @brief Creates a new priority queue.
 * @param f1 Comparison function for elements
 * @param f2 Hash function for elements
 * @return Pointer to the created priority queue
 */
PriorityQueue* priority_queue_create(int (*f1)(const void*,const void*), unsigned long (*f2)(const void*));

/**
 * @brief Push an element into the priority queue.
 * @param pq Pointer to the priority queue
 * @param elem Element to insert
 * @return 1 on success, 0 on failure
 */
int priority_queue_push(PriorityQueue*, void*);

/**
 * @brief Checks if an element exists in the priority queue.
 * @param pq Pointer to the priority queue
 * @param elem Element to check
 * @return 1 if the element exists, 0 otherwise
 */
int priority_queue_contains(const PriorityQueue*, const void*);

/**
 * @brief Returns the top element of the priority queue without removing it.
 * @param pq Pointer to the priority queue
 * @return Pointer to the top element, or NULL if the queue is empty
 */
void* priority_queue_top(const PriorityQueue*);

/**
 * @brief Removes the top element from the priority queue.
 * @param pq Pointer to the priority queue
 */
void priority_queue_pop(PriorityQueue*);

/**
 * @brief Removes a specific element from the priority queue.
 * @param pq Pointer to the priority queue
 * @param elem Element to remove
 * @return 1 on success, 0 if the element was not found
 */
int priority_queue_remove(PriorityQueue*, const void*);

/**
 * @brief Returns the number of elements in the priority queue.
 * @param pq Pointer to the priority queue
 * @return Number of elements, 0 if empty
 */
int priority_queue_size(const PriorityQueue*);

/**
 * @brief Frees the memory allocated for the priority queue and its associated hash table.
 * @param pq Pointer to the priority queue to free
 */
void priority_queue_free(PriorityQueue*);

//void check_pq_invariant(PriorityQueue *pq, const char *where);

#endif