#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>


int main(int argc, char *argv[]) {
	int port = 8088;
	char message[1024];
	int offset = 0;

	int temp = atoi(argv[1]);
	if (temp != 0) {
		port = temp;
		offset = 1;
	}

	if (strcmp(argv[1 + offset], "insert") == 0) {
		snprintf(message, sizeof(message), "%s %s %s", argv[1 + offset], argv[2 + offset], argv[3 + offset]);
	} else {
		snprintf(message, sizeof(message), "%s %s", argv[1 + offset], argv[2 + offset]);
	}
	
	int client_socket = socket(AF_INET, SOCK_STREAM, 0);

	struct sockaddr_in server_addr;
	server_addr.sin_family = AF_INET;
	server_addr.sin_addr.s_addr = INADDR_ANY;
	server_addr.sin_port = htons(port);

	int status = connect(client_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));

	if (status == -1) {
		perror("Connection failed");
		return 1;
	}
	printf("Connected to server\n");

	send(client_socket, message, strlen(message) + 1, 0);

	return 0;
}

