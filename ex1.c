#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
void* fonc(void* arg){
    int i;
    for(i=0;i<7;i++){
        printf("Tache %d : %d\n", (int) arg, i);
        usleep(1000000); //attendre 1 seconde
    } 
}
int main(void)
{
    pthread_t tache1, tache2;
    //déclaration des deux tâches
    pthread_create(&tache1, NULL, fonc, (void*) 1);
    //création effective de la tâche tache1
    pthread_create(&tache2, NULL, fonc, (void*) 2);
    //création effective de la tâche tache2

    pthread_join(tache1, NULL); // wait for thread 1 , wont execute the line after , but thread1 and thread2 are started almost together so the programm will look like he's also waiting for thread 2 but he isn't
    pthread_join(tache2, NULL);
return 0; }