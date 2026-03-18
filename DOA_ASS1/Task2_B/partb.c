/*
 * Starter file for Assignment 1 Task 2
 *
 * Created for COMP20007 Design of Algorithms 2025
 * Template written by Lachlan Rowles <l.rowles@unimelb.edu.au>
 * Implementation by YOUR NAME HERE.
 * The main driver for Part B, reads in the graph from the filename given in the
 * CLA and runs dijkstra().
 */

 #include <stdlib.h>
 #include <stdio.h>
 #include <assert.h>
 #include "dijkstra.h"
 #include "utils.h"
 
 /*
 Reads in graph from given filename, finds the shortest path from `origin` to
 `destination`, then prints the path cost and the path itself.
 
 Usage: ./partb [INPUT_FILENAME]
 */
 int main(int argc, char* argv[]) {
   if(argc < 2){
     fprintf(stderr, "Run in the form %s [INPUT_FILENAME]\n",
       argv[0]);
     exit(EXIT_FAILURE);
   }
 
   int origin, dest;
 
   // Read the problem in
   FILE *inFile = fopen(argv[1], "r");
   assert(inFile);
   graph_t* graph = readGraphPart2(inFile, &origin, &dest);
   assert(fclose(inFile) == 0);
 
   /* the path to get to the destination
    * The idea is, that if you start at node <origin> for example
    * you go to path[origin] to see where to go next. Say origin = 0, and we start at node 0.
    * if path[0] = 3 for example, then you can go to 
    * path[3] to find the next step, etc., until you reach the destination */
   int* path = (int*) malloc(sizeof(int)*graph->numLakes);
 
   int finalCost = dijkstra(graph, origin, dest, path);
 
   // This will be true when there is no path found. 
   if (finalCost == SENTINEL) {
     printf("No Path\n");
     return 1;
   }
   printf("Total cost: %d\n", finalCost);
   printPath(origin, dest, path);
 
   free(path);
   freeGraph(graph);
 }