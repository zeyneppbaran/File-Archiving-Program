CC=gcc
CFLAGS= -Wall

tarsau: main.o archive.o extract.o
	$(CC) $(CFLAGS) -o tarsau main.o archive.o extract.o

main.o: main.c archive.h extract.h
	$(CC) $(CFLAGS) -c main.c

archive.o: archive.c archive.h
	$(CC) $(CFLAGS) -c archive.c

extract.o: extract.c extract.h
	$(CC) $(CFLAGS) -c extract.c

clean:
	rm -f *.o tarsau
