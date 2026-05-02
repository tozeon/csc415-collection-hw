/**************************************************************
* Class:  CSC-415-01 Spring 2023
* Name: Tim Lor
* Student ID: 921465737
* GitHub ID: tulXoro
* Project: Assignment 4 – Word Blast
*
* File: Lor_Tim_HW4_main.c
*
* Description: Finds the frequency of words equal to or greater
*				than the length of 6 using threads on a file.
*
**************************************************************/
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>

#include <string.h>

// Number of possible unique words
// Credit:
// http://hci574.blogspot.com/2010/02/
// counting-unique-words-in-tolstoys-war.html
// Although it is only tailored for war and peace.
#define BOOK_LEN 20465

// Possible word length
#define WORD_LEN 12

// You may find this Useful
char * delim = "\"\'.“”‘’?:;-,—*($%)! \t\n\x0A\r";


typedef struct word {
	char* name;
	unsigned int count;
	
	// We will give each word a mutex lock so that
	// we don't need to lock the entire array to
	// increment a single word
	pthread_mutex_t lock;
} word;
word words[BOOK_LEN];
int wordsIndex = 0;

// We should probably have a lock
// so that we can safely add a word
// to the array though.
pthread_mutex_t arrayLock;

int file;

// used so we can divide the file into sections
size_t chunk;

void* countWords() {
	char* buffer = malloc(chunk);
	
	read(file, buffer, chunk);
		
	char* tokens;

	int result = 1;

	// continuiously take input with our delim
	while(tokens = strtok_r(buffer, delim, &buffer)) {
		if(strlen(tokens) >= 6) {
			// search for entry
			for(int i=0; i<wordsIndex; ++i) {
				result = strcasecmp(words[i].name, tokens);
				
				// if we found the entry
				if(!result) {
				// We should make sure we don't get interrupted
				// while we increase the counter
					pthread_mutex_lock(&words[i].lock);

					++words[i].count;

					pthread_mutex_unlock(&words[i].lock);
					break;
				}
			}

			// we must make sure we don't create
			// a duplicate entry so we will
			// skip the rest of the loop.
			if(!result) continue;

			// We need to make sure we aren't interrupted when
			// adding a new entry to our array
			pthread_mutex_lock(&arrayLock);
			
			// We need to init our mutex for every word
			pthread_mutex_init(&words[wordsIndex].lock, NULL);
			strcpy(words[wordsIndex].name, tokens);
			
			// default the count cause we found an entry to add
			words[wordsIndex].count = 1;
			
			++wordsIndex;
			pthread_mutex_unlock(&arrayLock);
		}
	
	}
}


int main (int argc, char *argv[])
    {
    //***TO DO***  Look at arguments, open file, divide by threads
    //             Allocate and Initialize and storage structures


	// Fill our array with entries
	for(int i = 0; i<BOOK_LEN; ++i) {
		words[i].name = malloc(WORD_LEN);
		words[i].count = 0;
	}

	unsigned int numThreads = strtol(argv[2], NULL, 10);

	file = open(argv[1], O_RDONLY);
	
	// We will init our array lock because this is probably the best
	// time to do so
	pthread_mutex_init(&arrayLock, NULL);

	off_t fileSize = lseek(file, 0, SEEK_END);
	lseek(file, 0, SEEK_SET);
	chunk = fileSize/numThreads;

    //******u********************************************************
    // DO NOT CHANGE THIS BLOCK
    //Time stamp start
    struct timespec startTime;
    struct timespec endTime;

    clock_gettime(CLOCK_REALTIME, &startTime);
    //**************************************************************
	// *** TO DO ***  start your thread processing
    //                wait for the threads to finish
	pthread_t threads[numThreads];

	// Start all our threads and afterwards we will wait for them
	// to finish
	for(int i=0; i<numThreads; ++i)
		pthread_create(&threads[i], NULL, countWords, (void*) &i);

	for(int i=0; i<numThreads; ++i)
		pthread_join(threads[i], NULL);
	

    // Sorts the array so we can easily print the top 10 common
	// words
	for(int i=0; i<=wordsIndex; ++i){
		for(int j=i+1; j<=wordsIndex; ++j){
			if(words[i].count < words[j].count) {
				word temp = words[i];
				words[i] = words[j];
				words[j] = temp;
			}
		}
	}

	printf("\n\nWord count on %s with %s thread.\n", argv[1], argv[2]);
	printf("Printing top 10 words with 6 or more characters.\n");

	for(int i=0; i<10; i++) {
		printf("Num %d is %s with count of %d\n", i+1,
					words[i].name,
					words[i].count);
	}


    //**************************************************************
    // DO NOT CHANGE THIS BLOCK
    //Clock output
    clock_gettime(CLOCK_REALTIME, &endTime);
    time_t sec = endTime.tv_sec - startTime.tv_sec;
    long n_sec = endTime.tv_nsec - startTime.tv_nsec;
    if (endTime.tv_nsec < startTime.tv_nsec)
        {
        --sec;
        n_sec = n_sec + 1000000000L;
        }

    printf("Total Time was %ld.%09ld seconds\n", sec, n_sec);
    //**************************************************************


    // ***TO DO *** cleanup
	for(int i = 0; i<BOOK_LEN; i++)
		free(words[i].name);
    }
