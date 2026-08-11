#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/shm.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/types.h>
#include <sys/msg.h>
#include <sys/wait.h>

int arr[10];

int main(){
    printf("Print 10 numbers:\n");

    for(int i = 0; i < 10; i++){
        scanf("%d", &arr[i]);
    }

    int fd1[2];
    pipe(fd1);

    int pid1=fork();

    if(pid1 == 0){
        close(fd1[0]);

        int sum =0;
        for(int i= 0;i< 5;i++){
            sum+=arr[i];
        }

        write(fd1[1], &sum, sizeof(sum));
        close(fd1[1]);
        exit(0);
    }

    wait(NULL);

    int fd2[2];
    pipe(fd2);

    int pid2=fork();

  if (pid2 == 0){
      close(fd2[0]);

      int sum=0;
      for(int i = 5; i < 10; i++){
           sum += arr[i];
       }

    write(fd2[1], &sum, sizeof(sum));
    close(fd2[1]);
    exit(0);
  }

  wait(NULL);

  close(fd1[1]);

  int sum1 = 0;
  read(fd1[0], &sum1, sizeof(sum1));
  close(fd1[0]);

  close(fd2[1]);
  int sum2=0;
  
  read(fd2[0], &sum2, sizeof(sum2));
  close(fd2[0]);

  int total_sum=sum1 + sum2;

  printf("Total sum: %d\n", total_sum);

return 0;
}
