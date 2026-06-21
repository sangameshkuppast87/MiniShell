#include "header.h"

/*
This function reads a list of external commands from a text file 
("text_file.txt") and stores each command into the external_commands 
array. Each line in the file is considered as one command. Memory is 
dynamically allocated for each command string.
*/
void extract_external_commands(char *external_commands[153])
{
	char ch;			//Character buffer for reading file
	char command[100];  //Temporary buffer to store one command

	//Open the file containing external commands
	int fd = open("text_file.txt", O_RDONLY);
	if(fd < 0)
	{
		perror("open");    //print the system error message.
		return;
	}
	
	//Read up to 152 commands from the file
	for(int i = 0; i < 152; i++)
	{
		int j = 0;
		size_t r=read(fd, &ch, 1);	   //Read the first character of the command
		if(r != 1)
			break;					   //Stop if end of file or read error 
		
		//Read characters until newline or buffer limit is reached
		while(ch != '\n' && j < 99)
		{
			command[j++] = ch;
			if(read(fd, &ch, 1) != 1)
				break;
		} 
	
		//Null-terminate the command string
		command[j-1] = '\0';

		//Allocate memory and store the command in the array
		external_commands[i] = malloc(strlen(command) + 1);
		strcpy(external_commands[i], command);
	}

	//Mark the end of the external commands list
	external_commands[152] = NULL;

	//Close the file
	close(fd);
}