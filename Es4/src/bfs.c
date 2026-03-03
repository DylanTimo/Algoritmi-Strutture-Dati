#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bfs.h"
#include "hash_func.h"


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
                           unsigned long (*hash)(const void*)) 
{
    if (!gr || !start || !compare || !hash)
        return NULL;

    if (!graph_contains_node(gr, start))
        return NULL;

    int n = graph_num_nodes(gr);
    if (n <= 0)
        return NULL;

    size_t max_nodes = (size_t)n;

    // result array
    void** visit = malloc((max_nodes + 1) * sizeof(void*));
    if (!visit)
        return NULL;

    HashTable* visited = hash_table_create(compare, hash);
    if (!visited) {
        free(visit);
        return NULL;
    }

    // BFS queue
    size_t qcap = max_nodes;
    void** queue = malloc(qcap * sizeof(void*));
    if (!queue) {
        hash_table_free(visited);
        free(visit);
        return NULL;
    }

    size_t head = 0, tail = 0, vidx = 0;

    queue[tail++] = start;
    hash_table_put(visited, start, (void*)1);

    while (head < tail) {

        void* u = queue[head++];
        visit[vidx++] = u;

        void** neigh = graph_get_neighbours(gr, u);
        if (!neigh)
            continue;

        size_t i = 0;
        while (1) {

            void* v = neigh[i];

            if (i >= max_nodes)
                break;

            if (v == NULL)
                break;

            if (!hash_table_contains_key(visited, v)) {

                if (tail >= qcap) {
                    size_t newcap = qcap * 2;
                    if (newcap < qcap) { /* overflow */
                        free(queue);
                        hash_table_free(visited);
                        free(visit);
                        return NULL;
                    }

                    void** tmp = realloc(queue, newcap * sizeof(void*));
                    if (!tmp) {
                        free(queue);
                        hash_table_free(visited);
                        free(visit);
                        return NULL;
                    }

                    queue = tmp;
                    qcap = newcap;
                }

                hash_table_put(visited, v, (void*)1);
                queue[tail++] = v;
            }

            i++;
        }

        free(neigh);
    }

    if (vidx <= max_nodes)
        visit[vidx] = NULL;
    else
        visit[max_nodes] = NULL;

    free(queue);
    hash_table_free(visited);

    return visit;
}
