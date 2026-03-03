#ifndef BFS_H
#define BFS_H

#include "graph.h"

/**
 * @brief Perform a breadth-first visit of the graph starting from a given node.
 * @param gr The graph to visit.
 * @param start The starting node for the visit.
 * @param compare Function to compare two nodes.
 * @param hash Function to hash a node.
 * @return An array of pointers to the visited nodes in the order they were visited (NULL-terminated).
 */
void** breadth_first_visit(Graph gr, void* start,
                           int (*compare)(const void*, const void*),
                           unsigned long (*hash)(const void*));


#endif