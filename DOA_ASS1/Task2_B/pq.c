/*
 * Starter file for Assignment 1 Task 2
 *
 * Created for COMP20007 Design of Algorithms 2025
 * Template written by Anh Vo <avo@unimelb.edu.au>
 */

 #include <stdio.h>
 #include <stdlib.h>
 #include <assert.h>
 #include <limits.h>
 #include "pq.h"
 
 
 // pq: implementing Priority Queue as a min heap
 
 // create a new priority queue
 pq_t* pqCreate(int size) {
     pq_t* pq = (pq_t*)malloc(sizeof(pq_t));
     assert(pq);
 
     pq->size = size;
     pq->len = 0;
     pq->array = (pqNode_t*)malloc(size * sizeof(pqNode_t));
     pq->position = (int*)malloc(size * sizeof(int));
     assert(pq->array && pq->position);
 
     for (int i = 0; i < size; ++i) {
         pq->position[i] = -1; // Initialize position of all IDs as not present
     }
     return pq;
 }
 
 // (internal) swap two nodes in the priority queue
 static void pqSwapNodes(pqNode_t* a, pqNode_t* b) {
     pqNode_t temp = *a;
     *a = *b;
     *b = temp;
 }
 
 // maintain the min-heap property for node idx using downheap
 static void pqDownHeap(pq_t* pq, int idx) {
     int smallest = idx;
     int left = 2 * idx + 1;
     int right = 2 * idx + 2;
 
     if (left < pq->len && pq->array[left].weight < pq->array[smallest].weight) {
         smallest = left;
     }
 
     if (right < pq->len && pq->array[right].weight < pq->array[smallest].weight) {
         smallest = right;
     }
 
     if (smallest != idx) {
         // Update positions in the position array
         pq->position[pq->array[idx].id] = smallest;
         pq->position[pq->array[smallest].id] = idx;
 
         pqSwapNodes(&pq->array[idx], &pq->array[smallest]);
         pqDownHeap(pq, smallest);
     }
 }
 
 // check if the priority queue is empty
 int pqIsEmpty(pq_t* pq) {
     return pq->len == 0;
 }
 
 // dequeue the node with the minimum weight
 pqNode_t pqDequeue(pq_t* pq) {
     if (pqIsEmpty(pq)) {
         pqNode_t emptyNode = {-1, INT_MAX}; // Indicate an empty queue
         return emptyNode;
     }
 
     pqNode_t root = pq->array[0];
 
     // Update the position of the extracted node
     pq->position[root.id] = -1;
 
     // Replace the root with the last element
     pq->array[0] = pq->array[pq->len - 1];
     pq->position[pq->array[0].id] = 0;
     pq->len--;
     pqDownHeap(pq, 0);
 
     return root;
 }
 
 // decrease the weight of a node with a given ID
 // (efficient function for weight change)
 void pqDecreaseWeight(pq_t* pq, int id, int newWeight) {
     int i = pq->position[id];
 
     if (i == -1 || newWeight >= pq->array[i].weight) {
         return; // Node not in queue or new weight is not smaller
     }
 
     pq->array[i].weight = newWeight;
 
     // Move up in the heap to maintain min-heap property
     while (i > 0 && pq->array[(i - 1) / 2].weight > pq->array[i].weight) {
         // Update positions
         pq->position[pq->array[i].id] = (i - 1) / 2;
         pq->position[pq->array[(i - 1) / 2].id] = i;
 
         pqSwapNodes(&pq->array[i], &pq->array[(i - 1) / 2]);
         i = (i - 1) / 2;
     }
 }
 
 // check if a node with a given ID is in the priority queue
 int isInPQ(pq_t* pq, int id) {
     return pq->position[id] != -1;
 }
 
 // enqueue a new node into the priority queue
 void pqEnqueue(pq_t* pq, int id, int weight) {
     if (pq->len == pq->size) {
         fprintf(stderr, "Priority queue overflow\n");
         return;
     }
 
     pq->len++;
     int i = pq->len - 1;
     pq->array[i].id = id;
     pq->array[i].weight = weight;
     pq->position[id] = i;
 
     // Move up in the heap to maintain min-heap property
     while (i > 0 && pq->array[(i - 1) / 2].weight > pq->array[i].weight) {
         // Update positions
         pq->position[pq->array[i].id] = (i - 1) / 2;
         pq->position[pq->array[(i - 1) / 2].id] = i;
 
         pqSwapNodes(&pq->array[i], &pq->array[(i - 1) / 2]);
         i = (i - 1) / 2;
     }
 }
 
 // Function to free the memory allocated for the priority queue
 void pqFree(pq_t* pq) {
     free(pq->array);
     free(pq->position);
     free(pq);
 }