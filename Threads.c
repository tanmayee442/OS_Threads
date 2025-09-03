#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_MESSAGES 5

pthread_mutex_t lock;
int sent_count = 0;
int recv_count = 0;

void* sender(void* arg);
void* receiver(void* arg);

int main() {
    pthread_t send_thread, recv_thread;

    pthread_mutex_init(&lock, NULL);

    pthread_create(&send_thread, NULL, sender, NULL);
    pthread_create(&recv_thread, NULL, receiver, NULL);

    pthread_join(send_thread, NULL);
    pthread_join(recv_thread, NULL);

    pthread_mutex_destroy(&lock);

    printf("Chat simulation ended.\n");
    return 0;
}

void* sender(void* arg) {
    while (sent_count < MAX_MESSAGES) {
        pthread_mutex_lock(&lock);
        printf("Sender: Message %d sent\n", sent_count + 1);
        sent_count++;
        pthread_mutex_unlock(&lock);
        sleep(1);
    }
    return NULL;
}

void* receiver(void* arg) {
    while (recv_count < MAX_MESSAGES) {
        pthread_mutex_lock(&lock);
        printf("Receiver: Message %d received\n", recv_count + 1);
        recv_count++;
        pthread_mutex_unlock(&lock);
        sleep(1);
    }
    return NULL;
}



