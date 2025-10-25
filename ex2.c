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
/**
 * this program runs a thread in the background
 */
int main(void)
{
    pthread_t tache1, tache2;
    //déclaration des deux tâches

    pthread_attr_t attr; // déclaration de la variable contenant les propriétés de la tâche
    pthread_attr_init(&attr);
//initialisation de attr aux valeurs par défaut. Obligatoire avant toute manipulation de attr
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
// affectation de la propriété détachable à attr
//...
    pthread_create(&tache1, &attr, fonc, (void*) 1);
    pthread_attr_destroy(&attr);
    //création effective de la tâche tache1
    usleep(5000000); // attendre 5 secondes , you will see the counter stop at 5 because exit in the main thread will run 

    //pthread_join(tache1, NULL); // wait for thread 1 , wont execute the line after , but thread1 and thread2 are started almost together so the programm will look like he's also waiting for thread 2 but he isn't
return 0; }