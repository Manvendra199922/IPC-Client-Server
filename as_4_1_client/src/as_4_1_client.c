#include <arpa/inet.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <stdlib.h>
#include "as_4_1_client.h"

int main(int argc, char* argv[])
{
	int status, client_fd, i = 0;
	struct sockaddr_in serv_addr;
	char data[MAX] = { 0 };
	char ip[50];
	char buffer[MAX] = { 0 };
	FILE *fp, *fo;
	char ch;
	char name[50];

	printf("Enter the file you want to send : ");
	scanf("%s", name);

	fp = fopen(name, "r"); /* Input file */
	fo = fopen("output.txt", "w"); /* Output file */


	if (NULL == fp) {
		printf("file can't be opened \n");
		return EXIT_FAILURE;
	} if (argc == 1) {
		printf("IP address not found\n");
		exit(0);
	}
	strcpy(ip, argv[1]);
	serv_addr.sin_family = AF_INET; /* IPV4 based connection */

	/* htons() translates an unsigned short integer into network byte order */
	serv_addr.sin_port = htons(PORT);

	if ((client_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
		printf("Cannot create socket\n");
		exit(0);

	/* inet_pton() converts IPV4 from text to binary form */
	} if (inet_pton(AF_INET, ip, &serv_addr.sin_addr) <= 0) {
		printf("Something went wrong\n");
		exit(0);
	} if ((status = connect(client_fd, (struct sockaddr*)&serv_addr,
					sizeof(serv_addr))) < 0) {
		printf("Cannot connect to the server\n");
		exit(0);
	}
	recv(client_fd, buffer, sizeof(buffer), 0); /* Read CONNECTED message */
	printf("%s\n", buffer);

	while ((ch = fgetc(fp)) != EOF) {
		bzero(data, MAX); /* Clearing the data buffer */
		bzero(buffer, MAX); /* Clearing the storage buffer */
		data[i++] = ch;

		while ((ch = fgetc(fp)) != EOF && i < MAX) {
			/* Storing the character one by one in data buffer */
			data[i] = ch;
			i++;
		} if (i < 1024)
			data[i] = ch; /* Addind EOF */

		send(client_fd, data, strlen(data), 0);
		recv(client_fd, buffer, i, 0);
		fprintf(fo, "%s", buffer);
		i = 0;
	}
	printf("TASK COMPLETED\n");
	printf("DISCONNECTING...\n");
	close(client_fd);
	return 0;
}
