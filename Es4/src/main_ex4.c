#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "graph.h"
#include "hash_func.h"
#include "bfs.h"

int compare_string(const void *a, const void *b) {
    return strcmp((const char *)a, (const char *)b);
}

unsigned long hash_string(const void *key) {
    const unsigned char *str = key;
    unsigned long hash = 5381;
    unsigned long c;

    while ((c = *str++))
        hash = ((hash << 5) + hash) + c;

    return hash;
}

void clean_labels(Graph gr) {
    if (!gr || !graph_is_labelled(gr))
        return;

    Edge **edges = graph_get_edges(gr);
    if (!edges)
        return;

    for (int i = 0; edges[i] != NULL; i++) {
        free(edges[i]->label);
        free(edges[i]);
    }

    free(edges);
}


void clean(Graph gr){
    if (!gr) return;

    clean_labels(gr);

    void **nodes = graph_get_nodes(gr);

    
    graph_free(gr);

   
    if (nodes) {
        for (int i = 0; nodes[i] != NULL; i++) {
            free(nodes[i]);      
        }
        free(nodes);             
    }
}

Graph load_graph_from_csv(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp)
        return NULL;

    Graph gr = graph_create(1, 0, compare_string, hash_string);
    if (!gr) {
        fclose(fp);
        return NULL;
    }

    HashTable *nodes = hash_table_create(compare_string, hash_string);
    if (!nodes) {
        fclose(fp);
        graph_free(gr);
        return NULL;
    }

    char line[512];

    while (fgets(line, sizeof(line), fp)) {
        char *place1 = strtok(line, ",");
        char *place2 = strtok(NULL, ",");
        char *dist_str = strtok(NULL, "\n");

        if (!place1 || !place2 || !dist_str)
            continue;

        char *p1 = NULL;
        char *p2 = NULL;

        if (!hash_table_contains_key(nodes, place1)) {
            p1 = strdup(place1);
            graph_add_node(gr, p1);
            hash_table_put(nodes, p1, p1);
        } else {
            p1 = hash_table_get(nodes, place1);
        }

        if (!hash_table_contains_key(nodes, place2)) {
            p2 = strdup(place2);
            graph_add_node(gr, p2);
            hash_table_put(nodes, p2, p2);
        } else {
            p2 = hash_table_get(nodes, place2);
        }

        if (p1 && p2 && !graph_contains_edge(gr, p1, p2)) {
            float *dist = malloc(sizeof(float));
            *dist = strtof(dist_str, NULL);
            graph_add_edge(gr, p1, p2, dist);
        }
    }

    hash_table_free(nodes);
    fclose(fp);
    return gr;
}

int main(int argc, char *argv[]) {

    if (argc != 4) {
        fprintf(stderr,
                "Uso: %s <csv_file> <start_city> <output_file>\n",
                argv[0]);
        return 1;
    }

    const char *csv_file = argv[1];
    const char *start_city = argv[2];
    const char *out_file = argv[3];

    Graph gr = load_graph_from_csv(csv_file);
    if (!gr) {
        fprintf(stderr, "Errore nel caricamento del grafo\n");
        return 1;
    }


    void **visit = breadth_first_visit( gr, (void *)start_city, compare_string, hash_string ); 
    if (!visit) { fprintf(stderr, "La città '%s' non è presente nel grafo\n", start_city); 
      clean(gr); 
      return 1; }

    FILE *out = fopen(out_file, "w");
    if (!out) {
        perror("Errore apertura file output");
        free(visit);
        clean(gr);
        return 1;
    }

    for (int i = 0; visit[i] != NULL; i++) {
        fprintf(out, "%s\n", (char *)visit[i]);
    }

    fclose(out);
    free(visit);
    clean(gr);

    return 0;
}
