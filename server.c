#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

char *insert(const char *key, const char *value) {
	FILE *fp = fopen("/proc/kvstore", "r+");
	fprintf(fp, "SET %s %s\n", key, value);

	char buffer[1024];
	fgets(buffer, sizeof(buffer), fp);

	fclose(fp);
	return strdup(buffer);
}

char *delete(const char *key) {
	FILE *fp = fopen("/proc/kvstore", "r+");
	fprintf(fp, "DEL %s\n", key);

	char buffer[1024];
	fgets(buffer, sizeof(buffer), fp);

	fclose(fp);
	return strdup(buffer);
}

char *lookup(const char *key) {
	FILE *fp = fopen("/proc/kvstore", "r+");
	fprintf(fp, "GET %s\n", key);

	char buffer[1024];
	fgets(buffer, sizeof(buffer), fp);
	printf("Value: %s\n", buffer);

	fclose(fp);
	return strdup(buffer);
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

	listen(server_socket, 5);
	while (1) {
		int client_socket = accept(server_socket, NULL, NULL);
		printf("Client connected\n");

		char buffer[1024];
		recv(client_socket, buffer, sizeof(buffer), 0);
		printf("Received: %s\n", buffer);

		char *operation;
		char *key;
		char *value;
		char *result;

		operation = strtok(buffer, " ");
		key = strtok(NULL, " ");
		value = strtok(NULL, " ");

		if (strcmp(operation, "insert") == 0) {
			result = insert(key, value);
		} else if (strcmp(operation, "delete") == 0) {
			result = delete(key);
		} else if (strcmp(operation, "lookup") == 0) {
			result = lookup(key);
		} else {
			printf("Unknown operation: %s\n", operation);
			result = "ERROR: Unknown operation\n";
			// Might improve this later
		}
		send(client_socket, result, strlen(result) + 1, 0);
	}

	return 0;
}