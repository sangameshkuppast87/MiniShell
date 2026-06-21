CC = gcc
CFLAGS = -Wall -Wextra -g

# Target executable name
TARGET = minishell

# Source files
SRCS = main.c \
       get_command.c \
       extract_external_commands.c \
       execute_internal_command.c \
       execute_external_command.c \
       command_type.c \
       scan_input.c

# Object files (replace .c with .o)
OBJS = $(SRCS:.c=.o)

# Default target
The_Minishell_Project_is_up_to_date: $(TARGET)

# Link object files to create executable
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# Compile each .c to .o
%.o: %.c header.h
	$(CC) $(CFLAGS) -c $< -o $@

# Clean build files
clean:
	rm -f $(OBJS) $(TARGET)

# Rebuild everything
rebuild: clean all
