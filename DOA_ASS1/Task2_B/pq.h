/*
 * Starter file for Assignment 1 Task 2
 *
 * Created for COMP20007 Design of Algorithms 2025
 * Template written by Anh Vo <avo@unimelb.edu.au>
 */

// pq: implementing Priority Queue as a min heap
#ifndef _PQ_H_
#define _PQ_H_


// Structure for a node in the priority queue
// each node is a pair (node id, weight)
typedef struct {
    int id;
    int weight;
} pqNode_t;

// Structure for the priority queue
typedef struct {
    pqNode_t *array;
    int size;
    int len;
    int *position; // Array to store the current position of each node ID in the heap
} pq_t;

// create a new priority queue
pq_t* pqCreate(int capacity);
// free the memory allocated for the priority queue
void pqFree(pq_t* pq);

// check if the priority queue is empty
int pqIsEmpty(pq_t* pq);

// enqueue a new node into the priority queue
void pqEnqueue(pq_t* pq, int id, int weight);
// dequeue the node with the minimum weight, ie. delete min
pqNode_t pqDequeue(pq_t* pq);

// decrease the weight of a node with a given ID
// (this is the efficient function for weight change)
void pqDecreaseWeight(pq_t* pq, int id, int newWeight);

// check if a node with a given ID is in the priority queue
int isInPQ(pq_t* pq, int id);

#endif