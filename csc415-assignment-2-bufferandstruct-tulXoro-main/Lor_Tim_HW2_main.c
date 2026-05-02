/**************************************************************
* Class:  CSC-415-01 Spring 2023
* Name: Tim Lor
* Student ID: 921465737
* GitHub Name: tulXoro
* Project: Assignment 2 – Stucture in Memory and Buffering
*
* File: Lor_Tim_HW2_main.c
*
* Description: A program to demonstrate memory allocation,
* 		structures, and buffers.
*
**************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assignment2.h>

void hexdump(char* buf, int len);

int main(int argc, char* args[]) {
		
	personalInfo* pInf;
	pInf = malloc(sizeof(personalInfo));
	
	pInf->firstName = args[1];
	pInf->lastName = args[2];
	pInf->studentID = 921465737;
	pInf->level = JUNIOR;
	pInf->languages = KNOWLEDGE_OF_JAVA | KNOWLEDGE_OF_R |
		KNOWLEDGE_OF_CPLUSPLUS | KNOWLEDGE_OF_HTML |
		KNOWLEDGE_OF_JAVASCRIPT | KNOWLEDGE_OF_PYTHON |
		KNOWLEDGE_OF_MIPS_ASSEMBLER | KNOWLEDGE_OF_SQL;
	strcpy(pInf->message, args[3]);

	
	// After populating all necessary fields, we will
	// get the value that results from writePersonInfo()
	// and if it is something other than 0, just return it.
	int wPInfo = writePersonalInfo(pInf);

	if(wPInfo) return wPInfo;		
	
	// The plan is to add chunks of the string into the
	// buffer so we need to initialize our variables here
	char* buffer = malloc(BLOCK_SIZE);
	const char* next = getNext();
	
	int index = 0;

	while(next) {

		// assume we can just add the next string
		// with no overflow
		if(index+strlen(next)<BLOCK_SIZE) {
			memcpy(buffer+index, next, strlen(next));
			index+=strlen(next);
		} else {

		// we know that the next string wont fit
		// so we must find where it does fit
		// and add that part
			int temp = BLOCK_SIZE-index;
			memcpy(buffer+index, next, temp);
			commitBlock(buffer);

		// after commiting, we just need to add the
		// remaining next string
			memcpy(buffer, next+temp, 
					strlen(next+temp));

		// here I would have set the index to 0
		// because we reset the buffer, but
		// there is data inside the buffer
		// so we must set the index to that
		// as to not override our existing data
			index = strlen(next+temp);
		}

		next = getNext();
	}

	// Although there are no more strings to add, there
	// may still be strings not committed in the buffer
	// so we should commit any remaining data if we
	// didn't cycle through the block.
	if(index) commitBlock(buffer);

	// Let's free all of our allocated data because we
	// no longer need them when checkIt() is returned.
	free(pInf);
	free(buffer);
	return checkIt();

}


