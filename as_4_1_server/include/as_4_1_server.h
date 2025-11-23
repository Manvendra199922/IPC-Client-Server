#ifndef _AS_4_1_H
#define _AS_4_1_H

#define PORT 8080
#define MAX 1024
#define FREE 1

sem_t semaphore_data, semaphore_client;
char buffer[MAX] = { 0 };
int status = FREE;

void *read_and_modify(void *parameters);
void *client_request(void *parameters);


#endif
