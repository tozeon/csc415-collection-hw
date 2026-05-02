/**************************************************************
* Class:  CSC-415-01 Spring 2023
* Name: Tim Lor
* Student ID: 921465737
* GitHub UserID: tulXoro
* Project: Assignment 5 – Buffered I/O
*
* File: b_io.c
*
* Description: Reads files using a buffer. Implemented
*			three functions to help achieve this.
*
**************************************************************/
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>

#include "b_io.h"
#include "fsLowSmall.h"

#define MAXFCBS 20	//The maximum number of files open at one time

// This structure is all the information needed to maintain an open file
// It contains a pointer to a fileInfo strucutre and any other information
// that you need to maintain your open file.
typedef struct b_fcb
	{
	fileInfo * fi;	//holds the low level systems file info

	// Add any other needed variables here to track the individual open file
	
	char* buff; // local buffer for each file
	int buffIndex;
	int bytes; // number of bytes transferred

	} b_fcb;
	
//static array of file control blocks
b_fcb fcbArray[MAXFCBS];

// Indicates that the file control block array has not been initialized
int startup = 0;	

// Method to initialize our file system / file control blocks
// Anything else that needs one time initialization can go in this routine
void b_init ()
	{
	if (startup)
		return;			//already initialized

	//init fcbArray to all free
	for (int i = 0; i < MAXFCBS; i++)
		{
		fcbArray[i].fi = NULL; //indicates a free fcbArray
		}
		
	startup = 1;
	}

//Method to get a free File Control Block FCB element
b_io_fd b_getFCB ()
	{
	for (int i = 0; i < MAXFCBS; i++)
		{
		if (fcbArray[i].fi == NULL)
			{
			fcbArray[i].fi = (fileInfo *)-2; // used but not assigned
			return i;		//Not thread safe but okay for this project
			}
		}

	return (-1);  //all in use
	}

// b_open is called by the "user application" to open a file.  This routine is 
// similar to the Linux open function.  	
// You will create your own file descriptor which is just an integer index into an
// array of file control blocks (fcbArray) that you maintain for each open file.  
// For this assignment the flags will be read only and can be ignored.

b_io_fd b_open (char * filename, int flags)
	{
	if (startup == 0) b_init();  //Initialize our system

	// We must grab the info about the file we want to read
	// and create our file descriptor which also helps us
	// keep track of each file opened. When we encounter
	// any error, we'll exit the function with a negative
	// number to indicate we weren't successful.
	fileInfo* fInf = GetFileInfo(filename);
	
	if (fInf == NULL) return -1;

	b_io_fd fd = b_getFCB();
	if (fd == -1) return -2;

	fcbArray[fd].fi = fInf;

	if (!(fcbArray[fd].buff = malloc(B_CHUNK_SIZE)))
		return -3;
	
	fcbArray[fd].bytes = 0;

	// At the end, we can return the file descriptor to tell
	// the caller that we have finished and give them the file
	// descriptor for the name of this file.
	return fd;
	}



// b_read functions just like its Linux counterpart read.  The user passes in
// the file descriptor (index into fcbArray), a buffer where thay want you to 
// place the data, and a count of how many bytes they want from the file.
// The return value is the number of bytes you have copied into their buffer.
// The return value can never be greater then the requested count, but it can
// be less only when you have run out of bytes to read.  i.e. End of File	
int b_read (b_io_fd fd, char * buffer, int count)
	{
		
	if (startup == 0) b_init();  //Initialize our system

	// check that fd is between 0 and (MAXFCBS-1)
	if ((fd < 0) || (fd >= MAXFCBS))
		{
		return (-1); 					//invalid file descriptor
		}

	// and check that the specified FCB is actually in use	
	if (fcbArray[fd].fi == NULL)		//File not open for this descriptor
		{
		return -1;
		}	

	// If count gives us a number that we can't read, then we should
	// leave the program
	if (count <= 0) return count;
	

	// When the amount transferred + the count requested exceeds
	// file size, we should make sure that the amount we want to
	// read is whatever remains in the file (everything we haven't
	// committed).
	if ((fcbArray[fd].bytes + count) > fcbArray[fd].fi->fileSize)
		count = fcbArray[fd].fi->fileSize - fcbArray[fd].bytes;	

	LBAread(fcbArray[fd].buff, 1,
		fcbArray[fd].fi->location +fcbArray[fd].bytes / B_CHUNK_SIZE);	
	
	int copied = 0;

	// Check if we can evenly chunk sized bytes into their
	// buffer
	if (!(B_CHUNK_SIZE - fcbArray[fd].bytes % B_CHUNK_SIZE))
		{
		// When the requested amount is less the amount of times
		// we can divide into the chunk, we will give them that
		// amount
		if (count <= B_CHUNK_SIZE - fcbArray[fd].bytes % B_CHUNK_SIZE)
			{
			memcpy(buffer,
				fcbArray[fd].buff + fcbArray[fd].bytes % B_CHUNK_SIZE,
				count);

				fcbArray[fd].bytes += count;
				copied += count;
				return count;
			}
		// Otherwise, just give them what they requested and keep
		// track of it
		memcpy(buffer, 
			fcbArray[fd].buff + fcbArray[fd].bytes % B_CHUNK_SIZE,
			B_CHUNK_SIZE - fcbArray[fd].bytes % B_CHUNK_SIZE);
		copied += B_CHUNK_SIZE - fcbArray[fd].bytes % B_CHUNK_SIZE;
		fcbArray[fd].bytes += B_CHUNK_SIZE - fcbArray[fd].bytes % B_CHUNK_SIZE;
	
		}


	// While we are able to read blocks and copy them into the buffer,
	// we should continiously do so.
	while ((count - copied) >= B_CHUNK_SIZE)
		{
		LBAread(fcbArray[fd].buff, 1,
			fcbArray[fd].fi->location + (fcbArray[fd].bytes / B_CHUNK_SIZE));
		
		memcpy(buffer,
			fcbArray[fd].buff + fcbArray[fd].bytes % B_CHUNK_SIZE,
			B_CHUNK_SIZE);

		fcbArray[fd].bytes += B_CHUNK_SIZE;
		copied += B_CHUNK_SIZE;
		}
		

	// We need to read whatever kind of data that doesn't fill the chunk
	// sized buffer into our buffer. After, we are able to copy the remaining
	// data from our buffer into their buffer
	LBAread(fcbArray[fd].buff, 1, 
		fcbArray[fd].fi->location + (fcbArray[fd].bytes / B_CHUNK_SIZE));
	
	memcpy(buffer, 
		fcbArray[fd].buff + (fcbArray[fd].bytes % B_CHUNK_SIZE), count - copied);
	
	fcbArray[fd].bytes += (count - copied);
	copied += (count - copied);

	return copied;

	}
	


// b_close frees and allocated memory and places the file control block back 
// into the unused pool of file control blocks.
int b_close (b_io_fd fd)
	{
	free(fcbArray[fd].buff);
	fcbArray[fd].fi = NULL;
	return 0;
	}
	
