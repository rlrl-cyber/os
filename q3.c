#include<stdio.h>
#include<stdlib.h>
#include<pthread.h>
#include<semaphore.h>
#include<unistd.h>
#include<time.h>

sem_t doctor;
sem_t seat;

void treat(int id){

    printf("patient %d is getting treatment\n",id);
    sleep(3);
    printf("patient %d left hospital\n",id);

    sem_post(&doctor);
}

void *patient(void *p_id){
    int id=*(int *)p_id;

    printf("patient %d arrived\n",id);

    if(sem_trywait(&doctor) == 0){
        treat(id);
    }

    else{
    
        if(sem_trywait(&seat) == 0){
        
            printf("patient %d is waiting\n",id);
            sem_wait(&doctor);
            sem_post(&seat);

            treat(id);
        }

      else{
         printf("patient %d left because waiting area is full\n",id);
      }
    }

    return NULL;
}

int main(){

    pthread_t t[15];
    int id[15];

    sem_init(&doctor,0,2);
    sem_init(&seat,0,5);

    for(int i=0; i<15; i++){
    
        id[i]=i+1;

        pthread_create(&t[i],NULL,patient,&id[i]);
        sleep(rand()%2);
 }

    for(int i=0; i<15; i++){
    
        pthread_join(t[i],NULL);
        
 }

    sem_destroy(&doctor);
    sem_destroy(&seat);

    printf("all patients completed\n");

 return 0;
}
