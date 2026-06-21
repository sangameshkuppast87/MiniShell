#include "header.h"

/*
This function checks whether the user input is trying to change the shell 
prompt using the PS1=<new_prompt> command. If a valid new prompt is provided, it updates the prompt_string. 
It also performs validation to ensure the prompt is not empty and does not 
contain spaces.
*/

int scan_input(char *prompt_string, char *ip_string)
{
	//Check if the input string contains "PS1="
	char *PS = strstr(ip_string, "PS1=");
	if(PS != NULL)
	{
		//If only "PS1=" is given without a new prompt string
		if(strlen(ip_string)==4)
		{
			printf("Error : New prompt string is not passed\n");
			printf("Usage : PS1=<New_Prompt_String>\n");
			return -1;
		}

		//Check if the new prompt string contains any space
		char *space = strchr(ip_string, ' ');
		if(space != NULL)
		{
			printf("Error : The prompt string has the space in it\n");
			printf("Usage : PS1=<New_Prompt_String>\n");
			return -1;
		}
		else
		{
			//Copy the new prompt string (after "PS1=") to prompt_string
			strcpy(prompt_string, ip_string + 4);
			return -1;
		}
	}
	return 0;
}