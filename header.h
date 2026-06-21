#ifndef MAIN_H
#define MAIN_H

#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<stdio_ext.h>
#include<sys/types.h>
#include<sys/stat.h>
#include<fcntl.h>
#include<unistd.h>
#include<signal.h>
#include<sys/wait.h>
//#include<ncursesw/curses.h>
 

#define BUILTIN		1
#define EXTERNAL	2
#define NO_COMMAND  3
#define PS_CHANGED  4


#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_YELLOW  "\x1b[33m"
#define ANSI_COLOR_BLUE    "\x1b[34m"
#define ANSI_COLOR_MAGENTA "\x1b[35m"
#define ANSI_COLOR_CYAN    "\x1b[36m"
#define ANSI_COLOR_RESET   "\x1b[0m"


typedef struct list
{
	char cmd[50];
	int pid;
	struct list *link;
}Slist;


int scan_input(char *prompt_string, char *ip_string);

char *get_command(char *ip_string);

//void copy_change(char *prompt, char *ip_string);

int check_command_type(char *command);

void echo(char *ip_string, int status);

void echo_handle(char *ip_string);

void signal_handler(int sig_num);

void my_handler(int signum);

int n_pipe(int command_count, char *args[]);

int insert_at_first(Slist **Head);

void print_stopped_process(Slist *head);

int delete_at_first(Slist **head);

void extract_external_commands(char *external_commands[153]);

void remove_spaces_from_command(char *ip_string);

void execute_internal_command(char* ip_string);

void execute_external_command(char *ip_string);


#endif