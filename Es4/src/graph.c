#include <stdlib.h>
#include <stdio.h>

#include "graph.h"
#include "hash_func.h"

struct graph {
    int labelled;
    int directed;

    HashTable* map;
    int num_nodes;
    int num_edges;

    int (*compare)(const void*, const void*);
    unsigned long (*hash)(const void*);
};

/**
 * @brief Create a new graph.
 * @param labelled Indicates if the graph is labelled.
 * @param directed Indicates if the graph is directed.
 * @param compare Function to compare two nodes.
 * @param hash Function to hash a node.
 * @return A pointer to the created graph.
 */
Graph graph_create(int labelled,
                   int directed,
                   int (*compare)(const void*, const void*),
                   unsigned long (*hash)(const void*)) {

    if (labelled < 0 || labelled > 1 ||
        directed < 0 || directed > 1 ||
        !compare || !hash)
        return NULL;

    Graph gr = malloc(sizeof(struct graph));
    if (!gr)
        return NULL;

    gr->labelled = labelled;
    gr->directed = directed;
    gr->num_nodes = 0;
    gr->num_edges = 0;

    gr->map = hash_table_create(compare, hash);
    if (!gr->map) {
        free(gr);
        return NULL;
    }

    gr->compare = compare;
    gr->hash = hash;

    return gr;
}

/**
 * @brief Check if the graph is directed.
 * @param gr The graph to check.
 * @return 1 if the graph is directed, 0 otherwise, 
 */
int graph_is_directed(const Graph gr) {
    if (!gr) return 0;
    return gr->directed;
}


/**
 * @brief Check if the graph is labelled.
 * @param gr The graph to check.
 * @return 1 if the graph is labelled, 0 otherwise,
 */
int graph_is_labelled(const Graph gr) {
    if (!gr) return 0;
    return gr->labelled;
}


/**
 * @brief Check if the graph contains a node.
 * @param gr The graph to check.
 * @param node The node to check for.
 * @return 1 if the node is in the graph, 0 otherwise.
 */
int graph_contains_node(const Graph gr, const void* node) {
    if (!gr || !node)
        return 0;
    return hash_table_contains_key(gr->map, node);
}


/**
 * @brief Add a node to the graph.
 * @param gr The graph to which the node will be added.
 * @param node The node to add.
 * @return 1 if the node was added successfully, 0 otherwise.
 */
int graph_add_node(Graph gr, const void* node) {
    if (!gr || !node)
        return 0;

    if (graph_contains_node(gr, node))
        return 0;

    HashTable* adj = hash_table_create(gr->compare, gr->hash);
    if (!adj)
        return 0;

    hash_table_put(gr->map, node, adj);
    gr->num_nodes++;
    return 1;
}


/**
 * @brief Remove a node from the graph and its adiacent list.
 * @param gr The graph from which the node will be removed.
 * @param node The node to remove.
 * @return 1 if the node was removed successfully, 0 otherwise.
 */
int graph_remove_node(Graph gr, const void* node) {
    if (!gr || !node)
        return 0;

    if (!graph_contains_node(gr, node))
        return 0;

    HashTable* table = hash_table_get(gr->map, node);
    if (!table)
        return 0;

    void** nodes = hash_table_keyset(gr->map);
    if (!nodes)
        return 0;

    int limit = gr->num_nodes;

    for (int i = 0; i < limit && nodes[i] != NULL; i++) {
        void* u = nodes[i];
        if (!u) continue;

        if (gr->compare(u, node) == 0)
            continue;

        if (graph_contains_edge(gr, u, node))
            graph_remove_edge(gr, u, node);
    }

   
    free(nodes);
    gr->num_edges -= hash_table_size(table);
    hash_table_free(table);
    hash_table_remove(gr->map, node);
    gr->num_nodes--;

    return 1;
}

/**
 * @brief Get the number of nodes in the graph.
 * @param gr The graph to check.
 * @return The number of nodes in the graph.
 */
int graph_num_nodes(const Graph gr) {
    if (!gr) return 0;
    return gr->num_nodes;
}


/**
 * @brief Get all nodes in the graph.
 * @param gr The graph to check.
 * @return An array of pointers to the nodes in the graph (NULL-terminated).
 */
void** graph_get_nodes(const Graph gr) {
    if (!gr) return NULL;
    return hash_table_keyset(gr->map);
}


/**
 * @brief Check if an edge exists between two nodes in the graph.
 * @param gr The graph to check.
 * @param node1 The source node.
 * @param node2 The destination node.
 * @return 1 if the edge exists, 0 otherwise.
 */
int graph_contains_edge(const Graph gr, const void* node1, const void* node2) {
    if (!gr || !node1 || !node2)
        return 0;

    HashTable* t = hash_table_get(gr->map, node1);
    if (!t) return 0;

    return hash_table_contains_key(t, node2);
}

/**
 * @brief Add an edge to the graph.
 * @param gr The graph to which the edge will be added.
 * @param node1 The source node.
 * @param node2 The destination node.
 * @param label The label of the edge (NULL if unlabelled).
 * @return 1 if the edge was added successfully, 0 otherwise.
 */
int graph_add_edge(Graph gr, const void* node1, const void* node2, const void* label) {
    if (!gr || !node1 || !node2)
        return 0;

    if (!graph_contains_node(gr, node1) ||
        !graph_contains_node(gr, node2))
        return 0;

    if (graph_contains_edge(gr, node1, node2))
        return 0;

    if (!graph_is_directed(gr) &&
        graph_contains_edge(gr, node2, node1))
        return 0;

    if (!graph_is_directed(gr) &&
        gr->compare(node1, node2) == 0)
        return 0;

    if (graph_is_labelled(gr) && !label)
        return 0;

    HashTable* t1 = hash_table_get(gr->map, node1);
    HashTable* t2 = hash_table_get(gr->map, node2);
    if (!t1 || !t2)
        return 0;

    hash_table_put(t1, node2, graph_is_labelled(gr) ? label : NULL);

    if (!graph_is_directed(gr))
        hash_table_put(t2, node1, graph_is_labelled(gr) ? label : NULL);

    gr->num_edges++;
    return 1;
}

/**
 * @brief Support function to remove an edge from the graph.
 * @param gr The graph from which the edge will be removed.
 * @param node1 The source node.
 * @param node2 The destination node.
 * @param dec If 1, decrease edge count; if 0, do not decrease
 */
static void remove_edge_internal(Graph gr, const void* node1, const void* node2, int dec) {
    HashTable* t = hash_table_get(gr->map, node1);
    if (!t) return;

    hash_table_remove(t, node2);
    if (dec) gr->num_edges--;
}

/**
 * @brief Remove an edge from the graph.
 * @param gr The graph from which the edge will be removed.
 * @param node1 The source node.
 * @param node2 The destination node.
 * @return 1 if the edge was removed successfully, 0 otherwise.
 */
int graph_remove_edge(Graph gr, const void* node1, const void* node2) {
    if (!gr || !node1 || !node2)
        return 0;

    if (!graph_contains_edge(gr, node1, node2))
        return 0;

    remove_edge_internal(gr, node1, node2, 1);

    if (!graph_is_directed(gr))
        remove_edge_internal(gr, node2, node1, 0);

    return 1;
}

/**
 * @brief Get the number of edges in the graph.
 * @param gr The graph to check.
 * @return The number of edges in the graph.
 */
int graph_num_edges(const Graph gr) {
    if (!gr) return 0;
    return gr->num_edges;
}

/**
 * @brief Get all edges in the graph.
 * @param gr The graph to check.
 * @return An array of pointers to the edges in the graph (NULL-terminated).
 */
Edge** graph_get_edges(const Graph gr) {
    if (!gr) return NULL;

    void** nodes = graph_get_nodes(gr);
    if (!nodes) return NULL;

    int limit = gr->num_nodes;
    size_t count = 0;

    for (int i = 0; i < limit && nodes[i] != NULL; i++) {
        HashTable* t = hash_table_get(gr->map, nodes[i]);
        if (t) count += (size_t)hash_table_size(t);
    }

    if (!graph_is_directed(gr))
        count /= 2;

    Edge** edges = malloc(sizeof(Edge*) * (count + 1));
    if (!edges)
        return NULL;

    int k = 0;

    for (int i = 0; i < limit && nodes[i] != NULL; i++) {
        void* src = nodes[i];
        HashTable* t = hash_table_get(gr->map, src);
        if (!t) continue;

        void** neigh = hash_table_keyset(t);
        if (!neigh) continue;

        for (int j = 0; j < limit && neigh[j] != NULL; j++) {
            void* dst = neigh[j];

            if (graph_is_directed(gr) ||
                gr->compare(src, dst) < 0) {

                edges[k] = malloc(sizeof(Edge));
                if (!edges[k]) {
                    for (int m = 0; m < k; m++)
                        free(edges[m]);
                    free(edges);
                    free(nodes);
                    return NULL;
                }

                edges[k]->source = src;
                edges[k]->dest = dst;
                edges[k]->label = hash_table_get(t, dst);
                k++;
            }
        }
        free(neigh);
    }
    free(nodes);
    
    edges[k] = NULL;
    return edges;
}

/**
 * @brief Get the label of an edge between two nodes.
 * @param gr The graph to check.
 * @param node1 The source node.
 * @param node2 The destination node.
 * @return The label of the edge, or NULL if the edge does not exist or the graph is unlabelled.
 */
void* graph_get_label(const Graph gr, const void* node1, const void* node2) {
    if (!gr || !node1 || !node2 || !graph_is_labelled(gr))
        return NULL;

    if (!graph_contains_node(gr, node1) ||
        !graph_contains_node(gr, node2))
        return NULL;

    HashTable* t = hash_table_get(gr->map, node1);
    if (!t) return NULL;

    return hash_table_get(t, node2);
}

/**
 * @brief Get all neighbours of a node in the graph.
 * @param gr The graph to check.
 * @param node The node whose neighbours will be retrieved.
 * @return An array of pointers to the neighbours of the node (NULL-terminated).
 */
void** graph_get_neighbours(const Graph gr, const void* node) {
    if (!gr || !node)
        return NULL;

    if (!graph_contains_node(gr, node))
        return NULL;

    HashTable* t = hash_table_get(gr->map, node);
    if (!t) return NULL;

    return hash_table_keyset(t);
}

/**
 * @brief Get the number of neighbours of a node in the graph.
 * @param gr The graph to check.
 * @param node The node whose neighbours will be counted.
 * @return The number of neighbours of the node.
 */
int graph_num_neighbours(const Graph gr, const void* node) {
    if (!gr || !node)
        return 0;

    if (!graph_contains_node(gr, node))
        return 0;

    HashTable* t = hash_table_get(gr->map, node);
    if (!t) return 0;

    return hash_table_size(t);
}

/**
 * @brief Free the memory allocated for the graph.
 * @param gr The graph to free.
 */
void graph_free(Graph gr) {
    if (!gr) return;

    void** nodes = hash_table_keyset(gr->map);
    if (nodes) {
        int limit = gr->num_nodes;
        for (int i = 0; i < limit && nodes[i] != NULL; i++) {
            HashTable* t = hash_table_get(gr->map, nodes[i]);
            if (t) hash_table_free(t);
        }
    }

    hash_table_free(gr->map);
    free(nodes);
    free(gr);
}
