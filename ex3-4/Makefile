# Variables
CC = gcc
AR = ar
CFLAGS =

# Paths for Hash Table library
LIBPATHTC = ex3/src/hash_table.c
LIBPATHTH = ex3/include/hash_table.h
LIBOUTOBJT = ex3/obj/hash_table.o
LIBOUTT = ex3/lib/libhash_table.a

# Paths for Graph library
LIBPATHTGC = src/graph.c
LIBPATHTGH = include/graph.h
LIBOUTOBJTG = obj/graph.o
LIBOUTTH = lib/libgraph.a

# Paths for Queue library
LIBPATHQC = src/queue.c
LIBPATHQH = include/queue.h
LIBOUTOBJQ = obj/queue.o
LIBOUTQ = lib/libqueue.a

# Test and Main program
TESTSRC = src/test_ex3-4.c
TESTOUT = bin/test_ex3-4
MAINSRC = src/main.c
MAINOUT = bin/main_ex3-4

# Standard rule
all: makeLib makeTest makeMain

# Static library compilation
makeLib: lib

lib: $(LIBOUTT) $(LIBOUTTH) $(LIBOUTQ)

$(LIBOUTT): $(LIBOUTOBJT) | directories
	$(AR) rcs $@ $^

$(LIBOUTOBJT): $(LIBPATHTC) $(LIBPATHTH) | directories
	$(CC) $(CFLAGS) -c $(LIBPATHTC) -o $@

$(LIBOUTTH): $(LIBOUTOBJTG) | directories
	$(AR) rcs $@ $^

$(LIBOUTOBJTG): $(LIBPATHTGC) $(LIBPATHTGH) | directories
	$(CC) $(CFLAGS) -c $(LIBPATHTGC) -o $@

$(LIBOUTQ): $(LIBOUTOBJQ) | directories
	$(AR) rcs $@ $^

$(LIBOUTOBJQ): $(LIBPATHQC) $(LIBPATHQH) | directories
	$(CC) $(CFLAGS) -c $(LIBPATHQC) -o $@

# Rule used to compile the test suite
makeTest: test

test: $(LIBOUTT) $(LIBOUTTH) $(LIBOUTQ) $(TESTSRC) | directories
	$(CC) $(CFLAGS) $(TESTSRC) -Lex3/lib -Llib -lhash_table -lgraph -lqueue -o $(TESTOUT)

# Rule used to compile the main program
makeMain: main

main: $(LIBOUTT) $(LIBOUTTH) $(LIBOUTQ) $(MAINSRC) | directories
	$(CC) $(CFLAGS) $(MAINSRC) -Lex3/lib -Llib -lhash_table -lgraph -lqueue -o $(MAINOUT)

# Directory creation, if necessary
directories:
	mkdir -p lib obj bin
	mkdir -p ex3/lib ex3/bin ex3/obj

# Cleaning rule
clean:
	rm -rf lib obj bin ex3/lib ex3/obj ex3/bin
