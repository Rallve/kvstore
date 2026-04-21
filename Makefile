CC=gcc
CFLAGS=-Wall -g

all: server client

server: server.c
	$(CC) $(CFLAGS) -o server server.c

client: client.c
	$(CC) $(CFLAGS) -o client client.c

pam-test: pam-test.c
	$(CC) $(CFLAGS) -o pam-test pam-test.c -lpam -lpam_misc

clean:
	rm -f server client pam-test