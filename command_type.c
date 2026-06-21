#include "header.h"

//Extern declarations for built-in and external command lists
extern char *builtin_commands[];
extern char *external_commands[153];

/*
This function checks whether the given command belongs to the list of 
built-in commands or the list of external commands. It compares the 
input command string with each entry in both lists and returns the 
appropriate type.
*/
int check_command_type(char *command)
{
	int i = 0;

	//Check in the built-in commands list
	while(builtin_commands[i] != NULL)
	{
		if(strcmp(command, builtin_commands[i]) == 0)
			return BUILTIN;
		
		i++;
	}
	i = 0;			//Reset index to check in external commands list

	//Check in the external commands list
	while(external_commands[i] != NULL)
	{
		if(strcmp(command, external_commands[i]) == 0)
			return EXTERNAL;

		i++;
	}

	//Command not found in either list
	return NO_COMMAND;
}