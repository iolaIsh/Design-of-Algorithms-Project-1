/*
 * Starter file for Assignment 1 Part 1
 *
 * Created for COMP20007 Design of Algorithms 2025
 * Template written by Danielle Jayanthy <d.jayanthy@unimelb.edu.au>
 * Implementation by Ishnaa Goenka
 * Compile with gcc -Wall -g -o birds birds.c -lm
 */

 #include <stdio.h>
 #include <stdlib.h>
 #include <assert.h>
 #include <string.h>
 #include <math.h>
 #include <float.h>
 
 #define MAXBIRDNAME 50
 #define COLOURS 10
 #define MAXITERS 50
 
 /* This struct stores all relevant information about a bird */
 typedef struct birdData {
     char *name;
     char *colour;
     double bodyLength;
     double weight;
     int group;
     int origIndex;
 } bird;
 
 /*
  * Recall, these are called function prototypes and they declare the function
  * names, argument types and return types that will be implemented in this file.
  */
 
 /* Reads in bird data from stdin */
 void readBirds(bird** birds, int* numBirds, int* numGroups);
 
 /* free all of the stored data */
 void freeBirds(bird* birds, int numbirds);
 
 /* Print out the list of birds and their groups */
 void printBirds(bird* birds, int numBirds);
 
 /* Initialise the first three birds as the group centres*/
 void initGroups(bird* birds, int numGroups, int* centres);
 
 /* Assign birds to the nearest centre */
 void assignGroups(bird** birds, int* centres, int numBirds, int numGroups);
 
 /* Calculate the new centre of each group */
 void calcMeans(bird* birds, int** centres, int numBirds, int numGroups);
 
 /* Calculate the distance between two birds */
 double birdDistance(bird bird1, bird bird2);
 
 /* Calculate the squared distance */
 double squaredDist(double num1, double num2);
 
 /* Convert colour to a number for distance measures */
 int col2num(char* colour);

 /* The following functions are comparison functions. They determine how to order two bird attributes. */
 int compGroup(const void *a, const void *b);
 int compCol(const void* a, const void* b);
 int compWt(const void *a, const void *b);
 int compLen(const void *a, const void *b);
 int compName(const void *a, const void *b);
 
 /* This function finds the midpoint of a single group of birds */
 void findMidpoints(bird* birds, int* centres, int numBirds, int numGroups);
 
 /* This function calculates the midpoints for each group of birds */
 void calcMeds(bird* birds, int* centres, int numBirds, int numGroups);
 void calcMeds2(bird* birds, int* centres, int numBirds, int numGroups);

 
 /* These are our two functions of interest. They are described further in the spec */
 int B_averages(bird* birds, int numBirds, int numGroups);
 int C_midpoints(bird* birds, int numBirds, int numGroups);
 
  // Global Variable for counting operations
  int operationCount = 0;
 /*
  * This is the main function, which is the entry point to your program.
  *
  * Recall that argc is the number of command line arguments, and argv
  * is an array of those arguments (an array of pointers to null terminated
  * strings).
  */

   /*--------- FILL IN  ---------*/
 int main(int argc, char **argv){
     int numBirds, numGroups;
     bird *birds; // initisalise to NUll? 

     // to check valid method provided by input or print error message
     if (argc < 2) {
        fprintf(stderr, "Usage: %s <method> (B for Blake's Averages, C for Cynthia's Midpoints)\n", argv[0]);
        return 1;
    }
 
     // read in the birds
     readBirds(&birds, &numBirds, &numGroups);
     
     // no birds =( 
    if (numBirds == 0) {
        printf("No birds input.\n");
        return 1;
    }
 
     // We cannot have more groups than birds
     if (numBirds < numGroups) {
        printf("Invalid Data.\n");
        return 1;
    }
 
     // what method are we using?
     // remember that we use "B" to indicate Blake's averages and "C" for Cynthia's midpoints.
     // We run the program with ./birds <method> < <input> > <output>
    if (strcmp(argv[1], "B") == 0) {
		operationCount = 0;
        B_averages(birds, numBirds, numGroups);
    } else if (strcmp(argv[1], "C") == 0) {
		operationCount = 0;
        C_midpoints(birds, numBirds, numGroups);
    } else {
        printf("Invalid method.\n");
        return 1;
    }
 
     // print the birds
     printBirds(birds, numBirds);
 
     // free the bird list
     freeBirds(birds, numBirds);
 
     return 0;
 }

/* ------------------ PROVIDED FUNCTIONS -------------------- */

/* This function requires the birds to be sorted by group */
/* This function calculates the medians for each group */
void calcMeds(bird* birds, int* centres, int numBirds, int numGroups) {
	int birdStart = 0;
	for(int i = 0; i < numBirds; i++){
		// find where the first group starts and ends 
		if(i > 0 && birds[i].group != birds[i - 1].group) {
			// find the midpoint for that group
			findMidpoints(birds + birdStart, &centres[birds[i - 1].group], i - birdStart, numGroups);
			// store the new centre index
			centres[birds[i - 1].group] += birdStart;
			birdStart = i;
		}
		// same as before but for the last group
		if(i == numBirds - 1) {
			findMidpoints(birds + birdStart, &centres[birds[i].group], i - birdStart + 1, numGroups);
			centres[birds[i].group] += birdStart;
		}
	}
}

void calcMeds2(bird* birds, int* centres, int numBirds, int numGroups) {
    for (int g = 0; g < numGroups; g++) {
        int count = 0;
        //int groupStart = -1;
        //int groupEnd = -1;

        // Find the start and end indices of birds in group g
        for (int i = 0; i < numBirds; i++) {
            if (birds[i].group == g) {
                count++;
            }
        }
        if (count == 0) {
            continue;
        }
        bird *temp = malloc(count * sizeof(bird));\
        if (temp == NULL) {
            fprintf(stderr, "Memory allocaion error in calcMeds2.\n");
            exit(EXIT_FAILURE);
        }
        int idx = 0;
        for (int i = 0; i < numBirds; i++) {
            if (birds[i].group == g) {
                temp[idx++] = birds[i];
            }
        }
        int tempCentre;
        findMidpoints(temp, &tempCentre, count, numGroups);
        
        //for (int i = 0; i < numBirds; i++) {
            //if (birds[i].group == g && strcmp(birds[i].name, temp[tempCentre].name) == 0) {
                //centres[g] = i;
                //break;
            //}
        //}
        centres[g] = temp[tempCentre].origIndex;
        free(temp);
    }
}



/* As before, the following functions simply compare two attributes and return a number, indicating order */
int compGroup(const void *a, const void *b) {
	bird *b1 = (bird *) a;
	bird *b2 = (bird *) b;
	return b1->group - b2->group;
}

int compCol(const void* a, const void* b) {
	bird *b1 = (bird *) a;
	bird *b2 = (bird *) b;
	int c1 = col2num(b1->colour);
	int c2 = col2num(b2->colour);
	return c1 - c2;
}

int compWt(const void *a, const void *b) {
	bird *b1 = (bird *) a;
	bird *b2 = (bird *) b;
	if (b1->weight < b2->weight)
         return -1;
    if (b1->weight > b2->weight)
         return 1;
    return 0;
}

int compLen(const void *a, const void *b) {
	bird *b1 = (bird *) a;
	bird *b2 = (bird *) b;
	if (b1->bodyLength < b2->bodyLength)
         return -1;
    if (b1->bodyLength > b2->bodyLength)
         return 1;
    return 0;
}

int compName(const void *a, const void *b) {
	bird *b1 = (bird *) a;
	bird *b2 = (bird *) b;
    return strcmp(b1->name, b2->name);
}

// Pre-condition birds sorted by colour.
// Return: First bird colour with maximum occurrences.
char *modeColourCount(bird* birds, int numBirds) {
	if(numBirds == 0){
		// No birds =(
		return NULL;
	}
	char *currentColour = NULL;
	int currentCount = 0;
	char *modeColour = NULL;
	int modeCount = 0;

	for(int i = 0; i < numBirds; i++){
		// initially, just take the colour of the first bird
		if(currentColour == NULL) {
			currentCount = 1;
			currentColour = birds[i].colour;
			modeColour = birds[i].colour;
			modeCount = currentCount;
		// if we have found a new colour (not the same as the previous), reset
		} else if (strcmp(birds[i].colour, currentColour) != 0){
			currentCount = 1;
			currentColour = birds[i].colour;			
		} else {
			// We want the most frequent colour. This code finds the longest consecutive sequence of a colour.
			currentCount++;
			if(currentCount > modeCount) {
				modeColour = birds[i].colour;
				modeCount = currentCount;
			}
		}
	}
	return modeColour;
}


// initialise the groups
void initGroups(bird* birds, int numGroups, int* centres) {
	for (int i = 0; i<numGroups; i++) {
		(centres)[i] = i;
		(birds)[i].group = i;
	}
}

// calculate the squared difference between two points 
double squaredDist(double num1, double num2) {
	return (num1-num2)*(num1-num2);
}

/* Given a colour, finds a number to associate with it. 
Colours are organised by similarity to each other (white is farthest from black for example). */
int col2num(char* colour) {
    // List of colours
    const char *arr[COLOURS] = {"Black", "Grey", "Purple", "Blue", "Green", "Yellow", "Orange", "Red", "Pink", "White"};
    for (int i=0; i<COLOURS; i++) {
        // Find the colour we have in the list
        if (strcmp(arr[i], colour)==0){
            return i;
        }
    }
    return 0;
}

/* Calculates the euclidian distance between two birds */
double birdDistance(bird bird1, bird bird2) {
	return sqrt(squaredDist(col2num(bird1.colour), col2num(bird2.colour)) + squaredDist(bird1.bodyLength, bird2.bodyLength) + squaredDist(bird1.weight, bird2.weight));
}


/* ------------------ IMPLEMENT THE FOLLOWING FUNCTIONS from skeleton -------------------- */

/* This function assigns birds to their nearest group centre */
void assignGroups(bird** birds, int* centres, int numBirds, int numGroups) {
	// hint use the birdDistance function
    for (int i = 0; i < numBirds; i++) {
        double minDistance = DBL_MAX;
        int bestGroup = -1;

        for (int j = 0; j < numGroups; j++) {
            double distance = birdDistance((*birds)[i], (*birds)[centres[j]]);
			operationCount++;

        
            if (distance < minDistance) {
                minDistance = distance;
                bestGroup = j;
            }
        }

        (*birds)[i].group = bestGroup;
    }
}

void calcMeans(bird* birds, int** centres, int numBirds, int numGroups) {
	double sumColours[numGroups], sumWeights[numGroups], sumLengths[numGroups], groupCounts[numGroups];
	// initialise arrays
    for (int j = 0; j < numGroups; j++) {
        sumColours[j] = 0.0;
        sumWeights[j] = 0.0;
        sumLengths[j] = 0.0;
        groupCounts[j] = 0.0;
    }

	// calculate the total sum of each group for each category (use col2num to convert colour to a number)
    for (int i = 0; i < numBirds; i++) {
        int grp = birds[i].group;
        sumColours[grp] += col2num(birds[i].colour);
        sumWeights[grp] += birds[i].weight;
        sumLengths[grp] += birds[i].bodyLength;
        groupCounts[grp] += 1;
    }
	
	// This point calculated cannot be outside the dataset.
	for (int j=0;j<numGroups;j++) {
		double minDist = 0;
		double curDist = 0;
		double meanCol=0, meanWt=0, meanLen=0;

		// calculate the mean of each group
        if (groupCounts[j] > 0) {
            meanCol = sumColours[j] / groupCounts[j];
            meanWt = sumWeights[j] / groupCounts[j];
            meanLen = sumLengths[j] / groupCounts[j];
        }

		// find the points in the dataset closest to each calculated centre, and set that as the new centre.
		for (int i=0; i < numBirds; i++) {
			operationCount++;
			curDist= sqrt(squaredDist(meanCol, col2num(birds[i].colour)) + squaredDist(meanLen, birds[i].bodyLength) + squaredDist(meanWt, birds[i].weight));
			if (i==0){
				minDist = curDist;
				(*centres)[j] = i;
			} else if (curDist < minDist) {
				minDist = curDist;
				(*centres)[j] = i;
			}
		}
	}
}

/* This function finds the midpoint (in all three of colour, length and height) for a single group */
void findMidpoints(bird* birds, int* centres, int numBirds, int numGroups) {

	// First, sort by colour
	qsort(birds, numBirds, sizeof(bird), compCol);

	// find the most common colour for this group
	char *modeColour = modeColourCount(birds, numBirds);

	// next, sort by length
	// hint use qsort
    qsort(birds, numBirds, sizeof(bird), compLen);

	// find the median length
	// remember the median is the middle number
    // if there is an even number of birds, we define the median as the higher 
    // value among the two values in the middle
	double medLen;
    if (numBirds % 2 == 0) {
        medLen = birds[(numBirds / 2)].bodyLength;
    } else {
        medLen = birds[numBirds / 2].bodyLength;
    }

	// finally, sort by weight
    qsort(birds, numBirds, sizeof(bird), compWt);

	// find the median weight
	double medWt;
    if (numBirds % 2 == 0) {
        medWt = birds[(numBirds / 2)].weight;
    } else {
        medWt = birds[numBirds / 2].weight;
    }
	
	// reset the sorting to the original order (alphabetically by name)
    qsort(birds, numBirds, sizeof(bird), compName);

	// This point calculated cannot be outside the dataset, so let us find the point closest to the set of medians above
	//double minDist = 0;
	//double curDist = 0;
    int bestIndex = 0;

	double minDist = sqrt(
        squaredDist(col2num(modeColour), col2num(birds[0].colour)) +
        squaredDist(medLen, birds[0].bodyLength) +
        squaredDist(medWt, birds[0].weight)
	);

	for (int i = 0; i < numBirds; i++) {
		operationCount++;
		double curDist= sqrt(
            squaredDist(col2num(modeColour), col2num(birds[i].colour)) + 
            squaredDist(medLen, birds[i].bodyLength) + 
            squaredDist(medWt, birds[i].weight)
        );
		if (curDist < minDist) {
            minDist = curDist;
            bestIndex = i;
		}
	}
    *centres = bestIndex;
}



int B_averages(bird* birds, int numBirds, int numGroups) {
	int counter = 0;
	// allocate space for the central points of each group
    int *centres = malloc(numGroups *sizeof(int));
    if (centres == NULL) {
        fprintf(stderr, "Memory allocation error for centres.\n");
        exit(EXIT_FAILURE);
    }

	// store the past centres to check change
    int *oldCentres = malloc(numGroups *sizeof(int));
    if (oldCentres == NULL) {
        fprintf(stderr, "Memory allocation error for old centres.\n");
        free(centres); // DO ASSERT HERE ******************************************************************
        exit(EXIT_FAILURE);
    }

	// initialise the groups
    initGroups(birds, numGroups, centres);

	// keep track of changes 
	//count how many iterations there are
    int changed = 1;

	// for each bird, assign them to the nearest group centre
    assignGroups(&birds, centres, numBirds, numGroups);

	// main loop...
    while (changed && counter < MAXITERS) {
		// store the previous centres 
        for (int i = 0; i < numGroups; i++) {
            oldCentres[i] = centres[i];
        }

		// Calculate the means for each group
        calcMeans(birds, &centres, numBirds, numGroups);

		// Assign each bird to its closest group centre.
        assignGroups(&birds, centres, numBirds, numGroups);

		// check if any of the centres have changed. 
        changed = 0;
        for (int i = 0; i < numGroups; i++) {
            if (oldCentres[i] != centres[i]) {
                changed = 1;
                break;
            }
        }
    
        counter++;
    }

    fprintf(stderr, "method B, n=%d g=%d, distanceOps=%d, iters=%d\n\n",
        numBirds, numGroups, operationCount, counter);
    
    // Free allocated memory
    free(centres);
    free(oldCentres);

	// print the number of operations
	// Free any allocated memory

	return 0;
}


int C_midpoints(bird* birds, int numBirds, int numGroups) {
	// keep track of changes
	//count how many iterations there are
	int counter = 0;
	int changed = 1;

	// allocate space for the central points of each group
    int *centres = malloc(numGroups * sizeof(int));
    if (centres == NULL) {
        fprintf(stderr, "Memory allocation error for centres.\n");
        exit(EXIT_FAILURE);
    }

	// store the past centres to check change
    int *prevCentres = malloc(numGroups * sizeof(int));
    if (prevCentres == NULL) {
        fprintf(stderr, "memory allocation error for prevCentres.\n");
        free(centres);
        exit(EXIT_FAILURE);
    }

	// initialise the groups
    initGroups(birds, numGroups, centres);

	// for each bird, assign them to the nearest group centre
    assignGroups(&birds, centres, numBirds, numGroups);

	// main loop
    while (changed && counter < MAXITERS) {
        // save the current group centres
        for (int i = 0; i < numGroups; i++) {
            prevCentres[i] = centres[i];
        }

        // need to sort by groups for the median calculation
        //qsort(birds, numBirds, sizeof(bird), compGroup);

        // calculate the medians for each group
        calcMeds2(birds, centres, numBirds, numGroups);

        // assign each bird to its nearest group centre
        assignGroups(&birds, centres, numBirds, numGroups);

        // check if any of the centres have changed.
        changed = 0;
        for (int i = 0; i < numGroups; i++) {
            if (prevCentres[i] != centres[i]) {
                changed = 1;
                break;
            }
        }
        counter++;
    }

	// reset the sort order to the original order
    qsort(birds, numBirds, sizeof(bird), compName);

	// count the number of operations
	fprintf(stderr, "method C, n=%d g=%d, distanceOps=%d, iters=%d\n\n",
		numBirds, numGroups, operationCount, counter);
        //fprintf(stderr, "method C, %d birds with %d groups, %d operations total over %d iterations\n", 
            //numBirds, numGroups, operationCount, counter);
	
    // free any allocated memory
    free(centres);
    free(prevCentres);

	return 0;
}

/* Read in the birds */
void readBirds(bird **birds, int *numBirds, int* numGroups){
	double nextWeight, nextLength;
	char nextName[MAXBIRDNAME], nextColour[COLOURS];

	/* Read number of strings to store. */
	if (scanf("%d %d", numBirds, numGroups) != 2) {
		fprintf(stderr, "Error in values of reading number of birds and groups.\n");
		exit(EXIT_FAILURE);
	}
	
	/* Allocate space for the array of birds. */
	*birds = malloc((*numBirds) * sizeof(bird));
	if (*birds == NULL) {
		fprintf(stderr, "Memory allocation error for birds array is null.\n");
		exit(EXIT_FAILURE);
	}
	
	/* For each bird, allocate space for it
		and read all the features in. */
	for (int i=0; i < *numBirds; i++) {
		// reading one line with name, colour, weight, body length
		// example: Australasian_Swamphen Blue 1310 51
		if (scanf("%s %s %lf %lf", nextName, nextColour, &nextWeight, &nextLength) != 4) {
			fprintf(stderr, "Error in reading bird data.\n");
			exit(EXIT_FAILURE);
		}

		// Allocate and copy the birds name
		(*birds)[i].name = malloc(strlen(nextName) + 1);
		if ((*birds)[i].name == NULL) {
			fprintf(stderr, "Memory allocation error for bird's name.\n");
			exit(EXIT_FAILURE);
		}
		strcpy((*birds)[i].name, nextName);

		// Allocate and copy birds colour 
		(*birds)[i].colour = malloc(strlen(nextColour) + 1);
		if ((*birds)[i].colour == NULL) {
			fprintf(stderr, "Memory allocation error for bird's colour.\n");
			exit(EXIT_FAILURE);
		}
		strcpy((*birds)[i].colour, nextColour);
		
		 // copying the weight, bodylength (doubles value)
		(*birds)[i].weight = nextWeight;
		(*birds)[i].bodyLength = nextLength;
		// initialising group to 0 for clustering algorithm
		(*birds)[i].group = 0;
        (*birds)[i].origIndex = i;
	}
}

/* free the bird list */
void freeBirds(bird *birds, int numBirds){
	
	/* free all allocated space */
	assert(birds != NULL);

	for (int i = 0; i < numBirds; i++) {
		if (birds[i].name != NULL) {
			free(birds[i].name);
			birds[i].name = NULL;
		}

		if (birds[i].colour !=NULL) {
			free(birds[i].colour);
			birds[i].colour = NULL;
		}
	}
	free(birds);
}

/* Print out all of the birds */
void printBirds(bird* birds, int numBirds) {
	// print out the birds

	// looping through each bird in the array
	for (int i = 0; i < numBirds; i++) {
		printf("%s %s %.6f %.6f Group: %d \n",
		birds[i].name,
		birds[i].colour,
		birds[i].weight,
		birds[i].bodyLength,
		birds[i].group);
	
	}
}

/* =====================================================================
   This skeleton/program is compiled by the comp20007 teaching team,
   the university of Melbourne.
   Last Updated: 24/02/2025
   ================================================================== */
