#include <stdio.h>
#include <sys/socket.h>

#define	PORT	5000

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

	while (true) {
		char msg[64] = { 0 };
		printf("Message: ");
		scanf("%s", msg);
		send(client_fd, msg, sizeof(msg), 0);

		valread = read(client_fd, msg, sizeof(msg), 0);
	}

	close(client_fd);

	return 0;
}
