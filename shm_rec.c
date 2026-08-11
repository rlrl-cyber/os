#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/shm.h>

struct obj{
    int count;
    float total;
    float average;
};

int main(){

    void *shared_memory;
    struct obj *data;
    int shmid;

    shmid = shmget((key_t)1122, sizeof(struct obj), 0666);

    if(shmid == -1){
        perror("shmget");
        exit(1);
    }

    printf("Shared Memory ID: %d\n", shmid);

    shared_memory = shmat(shmid, NULL, 0);

    printf("Attached at address: %p\n", shared_memory);

    data = (struct obj *)shared_memory;

    printf("\nCurrent Summary\n");
    printf("Count : %d\n", data->count);
    printf("Total : %.2f\n", data->total);
    printf("Average : %.2f\n", data->average);

    shmdt(shared_memory);

    return 0;
}
