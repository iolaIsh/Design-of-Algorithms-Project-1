/*
 * Starter file for Assignment 1 Task 2
 *
 * Created for COMP20007 Design of Algorithms 2025
 * Template written by Danielle Jayanthy <d.jayanthy@unimelb.edu.au>
 * Implementation by Ishnaa Goenka.
 */
#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include "pq.h"
#include "graph.h"
#include <limits.h>



int dijkstra(graph_t *graph, int origin, int dest, int* path) {
    int numLakes = graph->numLakes;

    // special case where origin = dest
    if (origin == dest) {
        path[origin] = -1;
        return 0;
    }

    int *dist = malloc(numLakes * sizeof(int));
    int *prev = malloc(numLakes * sizeof(int));
    assert(dist && prev);

    for (int i = 0; i < numLakes; i++) {
        dist[i] = INT_MAX;
        prev[i] = -1;
        path[i] = -1;
    }
    dist[origin] = 0;

    pq_t *pq = pqCreate(numLakes);
    pqEnqueue(pq, origin, 0);

    // main loop
    while (!pqIsEmpty(pq)) {
        pqNode_t node = pqDequeue(pq);
        int u = node.id;

        if (u == dest) {
            break;
        }

        edgeList_t *edgeList = graph->adjLists[u];
        while (edgeList != NULL) {
            edge_t *edge = edgeList->edge;
            int v = edge->end;
            int weight = edge->length;

            if (dist[u] != INT_MAX && dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                prev[v] = u;
                if (isInPQ(pq, v)) {
                    pqDecreaseWeight(pq, v, dist[v]);
                } else {
                    pqEnqueue(pq, v, dist[v]);
                }
            }
            edgeList = edgeList->next;
        }
    }
    pqFree(pq);
    if (dist[dest] == INT_MAX) {
        free(dist);
        free(prev);
        return SENTINEL;
    }

    int v = dest;
    while (prev[v] != -1) {
        int u = prev[v];
        path[u] = v;
        v = u;
    }

    if (origin == dest) {
        path[origin] = origin;
    }

    int finalCost = dist[dest];
    free(dist);
    free(prev);
    return finalCost;
}