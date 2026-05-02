/**************************************************************
* Class:  CSC-415-0# Spring 2023
* Name: Tim Lor
* Student ID: 921465737
* GitHub Name: tulXoro
* Project: Assignment 1 – Command Line Arguments
*
* File: Lor_Tim_HW1_main.c
*
* Description:
*
**************************************************************/

#include <stdio.h>

int main(int argc, const char* args[]) {
	
	/**
	 * Let's print out the number of arguments so we know 
	 * how many args we are dealing with.
	 */
	printf("  Total number of arguments: %d\n", argc);

	// unsigned integer because argument count can't be 0
	for(unsigned int i = 0; i < argc;i++) {
		printf("  Arg [%i]: %s\n", i, args[i]);
	}
}


