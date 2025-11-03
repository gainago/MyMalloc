#variables
CC = gcc
CFLAGS = -std=c99 -Wall -Werror -pedantic-errors -DDEBUG -I"include" -g
SRCDIR = src
OBJDIR = build

SRC = main.c tests.c mem_debug.c mem.c


OBJ = $(addprefix $(OBJDIR)/, $(SRC:.c=.o))

TARGET = build/main

.PHONY: all clean

all: $(TARGET)

$(OBJDIR):
	mkdir -p $@

$(OBJDIR)/%.o: $(SRCDIR)/%.c  | $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $^ -o $@
clean:
	rm -rf $(OBJDIR) $(TARGET)
