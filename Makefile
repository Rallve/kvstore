CC=gcc
CFLAGS=-Wall -g

all: server client save

server: server.c
	$(CC) -o server server.c $(CFLAGS) -lpthread -lpam

client: client.c
	$(CC) $(CFLAGS) -o client client.c

save: kvstore_io.c
	$(CC) $(CFLAGS) -o kvstore_io kvstore_io.c

clean:
	rm -f server client kvstore_io