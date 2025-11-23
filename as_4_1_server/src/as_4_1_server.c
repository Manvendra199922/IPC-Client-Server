#include <ctype.h>
#include <netinet/in.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include "as_4_1_server.h"

int main(void)
{
	int sockfd, client_sockfd;
	struct sockaddr_in server, client;
	pthread_t thread_client;
	socklen_t addrlen;

	sem_init(&semaphore_data, 0, 1);
	sem_init(&semaphore_client, 0, 1);

	server.sin_family = AF_INET;
	server.sin_addr.s_addr = INADDR_ANY;
	server.sin_port = htons(PORT);
	addrlen = sizeof(client);

	if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        	printf("cannot create a socket\n");
		exit(0);
    	} if ((bind(sockfd, (struct sockaddr *)&server, sizeof(server))) < 0) {
        	printf("cannot bind the socket\n");
		exit(0);
    	} if ((listen(sockfd, MAX)) < 0) {
		printf("cannot detect the client\n");
		exit(0);
	} while(1) {
		if ((client_sockfd = accept(sockfd, (struct sockaddr *)&server, &addrlen)) > 0)
			pthread_create(&thread_client, NULL, &client_request, &client_sockfd);
		else {
			printf("Cannot connect to client\n");
			exit(0);
		}
		pthread_join (thread_client, NULL);
	}
	sem_destroy(&semaphore_data);
	sem_destroy(&semaphore_client);
	close(client_sockfd);
	close(sockfd);
	return 0;
}

void *client_request(void *parameters)
{
	int *ptr = (int *)parameters;
	pthread_t thread_id;
	sem_wait(&semaphore_client);

	if (status) {
		send(*ptr, "CONNECTED", strlen("CONNECTED"), 0);
		pthread_create(&thread_id, NULL, &read_and_modify, ptr);
	}
	pthread_join (thread_id, NULL);
	sem_post(&semaphore_client);
	return 0;
}

void *read_and_modify(void *parameters)
{
	int size, i, END = 1;
	char data;
	char upper[1024] = { 0 };
	int *ptr = (int *) parameters;

	status = 0;
	sem_wait(&semaphore_data);
	while (END) {
		bzero(buffer, 1024 - 1);
		bzero(upper, 1024);
		recv(*ptr, buffer, sizeof(buffer), 0);
		size = strlen(buffer);

		for (i = 0; i < size; i++) {
			data = buffer[i];
			upper[i] = toupper(data);

			if (upper[i] == EOF)
				END = 0;
		}
		send(*ptr, upper, strlen(upper), 0);
		status = FREE;
	}
	sem_post(&semaphore_data);
	return 0;
}
