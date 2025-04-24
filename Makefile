# To edit according to our progress on the project 
# compilator
CC = gcc

# options of compilations, debug and warnings to define
CFLAGS = -Wall -Wextra -Iinclude

# link to the raylib library
LDFLAGS = $(shell pkg-config --cflags --libs raylib) -lm

# souce files to update
SRC = src/main.c src/graph.c src/missions.c src/utils.c src/interface.c

# object files
OBJ = $(SRC:.c=.o)

# name of the executable
EXEC = spacecolony

# default rules
all: $(EXEC)

# compilation of the executable
$(EXEC): $(OBJ)
	$(CC) -o $@ $^ $(CFLAGS) $(LDFLAGS)

# clean object files
clean:
	rm -f $(EXEC) src/*.o

# re-compilate all 
re: clean all
