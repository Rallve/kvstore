#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
	int port = 8088;
	char *address = "0.0.0.0"; // TODO: Make this configurable

	if (argc == 2) {
		port = atoi(argv[1]);
	} else if (argc == 3) {
		port = atoi(argv[1]);
		address = argv[2];
	} else if (argc > 3) {
		perror("Usage: ./client [port] [address]");
	}

	int client_socket = socket(AF_INET, SOCK_STREAM, 0);

	struct sockaddr_in server_addr;
	server_addr.sin_family = AF_INET;
	server_addr.sin_port = htons(port);
	inet_pton(AF_INET, address, &server_addr.sin_addr);

	int status = connect(client_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));

	if (status == -1) {
		perror("Connection failed");
		return 1;
	}
	printf("Connected to server. Enter an operation:\n");

	char message[1024];

	while (1) {
		fgets(message, sizeof(message), stdin);
		send(client_socket, message, strlen(message) + 1, 0);

		recv(client_socket, message, sizeof(message), 0);
		printf("%s\n", message);
	}

	return 0;
}

