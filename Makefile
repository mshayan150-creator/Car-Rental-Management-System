# CIS*2520 F26 Assignment 1 - Makefile
# Name: Muhammad Shayan   Student ID: [Redacted]
# Every command line in a rule starts with a TAB (not spaces).

CC = clang
CFLAGS = -std=c99 -Wall -pedantic
TARGET = a1rental

SRCS = a1.c a1_functions.c
OBJS = a1.o a1_functions.o

all: $(TARGET)

# Link the object files into the executable.
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# Compile a1.c; rebuilt when a1.c or a1.h changes.
a1.o: a1.c a1.h
	$(CC) $(CFLAGS) -c a1.c

# Compile a1_functions.c; rebuilt when a1_functions.c or a1.h changes.
a1_functions.o: a1_functions.c a1.h
	$(CC) $(CFLAGS) -c a1_functions.c

# Remove the object files and the executable.
clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean