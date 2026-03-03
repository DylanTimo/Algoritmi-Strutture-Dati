#ifndef GRAPH_H
#define GRAPH_H


typedef struct graph *Graph;

typedef struct edge {
    void* source;   // nodo d'origine
    void* dest;     // nodo di destinazione
    void* label;    // etichetta dell'arco
} Edge;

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
                  unsigned long (*hash)(const void*));

/**
 * @brief Check if the graph is directed.
 * @param gr The graph to check.
 * @return 1 if the graph is directed, 0 otherwise
 */
int graph_is_directed(const Graph gr);

/**
 * @brief Check if the graph is labelled.
 * @param gr The graph to check.
 * @return 1 if the graph is labelled, 0 otherwise
 */
int graph_is_labelled(const Graph gr);

/**
 * @brief Add a node to the graph.
 * @param gr The graph to which the node will be added.
 * @param node The node to add.
 * @return 1 if the node was added successfully, 0 otherwise.
 */
int graph_add_node(Graph gr, const void* node);

/**
 * @brief Check if the graph contains a node.
 * @param gr The graph to check.
 * @param node The node to check for.
 * @return 1 if the node is in the graph, 0 otherwise.
 */
int graph_contains_node(const Graph gr, const void* node);

/**
 * @brief Remove a node from the graph and its adiacent list.
 * @param gr The graph from which the node will be removed.
 * @param node The node to remove.
 * @return 1 if the node was removed successfully, 0 otherwise.
 */
int graph_remove_node(Graph gr, const void* node);

/**
 * @brief Get the number of nodes in the graph.
 * @param gr The graph to check.
 * @return The number of nodes in the graph.
 */
int graph_num_nodes(const Graph gr);

/**
 * @brief Get all nodes in the graph.
 * @param gr The graph to check.
 * @return An array of pointers to the nodes in the graph (NULL-terminated).
 */
void** graph_get_nodes(const Graph gr);

/**
 * @brief Add an edge to the graph.
 * @param gr The graph to which the edge will be added.
 * @param node1 The source node.
 * @param node2 The destination node.
 * @param label The label of the edge (NULL if unlabelled).
 * @return 1 if the edge was added successfully, 0 otherwise.
 */
int graph_add_edge(Graph gr, const void* node1, const void* node2, const void* label);

/**
 * @brief Check if an edge exists between two nodes in the graph.
 * @param gr The graph to check.
 * @param node1 The source node.
 * @param node2 The destination node.
 * @return 1 if the edge exists, 0 otherwise.
 */
int graph_contains_edge(const Graph gr, const void* node1, const void* node2);


/**
 * @brief Remove an edge from the graph.
 * @param gr The graph from which the edge will be removed.
 * @param node1 The source node.
 * @param node2 The destination node.
 * @return 1 if the edge was removed successfully, 0 otherwise.
 */
int graph_remove_edge(Graph gr, const void* node1, const void* node2);

/**
 * @brief Get the number of edges in the graph.
 * @param gr The graph to check.
 * @return The number of edges in the graph.
 */
int graph_num_edges(const Graph gr);

/**
 * @brief Get all edges in the graph.
 * @param gr The graph to check.
 * @return An array of pointers to the edges in the graph (NULL-terminated).
 */
Edge** graph_get_edges(const Graph gr);

/**
 * @brief Get the label of an edge between two nodes.
 * @param gr The graph to check.
 * @param node1 The source node.
 * @param node2 The destination node.
 * @return The label of the edge, or NULL if the edge does not exist or the graph is unlabelled.
 */
void* graph_get_label(const Graph gr, const void* node1, const void* node2);

/**
 * @brief Get all neighbours of a node in the graph.
 * @param gr The graph to check.
 * @param node The node whose neighbours will be retrieved.
 * @return An array of pointers to the neighbours of the node (NULL-terminated).
 */
void** graph_get_neighbours(const Graph gr, const void* node);

/**
 * @brief Get the number of neighbours of a node in the graph.
 * @param gr The graph to check.
 * @param node The node whose neighbours will be counted.
 * @return The number of neighbours of the node.
 */
int graph_num_neighbours(const Graph gr, const void* node);

/**
 * @brief Free the memory allocated for the graph.
 * @param gr The graph to free.
 */
void graph_free(Graph gr);

#endif // GRAPH_H