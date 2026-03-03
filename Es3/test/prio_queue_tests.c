#include <stdlib.h>

#include "unity.h"
#include "hash_func.h"
#include "../src/prio_queue.h"

struct Task{
    int ID;
    int Start;
    int Length;
    int Priority;
};

static int task_compare(const void *a, const void *b) {
    Task *taskA = (Task *)a;
    Task *taskB = (Task *)b;
    return taskA->Priority - taskB->Priority;
}

static unsigned long simple_hash(const void *a) {
    return (unsigned long)(*(int*)a);
}

void setUp(void) {}
void tearDown(void) {}

static void test_priority_queue_create_null(void) {
    PriorityQueue *pq_null = priority_queue_create(NULL, NULL);
    TEST_ASSERT_NULL(pq_null);
}

static void test_priority_queue_create_valid(void) {
    PriorityQueue *pq_valid = priority_queue_create(task_compare, simple_hash);
    TEST_ASSERT_NOT_NULL(pq_valid);
    TEST_ASSERT_EQUAL_INT(0, priority_queue_size(pq_valid));
    priority_queue_free(pq_valid);
}

static void test_priority_queue_push_null(void) {
    int result = priority_queue_push(NULL, NULL);
    TEST_ASSERT_EQUAL_INT(-1, result);
}

static void test_priority_queue_push_valid(void) {
    PriorityQueue *pq = priority_queue_create(task_compare, simple_hash);
    Task *task1 = malloc(sizeof(Task));
    task1->ID = 1;
    task1->Priority = 10;

    int result = priority_queue_push(pq, task1);
    TEST_ASSERT_EQUAL_INT(1, result);
    TEST_ASSERT_EQUAL_INT(1, priority_queue_size(pq));

    priority_queue_free(pq);
    free(task1);
}

static void test_priority_queue_contains_null(void) {
    int result = priority_queue_contains(NULL, NULL);
    TEST_ASSERT_EQUAL_INT(0, result);
}

static void test_priority_queue_contains_not_found(void) {
    PriorityQueue *pq = priority_queue_create(task_compare, simple_hash);
    Task *task1 = malloc(sizeof(Task));
    task1->ID = 1;
    task1->Priority = 10;

    priority_queue_push(pq, task1);

    Task *task2 = malloc(sizeof(Task));
    task2->ID = 2;
    task2->Priority = 20;

    int result = priority_queue_contains(pq, task2);
    TEST_ASSERT_EQUAL_INT(0, result);

    priority_queue_free(pq);
    free(task1);
    free(task2);
}

static void test_priority_queue_contains_found(void) {
    PriorityQueue *pq = priority_queue_create(task_compare, simple_hash);
    Task *task1 = malloc(sizeof(Task));
    task1->ID = 1;
    task1->Priority = 10;

    priority_queue_push(pq, task1);

    int result = priority_queue_contains(pq, task1);
    TEST_ASSERT_EQUAL_INT(1, result);

    priority_queue_free(pq);
    free(task1);
}

static void test_priority_queue_top_null(void) {
    void *top = priority_queue_top(NULL);
    TEST_ASSERT_NULL(top);
}

static void test_priority_queue_top_empty(void) {
    PriorityQueue *pq = priority_queue_create(task_compare, simple_hash);
    void *top = priority_queue_top(pq);
    TEST_ASSERT_NULL(top);
    priority_queue_free(pq);
}

static void test_priority_queue_top_valid(void) {
    PriorityQueue *pq = priority_queue_create(task_compare, simple_hash);
    Task *task1 = malloc(sizeof(Task));
    task1->ID = 1;
    task1->Priority = 10;

    Task *task2 = malloc(sizeof(Task));
    task2->ID = 2;
    task2->Priority = 5;

    priority_queue_push(pq, task1);
    priority_queue_push(pq, task2);

    Task *top = (Task *)priority_queue_top(pq);
    TEST_ASSERT_NOT_NULL(top);
    TEST_ASSERT_EQUAL_INT(1, top->ID);

    priority_queue_free(pq);
    free(task1);
    free(task2);
}

static void test_priority_queue_size_null(void) {
    int size = priority_queue_size(NULL);
    TEST_ASSERT_EQUAL_INT(0, size);
}

static void test_priority_queue_size_valid(void) {
    PriorityQueue *pq = priority_queue_create(task_compare, simple_hash);
    Task *task1 = malloc(sizeof(Task));
    task1->ID = 1;
    task1->Priority = 10;

    Task *task2 = malloc(sizeof(Task));
    task2->ID = 2;
    task2->Priority = 5;

    priority_queue_push(pq, task1);
    priority_queue_push(pq, task2);

    int size = priority_queue_size(pq);
    TEST_ASSERT_EQUAL_INT(2, size);

    priority_queue_free(pq);
    free(task1);
    free(task2);
}

static void test_priority_queue_free_null(void) {
    priority_queue_free(NULL);
}

static void test_priority_queue_free_valid(void) {
    PriorityQueue *pq = priority_queue_create(task_compare, simple_hash);
    Task *task1 = malloc(sizeof(Task));
    task1->ID = 1;
    task1->Priority = 10;

    priority_queue_push(pq, task1);

    priority_queue_free(pq);
    free(task1);
}

int main(void) {
    UNITY_BEGIN();
    
    RUN_TEST(test_priority_queue_create_null);
    RUN_TEST(test_priority_queue_create_valid);

    RUN_TEST(test_priority_queue_push_null);
    RUN_TEST(test_priority_queue_push_valid);

    RUN_TEST(test_priority_queue_contains_null);
    RUN_TEST(test_priority_queue_contains_not_found);
    RUN_TEST(test_priority_queue_contains_found);

    RUN_TEST(test_priority_queue_top_null);
    RUN_TEST(test_priority_queue_top_empty);
    RUN_TEST(test_priority_queue_top_valid);

    RUN_TEST(test_priority_queue_size_null);
    RUN_TEST(test_priority_queue_size_valid);

    RUN_TEST(test_priority_queue_free_null);
    RUN_TEST(test_priority_queue_free_valid);

    return UNITY_END();
}
