#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
	int port = 8088;
	char address[16] = "0.0.0.0"; // TODO: Make this configurable
	char message[1024];
	int offset = 0;

	int temp = atoi(argv[1]);
	if (temp != 0) {
		port = temp;
		offset = 1;
	}

	// ToLowerCase
	if (strcmp(argv[1 + offset], "insert") == 0) {
		snprintf(message, sizeof(message), "%s %s %s", argv[1 + offset], argv[2 + offset], argv[3 + offset]);
	} else {
		snprintf(message, sizeof(message), "%s %s", argv[1 + offset], argv[2 + offset]);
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

	send(client_socket, message, sizeof(message), 0);

	recv(client_socket, message, sizeof(message), 0);
	printf("%s\n", message);

	return 0;
}

