/*
   Project     : MiniShell
   Description : This file contains the main function of the MiniShell program.
                 It implements a simple command-line shell that displays a custom
                 prompt, accepts user input, identifies whether the command is
                 built-in or external, and executes it accordingly.
 
                 Built-in commands are executed within the same process, while
                 external commands are executed by creating a child process using
                 fork(). The shell also handles signals like Ctrl+C (SIGINT) and
                 Ctrl+Z (SIGTSTP) to control running processes.
 
   Name        : Sangamesh Kuppast
   Date        : 08/02/2026
 */

#include "header.h"


// Prompt string displayed to the user
char prompt_string[20] = "MiniShell";

char ip_string[50];  //Buffer to store user input command

//Head pointer for linked list (used for jobs or history, if implemented) 
Slist *Head=NULL;

//Variables for process handling
pid_t pid;
int status, stopped_count;

//List of built-in shell commands
char *builtin_commands[] = {"echo", "printf", "read", "cd", "pwd", "pushd", "popd", "dirs", 
	"let", "eval", "set", "unset", "export", "declare", "typeset", "readonly", "getopts", 
	"source", "exit", "exec", "shopt", "caller", "true", "type", "hash", "bind", "help", 
	"fg", "bg", "jobs", "clear", NULL};

//Array to store external commands available in the system 
char *external_commands[153];

int main()
{
	//Getting the external commands from the system and store them
	extract_external_commands(external_commands);

	//Register signal handlers for Ctrl+C and Ctrl+Z
	signal(SIGINT, my_handler);
	signal(SIGTSTP, my_handler);
	signal(SIGCHLD, my_handler);   //Can be used for background process handling
	
    //clear the terminal screen at startup
    system("clear");

	//Infinite loop to keep the shell running
    while(1)
    {
		//Display the shell prompt
		printf("%s$", prompt_string);
		fflush(stdout);

		//Clear buffer
		memset(ip_string, 0, sizeof(ip_string));

		//Read input from the user
		scanf("%[^\n]", ip_string); 
		getchar();			// Consume the leftover newline character

		//If user types "clear", clear the screen
		if(strcmp(ip_string,"clear")==0)
		{
			system("clear");
			continue;
		}

		//If empty command is entered, skip and show prompt again
		if(strlen(ip_string) == 0)
			continue;
		
		//Validate and pre-process the input command
		if(scan_input(prompt_string, ip_string) != 0)
			continue;

		//Extract the command name from the input string
		char *command = get_command(ip_string);
		if(command == NULL)
			continue;
		
		//Check whether the command is built-in or external
		int cmd_result = check_command_type(command);
		if(cmd_result == BUILTIN)
		{
			//Execute built-in command directly
			execute_internal_command(ip_string);
		}
		else if(cmd_result == EXTERNAL)
		{
			//Create a child process to execute external command
			pid = fork();
			if(pid == 0)
			{
				//In child process: restore default signal behavior
				signal(SIGINT, SIG_DFL);
				signal(SIGTSTP, SIG_DFL);
				signal(SIGCHLD, SIG_DFL);

				//Execute the external command
				execute_external_command(ip_string);
				exit(0);
			}
			else if(pid > 0)
			{
				//In parent process: wait for child to finish or stop
				waitpid(pid, &status, WUNTRACED);
				pid = 0;
			}
			else 				//Fork failed
			{
				perror("fork");
				exit(0);
			}
		}
		else		//If command is neither built-in nor external
			printf("%s: Command not found\n",ip_string);	
	}
	
	return 0;
}