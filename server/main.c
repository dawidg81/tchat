#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>

#define	PORT	5000

void send_msg(int socket, char* msg) {
	char buffer[65] = { 0 };
	buffer[0] = 0x00;
	memcpy(&buffer[1], msg, 64);

	send(socket, buffer, sizeof(buffer), 0);
}

int main() {
	int server_fd, new_socket;
	ssize_t valread;
	struct sockaddr_in address;
	int opt = 1;
	socklen_t addrlen = sizeof(address);

	if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
		perror("socket failed");
		exit(EXIT_FAILURE);
	}

	if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
		perror("setsockopt");
		exit(EXIT_FAILURE);
	}

	address.sin_family = AF_INET;
	address.sin_addr.s_addr = INADDR_ANY;
	address.sin_port = htons(PORT);

	if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
		perror("bind failed");
		exit(EXIT_FAILURE);
	}

	if (listen(server_fd, 3) < 0) {
		perror("listen");
		exit(EXIT_FAILURE);
	}

	if ((new_socket = accept(server_fd, (struct sockaddr*)&address, &addrlen)) < 0) {
		perror("accept");
		exit(EXIT_FAILURE);
	}

	send_msg(new_socket, "Please enter nickname");

	char recv_buf[65] = { 0 };
	char nickname[16] = { 0 };
	valread = recv(new_socket, recv_buf, sizeof(recv_buf), 0);
	/*if (valread == 0) {
	  // continue;
	  }*/

	if (valread < 0) {
		perror("recv");
	}

	if (valread != sizeof(recv_buf)) {
		printf("Expected 64 bytes but got %zd\n", valread);
	}

	memcpy(nickname, &recv_buf[1], 16);

	printf("New client is identifying as %s\n", nickname);

	while (true) {
		char recv_buf[65] = { 0 };

		valread = recv(new_socket, recv_buf, sizeof(recv_buf), 0);

		if (valread == 0) {
			continue;
		}

		if (valread < 0) {
			perror("recv");
			continue;
		}

		if (valread != sizeof(recv_buf)) {
			printf("Expected 64 bytes but got %zd\n", valread);
		}

		if (recv_buf[0] != 0x00) {
		  printf("Invalid packet id: %d", recv_buf[0]);
		}

		printf("%s\n", recv_buf + 1);
	}

	close(new_socket);
	close(server_fd);
	return 0;
}
