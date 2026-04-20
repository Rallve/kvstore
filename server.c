#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

void insert(const char *key, const char *value) {

}

void delete(const char *key) {

}

void lookup(const char *key) {

}

int main(int argc, char *argv[]) {
	int port = 8088;

	if (argc > 1) {
		port = atoi(argv[1]);
	}
	printf("Server listening on port %d\n", port);

	int server_socket = socket(AF_INET, SOCK_STREAM, 0);

	struct sockaddr_in server_addr;
	server_addr.sin_family = AF_INET;
	server_addr.sin_addr.s_addr = INADDR_ANY;
	server_addr.sin_port = htons(port);

	bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));

	while (1) {
		listen(server_socket, 5);

		int client_socket = accept(server_socket, NULL, NULL);
		printf("Client connected\n");

		char buffer[1024];
		recv(client_socket, buffer, sizeof(buffer), 0);
		printf("Received: %s\n", buffer);

		char *operation;
		char *key;
		char *value;

		operation = strtok(buffer, " ");
		key = strtok(NULL, " ");
		value = strtok(NULL, " ");

		if (strcmp(operation, "insert") == 0) {
			insert(key, value);
		} else if (strcmp(operation, "delete") == 0) {
			delete(key);
		} else if (strcmp(operation, "lookup") == 0) {
			lookup(key);
		} else {
			printf("Unknown operation: %s\n", operation);
			// Might improve this later
		}
	}

	return 0;
}