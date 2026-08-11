#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>


int main(){

int pipe1[2], pipe2[2];
char name[50], Book_n[50];
int no_of_days;

pipe(pipe1);
pipe(pipe2);
int pid = fork();

if(pid > 0){
   close(pipe1[0]);
   close(pipe2[1]);
   
   printf("[Parent]\n");
   
   printf("Enter Student Name: ");
   fgets(name, sizeof(name), stdin);
   name[strcspn(name,"\n")] = '\0';

   printf("Enter Book Name: ");
   fgets(Book_n, sizeof(Book_n), stdin);
   Book_n[strcspn(Book_n,"\n")] = '\0';

   printf("Enter Number of late days: ");
   scanf("%d", &no_of_days);

   write(pipe1[1], name, sizeof(name));
   write(pipe1[1], Book_n, sizeof(Book_n));
   write(pipe1[1], &no_of_days, sizeof(no_of_days));
   close(pipe1[1]);
   
   wait(NULL);
   
   int fine;
   read(pipe2[0], &fine, sizeof(fine));
   close(pipe2[0]);
   
   printf("------------ Library Receipt ------------\n");
   printf("student   : %s\n", name);
   printf("Book      : %s\n", Book_n);
   printf("Late Days : %d\n", no_of_days);
   printf("fine     : %d\n", fine);
}

if(pid == 0){
 
   close(pipe1[1]);
   close(pipe2[0]);
   char name[50], Book_n[50];
   int no_of_days;
 
   read(pipe1[0], name , sizeof(name));
   read(pipe1[0], Book_n, sizeof(Book_n));
   read(pipe1[0], &no_of_days, sizeof(no_of_days));
        
   close(pipe1[0]);
   int fine;
   if(no_of_days >= 1 && no_of_days <= 5)
       fine = no_of_days * 20;
   else if(no_of_days >= 6 && no_of_days <= 10)
       fine = no_of_days * 30;
   else if(no_of_days > 10)
      fine = no_of_days * 50;
   else
       fine = 0;
       
    write(pipe2[1], &fine, sizeof(fine));
    close(pipe2[1]);
}
 
 return 0;
}
