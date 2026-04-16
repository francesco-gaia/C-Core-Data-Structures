# Variables
CC = gcc
AR = ar
CFLAGS =
LIBPATHC = src/Array_sort.c #path to input .c file of library Array_sort.h
LIBPATHH = include/Array_sort.h #path to Array_sort.h
LIBOUTOBJ = obj/Array_sort.o #path used to store the .o file of the library
LIBOUT = lib/libArray_sort.a #path used to store the compiled static library, ready to be used
TESTSRC = src/test_ex1.c #path to the test suite source code
TESTOUT = bin/test_ex1 #path used to store the executable file of the test suite
MAINSRC = src/main.c #path to the source code for main program
MAINOUT = bin/main_ex1 #path used to store the executable file of main program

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
	$(CC) $(CFLAGS) $(TESTSRC) -Llib -lArray_sort -o $(TESTOUT)

#Rule used to compile the main program
makeMain: main

main: $(LIBOUT) $(MAINSRC) | directories
	$(CC) $(CFLAGS) $(MAINSRC) -Llib -lArray_sort -o $(MAINOUT)

#Directory creation, if necessary
directories:
	mkdir -p lib obj bin

#Cleaning rule
clean:
	rm -rf lib obj bin
