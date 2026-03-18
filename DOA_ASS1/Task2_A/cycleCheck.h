/*
 * Starter file for Assignment 1 Part 2
 *
 * Created for COMP20007 Design of Algorithms 2025
 * Template written by Lachlan Rowles <l.rowles@unimelb.edu.au>
 * Implementation by Ishnaa Goenka
 */

 #include "graph.h"

 int cycleCheck(graph_t *graph);
 int dfs(int lake, int parent, int *visited, graph_t *graph);