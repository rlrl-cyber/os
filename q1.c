#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

sem_t cmp;

void *student(void *s_id){
    int id = *(int *)s_id;

    printf("student %d arrived at the lab\n", id);

  if(sem_trywait(&cmp) !=0){
      printf("student: %d is waiting for the computer\n", id);
      sem_wait(&cmp);
}

  printf("student: %d is using computer\n", id);

  sleep(2);

  printf("student: %d finished using computer\n", id);

  sem_post(&cmp);

  return NULL;
}

int main(){
   
pthread_t students[5];
  int id[5];

  sem_init(&cmp, 0, 1);

  for(int i=0; i<5; i++){
        id[i] = i + 1;
        pthread_create(&students[i], NULL, student, &id[i]);
}

 for(int i=0; i<5; i++){
        pthread_join(students[i], NULL);
}

 sem_destroy(&cmp);

  printf("All student has completed there work\n");

return 0;
}
