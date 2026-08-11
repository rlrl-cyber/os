#include<stdio.h>
#include<sys/types.h>
#include<sys/wait.h>
#include<unistd.h>
#include<stdlib.h>

int main(){

  int fd[2];
  char command[100];
  char buffer[200];
  int n;

  if(pipe(fd) == -1){
     printf("Pipe creation failed\n");
     return 1;
  }

  printf("Enter Linux command: ");
  scanf("%s", command);
  
  int pid1 = fork();

  if(pid1 < 0){
    printf("Child not created\n");
    return 1;
  }

  if(pid1 == 0){

     close(fd[0]);       
     dup2(fd[1], 1);      

     close(fd[1]);

     execlp(command, command, NULL);
 
     perror("execlp failed");
     exit(1);
  }

  else{

      close(fd[1]);        

      printf("\nCommand Output:\n");

      while((n = read(fd[0], buffer, sizeof(buffer)-1)) > 0){
          buffer[n] = '\0';
         printf("%s", buffer);
      }

      close(fd[0]);

      wait(NULL);

      printf("\nParent:\n");
      printf("Program completed\n");
  }

return 0;
}
