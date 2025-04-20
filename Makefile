# To edit according to our progress on the project 
# compilator
CC = gcc

# options of compilations, debug and warnings to define
CFLAGS = -Wall -Wextra -Iinclude

# souce files to update
SRC = src/main.c src/graph.c

# object files
OBJ = $(SRC:.c=.o)

# name of the executable
EXEC = spacecolony

# default rules
all: $(EXEC)

# compilation of the executable
$(EXEC): $(OBJ)
	$(CC) -o $@ $^ $(CFLAGS)

# clean object files
clean:
	rm -f $(EXEC) src/*.o

# re-compilate all 
re: clean all
