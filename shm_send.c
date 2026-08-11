#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/shm.h>
#include <string.h>

struct obj{
   int count;
   float total;
  float average;
};

int main(){

    void *shared_memory;
    struct obj *data;
    int shmid;

    shmid = shmget((key_t)1122, sizeof(struct obj), 0666 | IPC_CREAT);

    printf("Shared Memory ID: %d\n", shmid);

    shared_memory = shmat(shmid, NULL, 0);

    printf("Attached at address: %p\n", shared_memory);

    data = (struct obj *)shared_memory;

    data->count = 0;
    data->total = 0;
    data->average = 0;

    shmdt(shared_memory);

    return 0;
}
