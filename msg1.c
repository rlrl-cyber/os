#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h> 
#include <sys/types.h>
#include <sys/msg.h>
#include <time.h>
#include <unistd.h>

struct msg{
    long mtype;
    char msgtxt[10];
};

int main(){

  srand(time(NULL));
  struct msg msg;
  int msgid;
  key_t key;

  if((key = ftok("23P_0053_Q1_S.c", 'b')) == -1){
       perror("key");
       exit(1);
    }

  if((msgid = msgget(key, 0644 | IPC_CREAT)) == -1){
      perror("msgget");
      exit(1);
  }

  for(int i = 0; i < 5; i++){

    int min_int = 20, max_int = 40;
     int temp = (rand() % (max_int - min_int + 1)) + min_int;

     msg.mtype = 1;
     sprintf(msg.msgtxt, "%d", temp);

     if(msgsnd(msgid, &msg, sizeof(msg.msgtxt), 0) == -1){
        perror("msgsnd");
        exit(1);
      }

      printf("Sensor: Sent temperature %d°C\n", temp);
      sleep(14);
    }

    msg.mtype = 2;
    strcpy(msg.msgtxt, "DONE");

    if(msgsnd(msgid, &msg, sizeof(msg.msgtxt), 0) == -1){
        perror("msgsnd");
        exit(1);
    }

    printf("Sensor: Sent DONE message\n");

    return 0;
}
