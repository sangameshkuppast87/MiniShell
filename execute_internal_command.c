#include "header.h"

//Extern variables used for process and job control
extern int status;
extern pid_t pid;
extern int stopped_count;
extern Slist *Head;

/*This function removes extra consecutive spaces or tabs from the 
input command string. It ensures that only single spaces remain between
words, making command parsing easier*/
void remove_spaces_from_command(char *ip_string)
{
    int i = 0;
    while(ip_string[i] != '\0')
    {
        //If two consecutive spaces or tabs are found, shift string left 
        if((ip_string[i] == ' ' || ip_string[i] == '\t') && (ip_string[i + 1] == ' ' || ip_string[i + 1] == '\t'))
        {
            int j = i;
            while(ip_string[j] != '\0')
            {
                ip_string[j] = ip_string[j + 1];
                j++;
            }
        }
        else
        {
            i++;
        }
    }
}


/* This function executes built-in shell commands such as cd, pwd, exit, 
echo, fg, bg, jobs, and clear. These commands are handled within the 
shell process itself without creating a new child process.*/
void execute_internal_command(char *ip_string)
{
    //Extract the command name from the input string
    char *command=get_command(ip_string);
	if(strcmp(command,"cd")==0)
	{
        //remove extra space befor extractiing path
		remove_spaces_from_command(ip_string);

        char* path=ip_string + 3;     //Skip "cd " (3 characters) to get the path

        //Change current working directory
		if(chdir(path) == -1)
        {
            perror(path);
        }
        return ;
	}
	else if(strcmp(command,"pwd") == 0)
    {
        //Print the current working directory
        char pwd[50];
        getcwd(pwd, sizeof(pwd));
        printf("%s\n",pwd);
        return ;
    }
    else if(strcmp(command,"exit") == 0)
    {
        //Exit the shell
        exit(0);
    }
    else if(strcmp(command,"echo") == 0)
    {
        //Handle echo command with special variables
        echo_handle(ip_string);
    }
    else if(strcmp(command, "fg")==0)
    {
        //Bring the most recent stopped job to foreground
        if(Head==NULL)
        {
            printf("-bash: fg: current: no such job\n");
            return;
        }

        Slist* job=Head;
        Head=Head->link;


        kill(job -> pid, SIGCONT);
        printf("%s\t%d\n", job-> cmd, job-> pid);
        waitpid(job -> pid, &status, WUNTRACED);

        //If job finished or terminated, remove it from job list
        if(WIFEXITED(status) || WIFSIGNALED(status))
        {
            free(job);
            //delete_at_first(&Head);
            stopped_count--;
        }

        pid=0;
    }
    else if(strcmp(command, "bg") == 0)
    {
        //Continue the most recent stopped job in background
        signal(SIGCHLD, my_handler);
        if(Head == NULL)
        {
            printf("-bash: bg: current: no such job\n");
            return;
        }
        Slist* job=Head;
        Head=Head->link;
        
        kill(job -> pid, SIGCONT);

        printf("[%d]+&\t%s\n",stopped_count, job -> cmd);
        free(job);
        stopped_count++;
        pid=0;
    }
    else if(strcmp(command, "jobs")==0)
    {
        //Print all stopped background jobs
        print_stopped_process(Head);
    }
    else if(strcmp(command, "clear")==0)      //Clear the terminal screen
        system("clear");
}

//This function handles special echo commands
void echo_handle(char *ip_string)
{
	if(strcmp(ip_string, "echo $$") == 0)    //prints current process ID   
		printf("%d\n", getpid());

	else if(strcmp(ip_string, "echo $?") == 0)    //prints exit status of last command
		printf("%d\n", WEXITSTATUS(status));
        
	else if(strcmp(ip_string, "echo $SHELL") == 0)    //prints path of the shell

	{
		char *buffer;
		buffer = getenv("SHELL");
		printf("%s\n", buffer);
	}
	else
		return;
}

//This function prints the list of all stopped background jobs.
void print_stopped_process(Slist *head)
{
    if(head == NULL)
    {
        printf("INFO: No stopped jobs\n");
        return;
    }
    else
    {
        int i=1;
        while(head)
        {
            printf("[%d]\tstopped\t\t%s\t%d\n",i++, head -> cmd, head -> pid);
            head=head->link;
        }
    }
}

//This function deletes the first node from the stopped jobs linked list
/*int delete_at_first(Slist **head)
{
    if(*head == NULL)
        return -1;
    
    if((*head)->link == NULL)
    {
        *head = NULL;
        return 0;
    }
    *head=(*head)->link;
}*/