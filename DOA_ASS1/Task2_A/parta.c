/*
 * Starter file for Assignment 1 Part 2
 *
 * Created for COMP20007 Design of Algorithms 2025
 * Template written by Lachlan Rowles <l.rowles@unimelb.edu.au>
 * Implementation by Ishnaa Goenka
 * The main driver for Part 1, reads in the graph from the filename given in the
 * CLA and runs cycleCheck().
 */

 #include <stdio.h>
 #include <stdlib.h>
 #include <assert.h>
 #include "utils.h"
 #include "cycleCheck.h"
 
 /*
 Reads in graph from given filename, determines whether a cycle exists.
 
 Usage: ./part1 [INPUT_FILENAME]
 */
 int main(int argc, char **argv) {
   if(argc < 2){
     fprintf(stderr, "Run in the form %s [INPUT_FILENAME]\n",
       argv[0]);
     exit(EXIT_FAILURE);
   }
 
   // Read the problem in
   FILE *inFile = fopen(argv[1], "r");
   assert(inFile);
   graph_t *graph = readGraphPart1(inFile);
   assert(fclose(inFile) == 0);
   if (graph->numLakes == 0 || graph->numRivers == 0) {
     printf("No Lakes or Rivers input\n");
     freeGraph(graph);
     return 1;
   }
   int cycleFound = cycleCheck(graph);
 
   if (cycleFound)
     printf("We're running in circles!\n");
   else
     printf("Smooth sailing\n");
   
   freeGraph(graph);
 }
 
 /* =====================================================================
    This skeleton/program is compiled by the comp20007 teaching team,
    the university of Melbourne.
    Last Updated: 24/02/2025
    ================================================================== */