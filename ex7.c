#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

sem_t evt;  // Déclaration du sémaphore représentant l'événement de synchronisation

void* tache1(void* arg) {
    setbuf(stdout,0);
    int i = 0;

    while (i < 10) {
        printf("La tache %s s'exécute\n", (char*)arg);
        // Suite du code

        sem_post(&evt);
        // La tâche 1 émet l'événement à la fin de son exécution

        i++;
    }

    return NULL;
}

void* tache2(void* arg) {
    setbuf(stdout,0);
    int i = 0;

    while (i < 10) {
        sem_wait(&evt);
        // La tâche 2 est bloquée en attente de l'émission de l'événement

        printf("La tache %s s'exécute enfin\n", (char*)arg);
        // Suite du code

        i++;
    }

    return NULL;
}

int main() {
    pthread_t th1, th2;

    // Le sémaphore est local au processus et initialisé à 0
    sem_init(&evt, 0, 0);

    pthread_create(&th1, NULL, tache1, "1");
    pthread_create(&th2, NULL, tache2, "2");

    pthread_join(th1, NULL);
    pthread_join(th2, NULL);

    sem_destroy(&evt);
    return 0;
}
