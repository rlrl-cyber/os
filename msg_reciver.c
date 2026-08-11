#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/types.h>
#include <sys/msg.h>
#include <sys/shm.h>

struct msg{
    long mtype;
    char msgtxt[10];
};

struct summary{
    int count;
    float total;
    float average;
};

int main(){

    struct msg msg;
    int msgid;
    key_t key;

    struct summary *data;
    int shmid;

    if((key = ftok("23P_0053_Q1_S.c", 'b')) == -1){
        perror("ftok");
        exit(1);
    }

    if((msgid = msgget(key, 0644)) == -1){
        perror("msgget");
        exit(1);
    }

    shmid = shmget((key_t)1122, sizeof(struct summary), 0666);

    if(shmid == -1){
        perror("shmget");
        exit(1);
    }

    data = (struct summary *)shmat(shmid, NULL, 0);

    if(data == (void *)-1){
        perror("shmat");
        exit(1);
    }

    while(1){

        if(msgrcv(msgid, &msg, sizeof(msg.msgtxt), 0, 0) == -1){
            perror("msgrcv");
            exit(1);
        }

        if(msg.mtype == 1){

            printf("Logged reading: %s°C\n", msg.msgtxt);

            int temp = atoi(msg.msgtxt);

            data->count++;
            data->total += temp;
            data->average = data->total / data->count;
        }

        else if(msg.mtype == 2){

            printf("All readings received.\n");
            printf("Logger exiting.\n");
            break;
        }
    }

    shmdt(data);

    if(shmctl(shmid, IPC_RMID, NULL) == -1){
        perror("shmctl");
        exit(1);
    }

    if(msgctl(msgid, IPC_RMID, NULL) == -1){
        perror("msgctl");
        exit(1);
    }

    printf("Shared memory deleted\n");
    printf("Message queue deleted\n");

    return 0;
}
