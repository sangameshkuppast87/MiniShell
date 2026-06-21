#include "header.h"

//Extern variables shared across the shell
extern int stopped_count;
extern char ip_string[50];
extern pid_t pid;
extern int status;
extern char prompt_string[20];
extern Slist *Head;

/*
This function executes external commands entered by the user. It first 
tokenizes the input string into arguments. Then it checks whether the 
command contains pipe ('|'). If no pipe is present, it directly executes 
the command using execvp(). If pipe(s) are present, it calls n_pipe() to 
handle piped command execution.
*/
void execute_external_command(char *ip_string)
{
	//converting the input string[1_D] array to 2_D (argv style) array
	char *args[50];
	int command_count = 0;
	char *token = strtok(ip_string, " ");
	while(token != NULL)
	{
		args[command_count] = malloc(strlen(token) + 1);
		strcpy(args[command_count], token);
		args[command_count][strlen(token)] = '\0';

		token = strtok(NULL, " ");
		command_count++;
	}
	args[command_count] = NULL;			//NULL-terminate argument list

	int i = 0, pipe_present = 0;
	while(args[i] != NULL)
	{
		if(strcmp(args[i], "|") == 0)
		{
			pipe_present = 1;
			break;
		}
		i++;
	}

	if(pipe_present == 0)
	{
		//executing commands without the pipe
		execvp(args[0], args);
	}
	else
	{
		//executing the commands with pipe
		n_pipe(command_count, args);
		fflush(stdout);
	}
}

/*
This function handles execution of multiple commands connected using pipe 
('|'). It creates the required number of pipes and forks processes to 
connect the output of one command to the input of the next command.
*/
int n_pipe(int command_count, char *args[])
{
	int pipe_count = 0;

	//Count number of pipes in the argument list
	for (int i = 0; i < command_count; i++)
		if (strcmp(args[i], "|") == 0)
			pipe_count++;

	int arr[pipe_count];
	int k = 0;

	//Store positions of '|' and replace them with NULL
	for (int i = 0; i < command_count; i++)
	{
		if (strcmp(args[i], "|") == 0)
		{
			arr[k++] = i;
			args[i] = NULL;
		}
	}

	//Validate pipe positions
	if(arr[0] == 0)
	{
		printf("ERROR: '|' shouldn't be present at first\n");
		return -1;
	}

	if(arr[pipe_count - 1] == command_count - 1)
	{
		printf("ERROR: '|' shouldn't be passed as last argument\n");
	}

	for(int i = 1; i < pipe_count; i++)
	{
		if(arr[i] - arr[i - 1] == 1)
		{
			printf("ERROR: '|' Shouldn't be passed consecutively\n");
			return -1;
		}
	}

	int pip[2];
	int indx = 0;

	//Create processes for each command in the pipeline
	for (int i = 0; i <= pipe_count; i++)
	{
		if (i < pipe_count)
			pipe(pip);

		pid = fork();

		if(pid == 0)					//Child process
		{
			if (i < pipe_count)
			{
				//Redirect stdout to pipe write end
				dup2(pip[1], 1);
				close(pip[0]);
				close(pip[1]);
			}

			execvp(args[indx], &args[indx]);
			perror("execvp");
			_exit(1);
		}
		else if(pid > 0)				//Parent process
		{
			if (i < pipe_count)
			{
				//Redirect stdin to pipe read end
				dup2(pip[0], 0);
				close(pip[0]);
				close(pip[1]);
			}

			if (i < pipe_count)
				indx = arr[i] + 1;
		
			wait(NULL);
		}
		else
		{
			perror("ERROR");
			return 0;
		}
	}

	return 0;
}


/*
Signal handler for SIGINT (Ctrl+C), SIGTSTP (Ctrl+Z), and SIGCHLD. 
It controls shell behavior during interrupts and manages stopped 
background jobs.
*/
void my_handler(int signum)
{
	if(signum == SIGINT)
	{
		//Handle Ctrl+C
		if(pid == 0)
		{		
			int len=strlen(prompt_string);
			write(1,"\n",1);
			write(1,prompt_string,len+1);
		}
		else if(pid > 0)
		{
			write(1,"\n",1);
		}
	}
	else if(signum == SIGTSTP)
	{
		//Handle Ctrl+Z
		if(pid == 0)
		{
			int len=strlen(prompt_string);
			write(1,"\n",1);
			write(1,prompt_string,len+1);
		}
		else if(pid > 0)
		{
			//Add stopped process to job list
			insert_at_first(&Head);
			printf("\n[%d]+\tstopped\t\t%s\n", ++stopped_count, Head->cmd);
			fflush(stdout);
		}
	}
	else if(signum == SIGCHLD)
	{
		//Handle terminated child processes
		waitpid(-1,&status,WNOHANG);
	}
}


//Inserts a stopped process at the beginning of the job list
int insert_at_first(Slist **Head)
{
	Slist *new = malloc(sizeof(Slist));

	if(new == NULL)
	{
		return -1;
	}

	//Store command and process ID
	strcpy(new -> cmd, ip_string);
	new -> cmd[strlen(ip_string)] = '\0';
	new -> pid = pid;

	//Insert node at the beginning of the list
	if(*Head == NULL)
	{
		*Head = new;
		return 0;
	}

	new->link=*Head;
	*Head=new;

	return 0;
}