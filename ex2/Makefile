# Variables
CC = gcc
AR = ar
CFLAGS =
LIBPATHC = src/edit_distance.c #path to input .c file of library edit_distance.h
LIBPATHH = include/edit_distance.h #path to edit_distance.h
LIBOUTOBJ = obj/edit_distance.o #path used to store the .o file of the library
LIBOUT = lib/libedit_distance.a #path used to store the compiled static library, ready to be used
TESTSRC = src/test_ex2.c #path to the test suite source code
TESTOUT = bin/test_ex2 #path used to store the executable file of the test suite
MAINSRC = src/main.c #path to the source code for main program
MAINOUT = bin/main_ex2 #path used to store the executable file of main program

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
	$(CC) $(CFLAGS) $(TESTSRC) -Llib -ledit_distance -o $(TESTOUT)

#Rule used to compile the main program
makeMain: main

main: $(LIBOUT) $(MAINSRC) | directories
	$(CC) $(CFLAGS) $(MAINSRC) -Llib -ledit_distance -o $(MAINOUT)

#Directory creation, if necessary
directories:
	mkdir -p lib obj bin

#Cleaning rule
clean:
	rm -rf lib obj bin
