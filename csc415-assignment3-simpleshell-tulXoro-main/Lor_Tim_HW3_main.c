/**************************************************************
* Class:  CSC-415-01 Spring 2023
* Name: Tim Lor
* Student ID: 921465737
* GitHub ID: tulXoro
* Project: Assignment 3 – Simple Shell
*
* File: Lor_Tim_HW3_main.c
*
* Description: A simple shell that executes simple commands
*				such as ls, pw, etc.
*
**************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define BUFFER_SIZE 102

char* buffer;
char* args[BUFFER_SIZE/2];

// This function asks for the user's input
// in the shell and return a status code representing how
// to continue:
// 0 - Exit
// 1 - Continue (ignore input)
// 2 - Run command
int readShell() {
	// Check immediately if we hit the end of a file
	if(feof(stdin)) return 0;

	// We should read the line and pop everything into our
	// args variable
	fgets(buffer, BUFFER_SIZE, stdin);

	// When there is no new line (meaning there are over
	// 102 Characters), consume the input until we do
	if(!strchr(buffer, '\n')) {
		char c;
		while((c = getchar()) != '\n' && c != EOF);
		if(c==EOF) return 0;
	}

	args[0] = strtok(buffer, " \t\r\n\a");

	// We should continue when there are no args
	// and stop the shell when told to
	if(!args[0]) return 1;

	if(!strcmp(args[0], "exit"))
			return 0;
	
	// If this point is reached, we can assume everything
	// ran smoothly, so we should populate our args
	// array
	int i = 0;
	while(args[i])
		args[++i] = strtok(NULL, " \t\r\n\a");

	return 2;
}



int main(int argc, const char* arg[]){

	// Handle the prompt for the user
	// according to this program's
	// args so we can change the prompt
	// or let it default to "> "
	const char* prompt;
	
	if(argc > 1) prompt = arg[1];
	else prompt = "> ";

	// Start the buffer because we will need it to handle
	// input from the user
	buffer = malloc(BUFFER_SIZE);
	if(!buffer)
		printf("/nCouldn't init buffer. Exiting...");

	int res;
	do {
		printf("\n%s", prompt);
		res = readShell(buffer, &args);
		
		// input couldn't be processed so don't
		// do anything
		if(res == 1) continue;
		
		if(res == 0) break;

		int completed;
		pid_t child = fork();
		
		// handle processes according to whether we made
		// a child process
		if(child<0)
			printf("\nThere was an issue that occured.\n");
		else if (child == 0) {
			execvp(args[0], args);

			// Because exec never returns to this function
			// after a process is executed, anything
			// after that function call will only
			// run in the event of an error
			printf("An error has occured with that command\n");
			return 1;
		} else {
			// when we are the parent, wait until
			// child is done, and when they are we can
			// tell the user
			wait(&completed);
			if(WIFEXITED(completed))
				printf("Child %d finished with %d", child, 
						completed);
		}
	

	}while(res);

	printf("\nThank you for using SimpleShell\n");
	free(buffer);
	buffer = NULL;

}

