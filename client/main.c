#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

#include <pthread.h>

#define	PORT	5000

void *recv_msg(void *arg) {
	int client_fd = *(int *)arg;
	free(arg);

	while (true) {
		char recv_msg[64] = { 0 };

		int valread;
		valread = read(client_fd, recv_msg, sizeof(recv_msg));

		if (valread <= 0) {
			printf("Disconnected from server\n");
			break;
		}

		recv_msg[valread] = '\0';

		printf("%s\n", recv_msg);
	}

	return NULL;
}

// We send messages in main() !
/*void *send_msg(int client_fd) {
  char send_msg[64] = { 0 };
  printf("Message: ");
  scanf("%s", send_msg);
  send(client_fd, send_msg, sizeof(send_msg), 0);
  }*/

int main() {
	int status, valread, client_fd;
	struct sockaddr_in serv_addr;

	if ((client_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
		printf("\n Socket creation error \n");
		return -1;
	}

	serv_addr.sin_family = AF_INET;
	serv_addr.sin_port = htons(PORT);

	if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr)
			<= 0) {
		printf("\nInvalid address/ Address not supported \n");
		return -1;
	}

	if ((status = connect(client_fd, (struct sockaddr*)&serv_addr, sizeof(serv_addr))) < 0) {
		printf("\nConnection Failed \n");
		return -1;
	}

	pthread_t recv_thread;

	int *fd = malloc(sizeof(int));
	*fd = client_fd;

	pthread_create(&recv_thread, NULL, recv_msg, fd);
	pthread_detach(recv_thread);

	while (true) {
		char send_msg[64] = { 0 };
		printf("Message: ");

		if (fgets(send_msg, sizeof(send_msg), stdin) == NULL) {
			break;
		}

		send(client_fd, send_msg, sizeof(send_msg), 0);
	}

	close(client_fd);

	return 0;
}
