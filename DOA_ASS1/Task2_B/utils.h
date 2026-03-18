/*
 * Starter file for Assignment 1 Part 2
 *
 * Created for COMP20007 Design of Algorithms 2025
 * Template written by Lachlan Rowles <l.rowles@unimelb.edu.au>
 * Implementation by YOUR NAME HERE.
 * Functions for I/O of the graph problems in Part 2
 */

 #include <stdio.h>
 #include "graph.h"
 
 /* Reads the graph for Part 1 from the given input filepath */
 graph_t *readGraphPart1(FILE *inputFile);
 
 /* Reads the graph for Part 2 from the given input filepath */
 graph_t *readGraphPart2(FILE *inputFile, int *origin, int *dest);
 
 /* Prints a given path in the output format necessary for Part 2 */
 void printPath(int origin, int dest, int* path);
 
 /* =====================================================================
    This skeleton/program is compiled by the comp20007 teaching team,
    the university of Melbourne.
    Last Updated: 24/02/2025
    ================================================================== */