CC = gcc
CFLAGS = -Wall -Wextra -g
LDLIBS = -lrt

all: machine voter

machine: machine.c helper.c helper.h
	$(CC) $(CFLAGS) machine.c helper.c -o machine $(LDLIBS)

voter: voter.c helper.h
	$(CC) $(CFLAGS) voter.c -o voter $(LDLIBS)

clean:
	rm -f machine voter
