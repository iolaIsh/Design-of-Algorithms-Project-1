/* getData.c : build simulated data for input into Task 1 of Assigment 1, comp20007-2025s1
   Author: Anh Vo, avo@unimelb.edu.au
   Last Updated: 20/03/2025

   This program produce testing input to Task 1
   NOTES: The data produced by this program are simulated and do not reflect real-world data.
          However, all numeric and colour values are within the accepted range.

   Usage: ./getData n c 
       where n is the number of data rows (ie. birds), c is the number of groups/clusters

   Input: NO
   Output to stdout: n, c, and list of n birds in the format as required for the input of Task 1

   Compile with gcc -O3 getData.c -o getData
*/




#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <assert.h>

#define MIN_LETTER 'a'
#define MAX_LETTER 'z'

#define MIN_NAME_LEN 10
#define MAX_NAME_LEN 30

#define COLOURS 10
#define MIN_COL 0
#define MAX_COL (COLOURS-1)
const char *colours[COLOURS] = {"Black", "Grey", "Purple", "Blue", "Green", "Yellow", "Orange", "Red", "Pink", "White"};

#define MIN_LEN 20.0
#define MAX_LEN 7000.0

#define MIN_WT 15.0
#define MAX_WT 500.0

int iRand(int min, int max);             // return random int in [min, max] inclusively
double dRand(double dmin, double dmax);  // return random double in [dmin, dmax] inclusively
void nameRand(char s[MAX_NAME_LEN+1]);   // set s to a random string of lowercase letters


int main(int argc, char **argv){

    if (argc < 3 || atoi(argv[2]) <1 || atoi(argv[2])>atoi(argv[1]) ) {
        fprintf(stderr, "Please rerun\nUsage: %s <num_of_birds> <num_of_groups>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    int birds= atoi(argv[1]);
    int groups= atoi(argv[2]);
    char name[MAX_NAME_LEN+1];

    printf("%d %d\n", birds, groups);

    srand(birds*groups);     // keeping the same data output for each value birds*groups
    for (int i=0; i<birds; i++) {
        nameRand(name);
        printf("%s %s %.2lf %.2lf\n",
            name, colours[iRand(MIN_COL, MAX_COL)], 
            dRand(MIN_LEN, MAX_LEN), dRand(MIN_WT, MAX_WT) );
    }
    return 0;
}
  

// return random int in [min, max] inclusively
int iRand(int min, int max) {
    return min + rand()%(max-min+1);
}

// return random double in [dmin, dmax] inclusively
#define SCALE 1000.0
double dRand(double dmin, double dmax) {
    assert (dmin>0 && dmax>dmin && dmax*SCALE < INT_MAX);
    int min= (int) (dmin*SCALE), max= (int) (dmax*SCALE);
    return iRand(min, max)/SCALE;
}

// set s to a random string of lowercase letters
void nameRand(char s[MAX_NAME_LEN+1]) {
    int i, len= iRand(MIN_NAME_LEN, MAX_NAME_LEN);
    for (i=0; i<len; i++) {
        s[i]= iRand(MIN_LETTER, MAX_LETTER);
    }
    s[i]= '\0';
}

