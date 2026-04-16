# Variables
CC = gcc
AR = ar
CFLAGS =
LIBPATHC = src/hash_table.c #path to input .c file
LIBPATHH = include/hash_table.h #path to hash_table.h
LIBOUTOBJ = obj/hash_table.o #path used to store the .o file of the library
LIBOUT = lib/libhash_table.a #path used to store the compiled static library, ready to be used
TESTSRC = src/test_ex3.c #path to the test suite source code
TESTOUT = bin/test_ex3 #path used to store the executable file of the test suite
MAINSRC = src/main.c #path to the source code for main program
MAINOUT = bin/main_ex3 #path used to store the executable file of main program

#standard rule
all: makeLib makeTest makeMain

#Static library compilation
makeLib: lib

lib: $(LIBOUT)

$(LIBOUT): $(LIBOUTOBJ)
	$(AR) rcs $@ $^

$(LIBOUTOBJ): $(LIBPATHC) $(LIBPATHH) | directories
	$(CC) $(CFLAGS) -c $(LIBPATHC) -o $@

#Rule used to compile the test suite
makeTest: test

test: $(LIBOUT) $(TESTSRC) | directories
	$(CC) $(CFLAGS) $(TESTSRC) -Llib -lhash_table -o $(TESTOUT)

#Rule used to compile the main program
makeMain: main

main: $(LIBOUT) $(MAINSRC) | directories
	$(CC) $(CFLAGS) $(MAINSRC) -Llib -lhash_table -o $(MAINOUT)

#Directory creation, if necessary
directories:
	mkdir -p lib obj bin

#Cleaning rule
clean:
	rm -rf lib obj bin

