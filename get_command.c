#include "header.h"

/*
This function extracts the command name from the input string.
It reads characters from the input string until it finds a space 
or the end of the string, allocates memory for the command, and 
copies only the command part into a new string.
*/
char *get_command(char *ip_string)
{
	int length_command = 0;

	//Find the length of the command (up to space or end of string)
	while(ip_string[length_command] != '\0' && ip_string[length_command] != ' ')
		length_command++;

	//Allocate memory for the command string (+1 for null terminator)
	char *command = malloc(length_command + 1);
	if(!command)
		return NULL;
	
	//Copy only the command part from input string
	strncpy(command, ip_string, length_command);
	command[length_command] = '\0';   //Add null terminator to make it a valid C string

	return command;
}