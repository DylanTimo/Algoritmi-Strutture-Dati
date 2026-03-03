#include <string.h>
#include <stdlib.h>

#include "unity.h"
#include "hash_func.h"
#include "graph.h"
#include "bfs.h"

struct graph {
    int labelled;
    int directed;

    HashTable* map;
    int num_nodes;
    int num_edges;

    int (*compare)(const void*, const void*);
    unsigned long (*hash)(const void*);
};

int compare_string(const void *a, const void *b)
{
    return strcmp((const char *)a, (const char *)b);
}

unsigned long hash_string(const void *key)
{
    const unsigned char *str = key;
    unsigned long hash = 5381;
    unsigned long c;
    while ((c = *str++))
        hash = ((hash << 5) + hash) + c;
    return hash;
}

void setUp(void) {}
void tearDown(void) {}

void test_graph_create_null(void) {
    Graph gr = graph_create(1, 1, NULL, NULL);
    TEST_ASSERT_NULL(gr);
}

void test_graph_create_valid(void){
    Graph gr = graph_create(1, 0, compare_string, hash_string);
    TEST_ASSERT_NOT_NULL(gr);
    graph_free(gr);
}

void test_graph_is_directed_null(void){
    int directed = graph_is_directed(NULL);
    TEST_ASSERT_EQUAL_INT(0, directed);
}

void test_graph_is_directed_valid(void){
    Graph gr_directed = graph_create(0, 1, compare_string, hash_string);
    Graph gr_undirected = graph_create(0, 0, compare_string, hash_string);

    int directed = graph_is_directed(gr_directed);
    int unDirected = graph_is_directed(gr_undirected);

    TEST_ASSERT_EQUAL_INT(1, directed);
    TEST_ASSERT_EQUAL_INT(0, unDirected);

    graph_free(gr_directed);
    graph_free(gr_undirected);
}

void test_graph_is_labelled_null(void){
    int labelled = graph_is_labelled(NULL);
    TEST_ASSERT_EQUAL_INT(0, labelled);
}

void test_graph_is_labelled_valid(void){
    Graph gr_labelled = graph_create(1, 0, compare_string, hash_string);
    Graph gr_unLabelled = graph_create(0, 0, compare_string, hash_string);

    int labelled = graph_is_labelled(gr_labelled);
    int unLabelled = graph_is_labelled(gr_unLabelled);

    TEST_ASSERT_EQUAL_INT(1, labelled);
    TEST_ASSERT_EQUAL_INT(0, unLabelled);

    graph_free(gr_labelled);
    graph_free(gr_unLabelled);
}

void test_graph_add_node_null_graph(void){
    int res = graph_add_node(NULL, "Node1");
    TEST_ASSERT_EQUAL_INT(0, res);
}

void test_graph_add_node_null(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    int res = graph_add_node(gr, NULL);
    TEST_ASSERT_EQUAL_INT(0, res);
    graph_free(gr);
}

void test_graph_add_node_valid(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    int res = graph_add_node(gr, n1);
    TEST_ASSERT_EQUAL_INT(1, res);
    graph_free(gr);
    free(n1);
}

void test_graph_add_node_duplicate(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    graph_add_node(gr, n1);
    int res = graph_add_node(gr, n1);
    TEST_ASSERT_EQUAL_INT(0, res);
    graph_free(gr);
    free(n1);
}

void test_graph_add_node_multiple(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    char *n3 = strdup("Node3");
    int res1 = graph_add_node(gr, n1);
    int res2 = graph_add_node(gr, n2);
    int res3 = graph_add_node(gr, n3);

    TEST_ASSERT_EQUAL_INT(1, res1);
    TEST_ASSERT_EQUAL_INT(1, res2);
    TEST_ASSERT_EQUAL_INT(1, res3);

    graph_free(gr);
    free(n1);
    free(n2);
    free(n3);
}

void test_graph_contains_node_null_graph(void){
    int res = graph_contains_node(NULL, "Node1");
    TEST_ASSERT_EQUAL_INT(0, res);
}

void test_graph_contains_node_null_node(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    int res = graph_contains_node(gr, NULL);
    TEST_ASSERT_EQUAL_INT(0, res);
    graph_free(gr);
}

void test_graph_contains_node_not_present(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    graph_add_node(gr, n1);
    int res = graph_contains_node(gr, "Node2");
    TEST_ASSERT_EQUAL_INT(0, res);
    graph_free(gr);
    free(n1);
}

void test_graph_contains_node_present(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    graph_add_node(gr, n1);
    int res = graph_contains_node(gr, "Node1");
    TEST_ASSERT_EQUAL_INT(1, res);
    graph_free(gr);
    free(n1);
}

void test_graph_contains_node_multiple(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    char *n3 = strdup("Node3");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);
    graph_add_node(gr, n3);

    int res1 = graph_contains_node(gr, "Node1");
    int res2 = graph_contains_node(gr, "Node2");
    int res3 = graph_contains_node(gr, "Node3");
    int res4 = graph_contains_node(gr, "Node4");

    TEST_ASSERT_EQUAL_INT(1, res1);
    TEST_ASSERT_EQUAL_INT(1, res2);
    TEST_ASSERT_EQUAL_INT(1, res3);
    TEST_ASSERT_EQUAL_INT(0, res4);

    graph_free(gr);
    free(n1);
    free(n2);
    free(n3);
}

void test_graph_remove_node_null_graph(void){
    int res = graph_remove_node(NULL, "Node1");
    TEST_ASSERT_EQUAL_INT(0, res);
}

void test_graph_remove_node_null_node(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    int res = graph_remove_node(gr, NULL);
    TEST_ASSERT_EQUAL_INT(0, res);
    graph_free(gr);
}

void test_graph_remove_node_not_present(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    graph_add_node(gr, n1);
    int res = graph_remove_node(gr, "Node2");
    TEST_ASSERT_EQUAL_INT(0, res);
    graph_free(gr);
    free(n1);
}

void test_graph_remove_node_present(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    graph_add_node(gr, n1);
    int res = graph_remove_node(gr, n1);
    TEST_ASSERT_EQUAL_INT(1, res);
    graph_free(gr);
    free(n1);
}

void test_graph_remove_node_multiple(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    char *n3 = strdup("Node3");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);
    graph_add_node(gr, n3);

    int res1 = graph_remove_node(gr, n2);
    int res2 = graph_remove_node(gr, "Node4");
    int res3 = graph_remove_node(gr, n1);

    TEST_ASSERT_EQUAL_INT(1, res1);
    TEST_ASSERT_EQUAL_INT(0, res2);
    TEST_ASSERT_EQUAL_INT(1, res3);

    graph_free(gr);
    free(n1);
    free(n2);
    free(n3);
}

void test_graph_remove_node_with_edges(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);
    graph_add_edge(gr, n1, n2, NULL);

    int res = graph_remove_node(gr, n1);
    TEST_ASSERT_EQUAL_INT(1, res);

    int contains = graph_contains_node(gr, "Node1");
    TEST_ASSERT_EQUAL_INT(0, contains);

    contains = graph_contains_node(gr, "Node2");
    TEST_ASSERT_EQUAL_INT(1, contains);

    graph_free(gr);
    free(n1);
    free(n2);
}

void test_graph_remove_node_all_edges_removed(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);
    graph_add_edge(gr, n1, n2, NULL);

    graph_remove_node(gr, n1);

    int contains_edge = graph_contains_edge(gr, "Node1", "Node2");
    TEST_ASSERT_EQUAL_INT(0, contains_edge);

    graph_free(gr);
    free(n1);
    free(n2);
}

void test_graph_num_nodes_null(void){
    int num = graph_num_nodes(NULL);
    TEST_ASSERT_EQUAL_INT(0, num);
}

void test_graph_num_nodes_valid(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    char *n3 = strdup("Node3");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);
    graph_add_node(gr, n3);

    int num = graph_num_nodes(gr);
    TEST_ASSERT_EQUAL_INT(3, num);

    graph_free(gr);
    free(n1);
    free(n2);
    free(n3);
}

void test_graph_num_nodes_empty(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);

    int num = graph_num_nodes(gr);
    TEST_ASSERT_EQUAL_INT(0, num);

    graph_free(gr);
}

void test_graph_num_nodes_after_removals(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    char *n3 = strdup("Node3");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);
    graph_add_node(gr, n3);

    graph_remove_node(gr, n2);

    int num = graph_num_nodes(gr);
    TEST_ASSERT_EQUAL_INT(2, num);

    graph_free(gr);
    free(n1);
    free(n2);
    free(n3);
}

void test_graph_num_nodes_after_multiple_removals(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    char *n3 = strdup("Node3");
    char *n4 = strdup("Node4");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);
    graph_add_node(gr, n3);
    graph_add_node(gr, n4);

    graph_remove_node(gr, n1);
    graph_remove_node(gr, n3);

    int num = graph_num_nodes(gr);
    TEST_ASSERT_EQUAL_INT(2, num);

    graph_free(gr);
    free(n1);
    free(n2);
    free(n3);
    free(n4);
}

void test_graph_get_nodes_null(void){
    void** nodes = graph_get_nodes(NULL);
    TEST_ASSERT_NULL(nodes);
}

void test_graph_get_nodes_empty(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);

    void** nodes = graph_get_nodes(gr);
    TEST_ASSERT_NOT_NULL(nodes);
    TEST_ASSERT_NULL(nodes[0]);

    free(nodes);
    graph_free(gr);
}

void test_graph_get_nodes_valid(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    char *n3 = strdup("Node3");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);
    graph_add_node(gr, n3);

    void** nodes = graph_get_nodes(gr);
    TEST_ASSERT_NOT_NULL(nodes);

    int found1 = 0, found2 = 0, found3 = 0;
    for(int i = 0; nodes[i] != NULL; i++){
        if(strcmp((const char*)nodes[i], "Node1") == 0)
            found1 = 1;
        else if(strcmp((const char*)nodes[i], "Node2") == 0)
            found2 = 1;
        else if(strcmp((const char*)nodes[i], "Node3") == 0)
            found3 = 1;
    }

    TEST_ASSERT_EQUAL_INT(1, found1);
    TEST_ASSERT_EQUAL_INT(1, found2);
    TEST_ASSERT_EQUAL_INT(1, found3);

    free(nodes);
    graph_free(gr);
    free(n1);
    free(n2);
    free(n3);
}

void test_graph_get_nodes_after_removals(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    char *n3 = strdup("Node3");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);
    graph_add_node(gr, n3);

    graph_remove_node(gr, n2);

    void** nodes = graph_get_nodes(gr);
    TEST_ASSERT_NOT_NULL(nodes);

    int found1 = 0, found2 = 0, found3 = 0;
    for(int i = 0; nodes[i] != NULL; i++){
        if(strcmp((const char*)nodes[i], "Node1") == 0)
            found1 = 1;
        else if(strcmp((const char*)nodes[i], "Node2") == 0)
            found2 = 1;
        else if(strcmp((const char*)nodes[i], "Node3") == 0)
            found3 = 1;
    }

    TEST_ASSERT_EQUAL_INT(1, found1);
    TEST_ASSERT_EQUAL_INT(0, found2);
    TEST_ASSERT_EQUAL_INT(1, found3);

    free(nodes);
    graph_free(gr);
    free(n1);
    free(n2);
    free(n3);
}

void test_graph_add_edge_null_graph(void){
    int res = graph_add_edge(NULL, "Node1", "Node2", NULL);
    TEST_ASSERT_EQUAL_INT(0, res);
}

void test_graph_add_edge_null_nodes(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    int res1 = graph_add_edge(gr, NULL, "Node2", NULL);
    int res2 = graph_add_edge(gr, "Node1", NULL, NULL);
    TEST_ASSERT_EQUAL_INT(0, res1);
    TEST_ASSERT_EQUAL_INT(0, res2);
    graph_free(gr);
}

void test_graph_add_edge_nodes_not_present(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    int res = graph_add_edge(gr, "Node1", "Node2", NULL);
    TEST_ASSERT_EQUAL_INT(0, res);
    graph_free(gr);
}

void test_graph_add_edge_valid(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);

    int res = graph_add_edge(gr, n1, n2, NULL);
    TEST_ASSERT_EQUAL_INT(1, res);

    graph_free(gr);
    free(n1);
    free(n2);
}

void test_graph_add_edge_duplicate(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);
    graph_add_edge(gr, n1, n2, NULL);

    int res = graph_add_edge(gr, n1, n2, NULL);
    TEST_ASSERT_EQUAL_INT(0, res);

    graph_free(gr);
    free(n1);
    free(n2);
}

void test_graph_add_edge_multiple(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    char *n3 = strdup("Node3");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);
    graph_add_node(gr, n3);

    int res1 = graph_add_edge(gr, n1, n2, NULL);
    int res2 = graph_add_edge(gr, n2, n3, NULL);
    int res3 = graph_add_edge(gr, n1, n3, NULL);

    TEST_ASSERT_EQUAL_INT(1, res1);
    TEST_ASSERT_EQUAL_INT(1, res2);
    TEST_ASSERT_EQUAL_INT(1, res3);

    graph_free(gr);
    free(n1);
    free(n2);
    free(n3);
}

void test_graph_add_edge_with_labels(void){
    Graph gr = graph_create(1, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    char *l1 = strdup("EdgeLabel");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);

    int res = graph_add_edge(gr, n1, n2, l1);
    TEST_ASSERT_EQUAL_INT(1, res);

    graph_free(gr);
    free(n1);
    free(n2);
    free(l1);
}

void test_graph_add_edge_directed(void){
    Graph gr = graph_create(0, 1, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);

    int res = graph_add_edge(gr, n1, n2, NULL);
    TEST_ASSERT_EQUAL_INT(1, res);

    graph_free(gr);
    free(n1);
    free(n2);
}

void test_graph_add_edge_undirected(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);

    int res = graph_add_edge(gr, n1, n2, NULL);
    TEST_ASSERT_EQUAL_INT(1, res);

    graph_free(gr);
    free(n1);
    free(n2);
}

void test_graph_add_edge_labelled_missing_label(void){
    Graph gr = graph_create(1, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);

    int res = graph_add_edge(gr, n1, n2, NULL);
    TEST_ASSERT_EQUAL_INT(0, res);

    graph_free(gr);
    free(n1);
    free(n2);
}

void test_graph_add_edge_unlabelled_with_label(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);

    int res = graph_add_edge(gr, n1, n2, "EdgeLabel");
    TEST_ASSERT_EQUAL_INT(1, res);

    graph_free(gr);
    free(n1);
    free(n2);
}

void test_graph_add_edge_self_loop_undirected(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    graph_add_node(gr, n1);

    int res = graph_add_edge(gr, n1, n1, NULL);
    TEST_ASSERT_EQUAL_INT(0, res);

    graph_free(gr);
    free(n1);
}

void test_graph_add_edge_self_loop_directed(void){
    Graph gr = graph_create(0, 1, compare_string, hash_string);
    char *n1 = strdup("Node1");
    graph_add_node(gr, n1);

    int res = graph_add_edge(gr, n1, n1, NULL);
    TEST_ASSERT_EQUAL_INT(1, res);

    graph_free(gr);
    free(n1);
}

void test_graph_add_edge_undirected_duplicate_reverse(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);

    graph_add_edge(gr, n1, n2, NULL);
    int res = graph_add_edge(gr, n2, n1, NULL);
    TEST_ASSERT_EQUAL_INT(0, res);

    graph_free(gr);
    free(n1);
    free(n2);
}

void test_graph_add_edge_directed_reverse(void){
    Graph gr = graph_create(0, 1, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);

    graph_add_edge(gr, n1, n2, NULL);
    int res = graph_add_edge(gr, n2, n1, NULL);
    TEST_ASSERT_EQUAL_INT(1, res);

    graph_free(gr);
    free(n1);
    free(n2);
}

void test_graph_contains_edge_null_graph(void){
    int res = graph_contains_edge(NULL, "Node1", "Node2");
    TEST_ASSERT_EQUAL_INT(0, res);
}

void test_graph_contains_edge_null_nodes(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    int res1 = graph_contains_edge(gr, NULL, "Node2");
    int res2 = graph_contains_edge(gr, "Node1", NULL);
    TEST_ASSERT_EQUAL_INT(0, res1);
    TEST_ASSERT_EQUAL_INT(0, res2);
    graph_free(gr);
}

void test_graph_contains_edge_nodes_not_present(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    int res = graph_contains_edge(gr, "Node1", "Node2");
    TEST_ASSERT_EQUAL_INT(0, res);
    graph_free(gr);
}

void test_graph_contains_edge_edge_not_present(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);

    int res = graph_contains_edge(gr, "Node1", "Node2");
    TEST_ASSERT_EQUAL_INT(0, res);

    graph_free(gr);
    free(n1);
    free(n2);
}

void test_graph_contains_edge_edge_present(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);
    graph_add_edge(gr, n1, n2, NULL);

    int res = graph_contains_edge(gr, "Node1", "Node2");
    TEST_ASSERT_EQUAL_INT(1, res);

    graph_free(gr);
    free(n1);
    free(n2);
}

void test_graph_contains_edge_undirected_reverse(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);
    graph_add_edge(gr, n1, n2, NULL);

    int res = graph_contains_edge(gr, "Node2", "Node1");
    TEST_ASSERT_EQUAL_INT(1, res);

    graph_free(gr);
    free(n1);
    free(n2);
}

void test_graph_contains_edge_directed_reverse(void){
    Graph gr = graph_create(0, 1, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);
    graph_add_edge(gr, n1, n2, NULL);

    int res = graph_contains_edge(gr, "Node2", "Node1");
    TEST_ASSERT_EQUAL_INT(0, res);

    graph_free(gr);
    free(n1);
    free(n2);
}

void test_graph_contains_edge_multiple(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    char *n3 = strdup("Node3");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);
    graph_add_node(gr, n3);
    graph_add_edge(gr, n1, n2, NULL);
    graph_add_edge(gr, n2, n3, NULL);

    int res1 = graph_contains_edge(gr, "Node1", "Node2");
    int res2 = graph_contains_edge(gr, "Node2", "Node3");
    int res3 = graph_contains_edge(gr, "Node1", "Node3");

    TEST_ASSERT_EQUAL_INT(1, res1);
    TEST_ASSERT_EQUAL_INT(1, res2);
    TEST_ASSERT_EQUAL_INT(0, res3);

    graph_free(gr);
    free(n1);
    free(n2);
    free(n3);
}

void test_graph_remove_edge_null_graph(void){
    int res = graph_remove_edge(NULL, "Node1", "Node2");
    TEST_ASSERT_EQUAL_INT(0, res);
}

void test_graph_remove_edge_null_nodes(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    int res1 = graph_remove_edge(gr, NULL, "Node2");
    int res2 = graph_remove_edge(gr, "Node1", NULL);
    TEST_ASSERT_EQUAL_INT(0, res1);
    TEST_ASSERT_EQUAL_INT(0, res2);
    graph_free(gr);
}

void test_graph_remove_edge_nodes_not_present(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    int res = graph_remove_edge(gr, "Node1", "Node2");
    TEST_ASSERT_EQUAL_INT(0, res);
    graph_free(gr);
}

void test_graph_remove_edge_edge_not_present(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);

    int res = graph_remove_edge(gr, n1, n2);
    TEST_ASSERT_EQUAL_INT(0, res);

    graph_free(gr);
    free(n1);
    free(n2);
}

void test_graph_remove_edge_edge_present(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);
    graph_add_edge(gr, n1, n2, NULL);

    int res = graph_remove_edge(gr, n1, n2);
    TEST_ASSERT_EQUAL_INT(1, res);

    graph_free(gr);
    free(n1);
    free(n2);
}

void test_graph_remove_edge_undirected_reverse(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);
    graph_add_edge(gr, n1, n2, NULL);

    int res = graph_remove_edge(gr, n2, n1);
    TEST_ASSERT_EQUAL_INT(1, res);

    graph_free(gr);
    free(n1);
    free(n2);
}

void test_graph_remove_edge_directed_reverse(void){
    Graph gr = graph_create(0, 1, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);
    graph_add_edge(gr, n1, n2, NULL);

    int res = graph_remove_edge(gr, n2, n1);
    TEST_ASSERT_EQUAL_INT(0, res);

    graph_free(gr);
    free(n1);
    free(n2);
}

void test_graph_num_edges_null(void){
    int num = graph_num_edges(NULL);
    TEST_ASSERT_EQUAL_INT(0, num);
}

void test_graph_num_edges_empty(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);

    int num = graph_num_edges(gr);
    TEST_ASSERT_EQUAL_INT(0, num);

    graph_free(gr);
}

void test_graph_num_edges_valid(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    char *n3 = strdup("Node3");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);
    graph_add_node(gr, n3);
    graph_add_edge(gr, n1, n2, NULL);
    graph_add_edge(gr, n2, n3, NULL);

    int num = graph_num_edges(gr);
    TEST_ASSERT_EQUAL_INT(2, num);

    graph_free(gr);
    free(n1);
    free(n2);
    free(n3);
}

void test_graph_num_edges_after_removal(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);
    graph_add_edge(gr, n1, n2, NULL);

    graph_remove_edge(gr, n1, n2);

    int contains_edge = graph_contains_edge(gr, "Node1", "Node2");
    TEST_ASSERT_EQUAL_INT(0, contains_edge);

    graph_free(gr);
    free(n1);
    free(n2);
}

void test_graph_get_edges_null(void){
    Edge** edges = graph_get_edges(NULL);
    TEST_ASSERT_NULL(edges);
}

void test_graph_get_edges_empty(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);

    Edge** edges = graph_get_edges(gr);
    TEST_ASSERT_NOT_NULL(edges);
    TEST_ASSERT_NULL(edges[0]);

    for (int i = 0; edges[i]; i++)
        free(edges[i]);
    free(edges);

    graph_free(gr);
}

void test_graph_get_edges_valid(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    char *n3 = strdup("Node3");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);
    graph_add_node(gr, n3);
    graph_add_edge(gr, n1, n2, NULL);
    graph_add_edge(gr, n2, n3, NULL);

    Edge** edges = graph_get_edges(gr);
    TEST_ASSERT_NOT_NULL(edges);

    int found1 = 0, found2 = 0;
    for(int i = 0; edges[i] != NULL; i++){
        if(compare_string(edges[i]->source, "Node1") == 0 &&
           compare_string(edges[i]->dest, "Node2") == 0)
            found1 = 1;
        else if(compare_string(edges[i]->source, "Node2") == 0 &&
                compare_string(edges[i]->dest, "Node3") == 0)
            found2 = 1;
    }

    TEST_ASSERT_EQUAL_INT(1, found1);
    TEST_ASSERT_EQUAL_INT(1, found2);

    for (int i = 0; edges[i]; i++)
        free(edges[i]);
    free(edges);
    graph_free(gr);
    free(n1);
    free(n2);
    free(n3);
}

void test_graph_get_edges_after_removal(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);
    graph_add_edge(gr, n1, n2, NULL);

    graph_remove_edge(gr, n1, n2);

    Edge** edges = graph_get_edges(gr);
    TEST_ASSERT_NOT_NULL(edges);
    TEST_ASSERT_NULL(edges[0]);

    for (int i = 0; edges[i]; i++)
        free(edges[i]);
    free(edges);

    graph_free(gr);
    free(n1);
    free(n2);
}

void test_graph_get_label_null(void){
    void* label = graph_get_label(NULL, NULL, NULL);
    TEST_ASSERT_NULL(label);
}

void test_graph_get_label_empty(void){
    Graph gr = graph_create(1, 0, compare_string, hash_string);
    void* label = graph_get_label(gr, "Node1", "Node2");
    TEST_ASSERT_NULL(label);
    graph_free(gr);
}

void test_graph_get_label_valid(void){
    Graph gr = graph_create(1, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    char *l1 = strdup("EdgeLabel");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);
    graph_add_edge(gr, n1, n2, l1);

    void* label = graph_get_label(gr, "Node1", "Node2");
    TEST_ASSERT_NOT_NULL(label);
    TEST_ASSERT_EQUAL_STRING("EdgeLabel", (const char*)label);

    graph_free(gr);
    free(n1);
    free(n2);
    free(l1);
}

void test_graph_get_label_no_label(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);
    graph_add_edge(gr, n1, n2, NULL);

    void* label = graph_get_label(gr, "Node1", "Node2");
    TEST_ASSERT_NULL(label);

    graph_free(gr);
    free(n1);
    free(n2);
}

void test_graph_get_label_edge_not_present(void){
    Graph gr = graph_create(1, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);

    void* label = graph_get_label(gr, "Node1", "Node2");
    TEST_ASSERT_NULL(label);

    graph_free(gr);
    free(n1);
    free(n2);
}

void test_graph_get_label_nodes_not_present(void){
    Graph gr = graph_create(1, 0, compare_string, hash_string);
    void* label = graph_get_label(gr, "Node1", "Node2");
    TEST_ASSERT_NULL(label);
    graph_free(gr);
}

void test_graph_get_label_null_nodes(void){
    Graph gr = graph_create(1, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    char *l1 = strdup("EdgeLabel");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);
    graph_add_edge(gr, n1, n2, l1);

    void* label1 = graph_get_label(gr, NULL, "Node2");
    void* label2 = graph_get_label(gr, "Node1", NULL);

    TEST_ASSERT_NULL(label1);
    TEST_ASSERT_NULL(label2);

    graph_free(gr);
    free(n1);
    free(n2);
    free(l1);
}

void test_graph_get_label_after_removal(void){
    Graph gr = graph_create(1, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    char *l1 = strdup("EdgeLabel");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);
    graph_add_edge(gr, n1, n2, l1);

    graph_remove_edge(gr, n1, n2);

    void* label = graph_get_label(gr, "Node1", "Node2");
    TEST_ASSERT_NULL(label);

    graph_free(gr);
    free(n1);
    free(n2);
    free(l1);
}

void test_graph_get_neighbours_null_graph(void){
    void** neighbors = graph_get_neighbours(NULL, "Node1");
    TEST_ASSERT_NULL(neighbors);
}

void test_graph_get_neighbours_null_node(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    void** neighbors = graph_get_neighbours(gr, NULL);
    TEST_ASSERT_NULL(neighbors);
    graph_free(gr);
}

void test_graph_get_neighbours_node_not_present(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    void** neighbours = graph_get_neighbours(gr, "Node1");
    TEST_ASSERT_NULL(neighbours);
    graph_free(gr);
}

void test_graph_get_neighbours_valid(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    char *n3 = strdup("Node3");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);
    graph_add_node(gr, n3);
    graph_add_edge(gr, n1, n2, NULL);
    graph_add_edge(gr, n1, n3, NULL);

    void** neighbors = graph_get_neighbours(gr, "Node1");
    TEST_ASSERT_NOT_NULL(neighbors);

    int found2 = 0, found3 = 0;
    for(int i = 0; neighbors[i] != NULL; i++){
        if(strcmp(neighbors[i], "Node2") == 0) found2 = 1;
        else if(strcmp(neighbors[i], "Node3") == 0) found3 = 1;
    }

    TEST_ASSERT_EQUAL_INT(1, found2);
    TEST_ASSERT_EQUAL_INT(1, found3);

    free(neighbors);
    graph_free(gr);
    free(n1);
    free(n2);
    free(n3);
}

void test_graph_get_neighbours_after_removal(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    char *n3 = strdup("Node3");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);
    graph_add_node(gr, n3);
    graph_add_edge(gr, n1, n2, NULL);
    graph_add_edge(gr, n1, n3, NULL);

    graph_remove_edge(gr, n1, n2);

    void** neighbors = graph_get_neighbours(gr, "Node1");
    TEST_ASSERT_NOT_NULL(neighbors);

    int found2 = 0, found3 = 0;
    for(int i = 0; neighbors[i] != NULL; i++){
        if(strcmp(neighbors[i], "Node2") == 0) found2 = 1;
        else if(strcmp(neighbors[i], "Node3") == 0) found3 = 1;
    }

    TEST_ASSERT_EQUAL_INT(0, found2);
    TEST_ASSERT_EQUAL_INT(1, found3);

    free(neighbors);
    graph_free(gr);
    free(n1);
    free(n2);
    free(n3);
}

void test_graph_num_neighbours_null_graph(void){
    int num = graph_num_neighbours(NULL, "Node1");
    TEST_ASSERT_EQUAL_INT(0, num);
}

void test_graph_num_neighbours_null_node(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    int num = graph_num_neighbours(gr, NULL);
    TEST_ASSERT_EQUAL_INT(0, num);
    graph_free(gr);
}

void test_graph_num_neighbours_node_not_present(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    int num = graph_num_neighbours(gr, "Node1");
    TEST_ASSERT_EQUAL_INT(0, num);
    graph_free(gr);
}

void test_graph_num_neighbours_valid(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    char *n3 = strdup("Node3");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);
    graph_add_node(gr, n3);
    graph_add_edge(gr, n1, n2, NULL);
    graph_add_edge(gr, n1, n3, NULL);

    int num = graph_num_neighbours(gr, "Node1");
    TEST_ASSERT_EQUAL_INT(2, num);

    graph_free(gr);
    free(n1);
    free(n2);
    free(n3);
}

void test_graph_num_neighbours_after_removal(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("Node1");
    char *n2 = strdup("Node2");
    char *n3 = strdup("Node3");
    graph_add_node(gr, n1);
    graph_add_node(gr, n2);
    graph_add_node(gr, n3);
    graph_add_edge(gr, n1, n2, NULL);
    graph_add_edge(gr, n1, n3, NULL);

    graph_remove_edge(gr, n1, n2);

    int num = graph_num_neighbours(gr, "Node1");
    TEST_ASSERT_EQUAL_INT(1, num);

    graph_free(gr);
    free(n1);
    free(n2);
    free(n3);
}

void test_graph_free_null(void){
    graph_free(NULL);
    TEST_ASSERT_TRUE(1);
}

void test_breadth_first_visit_null_graph(void){
    void** res = breadth_first_visit(NULL, "Node1", compare_string, hash_string);
    TEST_ASSERT_NULL(res);
}

void test_breadth_first_visit_null_start_node(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    void** res = breadth_first_visit(gr, NULL, compare_string, hash_string);
    TEST_ASSERT_NULL(res);
    graph_free(gr);
}

void test_breadth_first_visit_start_node_not_present(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    void** res = breadth_first_visit(gr, "Node1", compare_string, hash_string);
    TEST_ASSERT_NULL(res);
    graph_free(gr);
}

void test_breadth_first_visit_valid(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("A");
    char *n2 = strdup("B");
    char *n3 = strdup("C");
    char *n4 = strdup("D");

    graph_add_node(gr, n1);
    graph_add_node(gr, n2);
    graph_add_node(gr, n3);
    graph_add_node(gr, n4);

    graph_add_edge(gr, n1, n2, NULL);
    graph_add_edge(gr, n1, n3, NULL);
    graph_add_edge(gr, n2, n4, NULL);

    void** visit = breadth_first_visit(gr, "A", compare_string, hash_string);
    TEST_ASSERT_NOT_NULL(visit);

    int foundA = 0, foundB = 0, foundC = 0, foundD = 0;

    for(int i = 0; visit[i] != NULL; i++){
        if(strcmp(visit[i], "A") == 0) foundA = 1;
        else if(strcmp(visit[i], "B") == 0) foundB = 1;
        else if(strcmp(visit[i], "C") == 0) foundC = 1;
        else if(strcmp(visit[i], "D") == 0) foundD = 1;
    }

    TEST_ASSERT_EQUAL_INT(1, foundA);
    TEST_ASSERT_EQUAL_INT(1, foundB);
    TEST_ASSERT_EQUAL_INT(1, foundC);
    TEST_ASSERT_EQUAL_INT(1, foundD);

    free(visit);
    graph_free(gr);
    free(n1);
    free(n2);
    free(n3);
    free(n4);
}

void test_breadth_first_visit_after_removal(void){
    Graph gr = graph_create(0, 0, compare_string, hash_string);
    char *n1 = strdup("A");
    char *n2 = strdup("B");
    char *n3 = strdup("C");

    graph_add_node(gr, n1);
    graph_add_node(gr, n2);
    graph_add_node(gr, n3);

    graph_add_edge(gr, n1, n2, NULL);
    graph_add_edge(gr, n2, n3, NULL);

    graph_remove_node(gr, n2);

    void** visit = breadth_first_visit(gr, "A", compare_string, hash_string);
    TEST_ASSERT_NOT_NULL(visit);

    int foundA = 0, foundB = 0, foundC = 0;

    for(int i = 0; visit[i] != NULL; i++){
        if(strcmp(visit[i], "A") == 0) foundA = 1;
        else if(strcmp(visit[i], "B") == 0) foundB = 1;
        else if(strcmp(visit[i], "C") == 0) foundC = 1;
    }

    TEST_ASSERT_EQUAL_INT(1, foundA);
    TEST_ASSERT_EQUAL_INT(0, foundB);
    TEST_ASSERT_EQUAL_INT(0, foundC);

    free(visit);
    graph_free(gr);
    free(n1);
    free(n2);
    free(n3);
}


int main(void) {
    UNITY_BEGIN();
    
    RUN_TEST(test_graph_add_node_null_graph);
    RUN_TEST(test_graph_add_node_null);
    RUN_TEST(test_graph_add_node_valid);
    RUN_TEST(test_graph_add_node_duplicate);
    RUN_TEST(test_graph_add_node_multiple);

    RUN_TEST(test_graph_contains_node_null_graph);
    RUN_TEST(test_graph_contains_node_null_node);
    RUN_TEST(test_graph_contains_node_not_present);
    RUN_TEST(test_graph_contains_node_present);
    RUN_TEST(test_graph_contains_node_multiple);

    RUN_TEST(test_graph_remove_node_null_graph);
    RUN_TEST(test_graph_remove_node_null_node);
    RUN_TEST(test_graph_remove_node_not_present);
    RUN_TEST(test_graph_remove_node_present);
    RUN_TEST(test_graph_remove_node_multiple);
    RUN_TEST(test_graph_remove_node_with_edges);
    RUN_TEST(test_graph_remove_node_all_edges_removed);

    RUN_TEST(test_graph_num_nodes_null);
    RUN_TEST(test_graph_num_nodes_valid);
    RUN_TEST(test_graph_num_nodes_empty);
    RUN_TEST(test_graph_num_nodes_after_removals);

    RUN_TEST(test_graph_get_nodes_null);
    RUN_TEST(test_graph_get_nodes_empty);
    RUN_TEST(test_graph_get_nodes_valid);
    RUN_TEST(test_graph_get_nodes_after_removals);

    RUN_TEST(test_graph_add_edge_null_graph);
    RUN_TEST(test_graph_add_edge_null_nodes);
    RUN_TEST(test_graph_add_edge_nodes_not_present);
    RUN_TEST(test_graph_add_edge_valid);
    RUN_TEST(test_graph_add_edge_duplicate);
    RUN_TEST(test_graph_add_edge_multiple);
    RUN_TEST(test_graph_add_edge_with_labels);
    RUN_TEST(test_graph_add_edge_directed);
    RUN_TEST(test_graph_add_edge_undirected);
    RUN_TEST(test_graph_add_edge_labelled_missing_label);
    RUN_TEST(test_graph_add_edge_unlabelled_with_label);
    RUN_TEST(test_graph_add_edge_self_loop_undirected);
    RUN_TEST(test_graph_add_edge_self_loop_directed);
    RUN_TEST(test_graph_add_edge_undirected_duplicate_reverse);
    RUN_TEST(test_graph_add_edge_directed_reverse);

    RUN_TEST(test_graph_contains_edge_null_graph);
    RUN_TEST(test_graph_contains_edge_null_nodes);
    RUN_TEST(test_graph_contains_edge_nodes_not_present);
    RUN_TEST(test_graph_contains_edge_edge_not_present);
    RUN_TEST(test_graph_contains_edge_edge_present);
    RUN_TEST(test_graph_contains_edge_undirected_reverse);
    RUN_TEST(test_graph_contains_edge_directed_reverse);
    RUN_TEST(test_graph_contains_edge_multiple);

    RUN_TEST(test_graph_remove_edge_null_graph);
    RUN_TEST(test_graph_remove_edge_null_nodes);
    RUN_TEST(test_graph_remove_edge_nodes_not_present);
    RUN_TEST(test_graph_remove_edge_edge_not_present);
    RUN_TEST(test_graph_remove_edge_edge_present);
    RUN_TEST(test_graph_remove_edge_undirected_reverse);
    RUN_TEST(test_graph_remove_edge_directed_reverse);

    RUN_TEST(test_graph_num_edges_null);
    RUN_TEST(test_graph_num_edges_empty);
    RUN_TEST(test_graph_num_edges_valid);
    RUN_TEST(test_graph_num_edges_after_removal);

    RUN_TEST(test_graph_get_edges_null);
    RUN_TEST(test_graph_get_edges_empty);
    RUN_TEST(test_graph_get_edges_valid);
    RUN_TEST(test_graph_get_edges_after_removal);

    RUN_TEST(test_graph_get_label_null);
    RUN_TEST(test_graph_get_label_empty);
    RUN_TEST(test_graph_get_label_valid);
    RUN_TEST(test_graph_get_label_no_label);
    RUN_TEST(test_graph_get_label_edge_not_present);
    RUN_TEST(test_graph_get_label_nodes_not_present);
    RUN_TEST(test_graph_get_label_null_nodes);
    RUN_TEST(test_graph_get_label_after_removal);

    RUN_TEST(test_graph_get_neighbours_null_graph);
    RUN_TEST(test_graph_get_neighbours_null_node);
    RUN_TEST(test_graph_get_neighbours_node_not_present);
    RUN_TEST(test_graph_get_neighbours_valid);
    RUN_TEST(test_graph_get_neighbours_after_removal);
    RUN_TEST(test_graph_num_neighbours_null_graph);
    RUN_TEST(test_graph_num_neighbours_null_node);
    RUN_TEST(test_graph_num_neighbours_node_not_present);
    RUN_TEST(test_graph_num_neighbours_valid);
    RUN_TEST(test_graph_num_neighbours_after_removal);
    RUN_TEST(test_graph_free_null);

    RUN_TEST(test_breadth_first_visit_null_graph);
    RUN_TEST(test_breadth_first_visit_null_start_node);
    RUN_TEST(test_breadth_first_visit_start_node_not_present);
    RUN_TEST(test_breadth_first_visit_valid);
    RUN_TEST(test_breadth_first_visit_after_removal);
    
    return UNITY_END();
}