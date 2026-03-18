/*
 * Starter file for Assignment 1 Part 2
 *
 * Created for COMP20007 Design of Algorithms 2025
 * Template written by Lachlan Rowles <l.rowles@unimelb.edu.au>
 * Implementation by Ishnaa Goenka
 */

 #include <stdlib.h>
 #include <assert.h>
 #include "graph.h"
 #include "cycleCheck.h"
 


 int cycleCheck(graph_t *graph) {

    // Implement function here    
    // Trying Depth First Algorithm
    // 0: univisted, 1: visiting, 2: visited
    // a cycle is encountered if a node that is currently being visited is encountered (1).

    // creating a visited array
    int *visited = (int *)malloc(sizeof(int) * graph->numLakes);
    assert(visited);
    for (int i = 0; i < graph->numLakes; i++) {
        visited[i] = 0; // as all lakes are not visited at first
        }

    // DFS function - mark notes as visited and check if we encounter a back edge to a node in the visiting state
    for (int i = 0; i < graph->numLakes; i++) {
        if (visited[i] == 0) {
            if (dfs(i, -1, visited, graph)) {
                free(visited);
                return 1; // cycle found
            }
        }
    } 

    // return the result
    free(visited);
    return 0;
}

int dfs(int lake, int parent, int *visited, graph_t *graph) {
    visited[lake] = 1;
    edgeList_t *edges = graph->adjLists[lake];
    while (edges != NULL) {
        int neighbor = edges->edge->end;
        if (neighbor == parent) {
            edges = edges->next;
            continue;
        }
        if (visited[neighbor] == 1) {
            return 1;
        }

        if (visited[neighbor] == 0) {
            if (dfs(neighbor, lake, visited, graph)) {
                return 1;
            }
        }
        edges = edges->next;
    }
    visited[lake] = 2;
    return 0;
}