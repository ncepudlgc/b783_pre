CC = gcc
CFLAGS = -Wall -Wextra 
# -Wall, This enables most common warnings -Wextra, This enables more warnings when compiling 

all: myAO

myAO: test.o myAO.o utility.o
	$(CC) $(CFLAGS) -o myAO test.o myAO.o utility.o -lm

test.o: test.c myAO.h utility.h
	$(CC) $(CFLAGS) -c test.c -o test.o

myAO.o: myAO.c myAO.h utility.h
	$(CC) $(CFLAGS) -c myAO.c -o myAO.o

utility.o: utility.c utility.h
	$(CC) $(CFLAGS) -c utility.c -o utility.o

clean:
	rm -f myAO