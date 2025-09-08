CC = gcc
CFLAGS = -O2 -Wall -I ./libs/headers
AR = ar
ARFLAGS = rcs

LIB = libs/libsortlib.a
OBJ = sortlib.o

all: main

$(LIB): libs/sortlib.o
	$(AR) $(ARFLAGS) $@ $^

libs/sortlib.o: libs/sortlib.c libs/headers/sortlib.h
	$(CC) $(CFLAGS) -c $< -o $@

main.o: main.c libs/headers/sortlib.h
	$(CC) $(CFLAGS) -c $< -o $@

main: main.o $(LIB)
	$(CC) $(CFLAGS) main.o -Llibs -lsortlib -o main

clean:
	rm -f main *.o libs/*.o libs/*.a

