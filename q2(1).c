#include<stdio.h>
#include<stdlib.h>
#include<pthread.h>
#include<semaphore.h>
#include<unistd.h>
#include<time.h>

sem_t s;

void *student(void *s_id){
  int id= *(int *)s_id;

  printf("student %d arrive at printing center\n", id);

  if(sem_trywait(&s) !=0){
      printf("student %d is waiting for printer\n",id);
      
       sem_wait(&s);
}

  printf("student %d start printing\n",id);
  sleep(rand()%3+2);

  printf("student %d finished printing\n",id);
   sem_post(&s);

 return NULL;
 
}

int main(){
  pthread_t t[10];
  int id[10];

  srand(time(NULL));

  sem_init(&s,0,3);

  for(int i=0;i<10; i++){
      id[i]=i+1;
     pthread_create(&t[i],NULL, student, &id[i]);
  }

  for(int i=0; i<10; i++){
      pthread_join(t[i],NULL);
  }

    sem_destroy(&s);

    printf("all students have printed there assignments\n");

 return 0;
}
