#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_PONT 15
#define CAMION 15
#define VOITURE 5

pthread_mutex_t verrou = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

int charge_actuelle = 0; // poids total sur le pont

void entrer_pont(int poids, char *type) {
    pthread_mutex_lock(&verrou);
    while (charge_actuelle + poids > MAX_PONT) {
        pthread_cond_wait(&cond, &verrou);
    }
    charge_actuelle += poids;
    printf("%s entre sur le pont (charge = %d)\n", type, charge_actuelle);
    pthread_mutex_unlock(&verrou);
}

void sortir_pont(int poids, char *type) {
    pthread_mutex_lock(&verrou);
    charge_actuelle -= poids;
    printf("%s quitte le pont (charge = %d)\n", type, charge_actuelle);
    pthread_cond_broadcast(&cond); // réveille les véhicules bloqués
    pthread_mutex_unlock(&verrou);
}

void *voiture(void *arg) {
    while (1) {
        entrer_pont(VOITURE, "Voiture");
        sleep(1 + rand() % 3);
        sortir_pont(VOITURE, "Voiture");
        sleep(2);
    }
}

void *camion(void *arg) {
    while (1) {
        entrer_pont(CAMION, "Camion");
        sleep(2 + rand() % 3);
        sortir_pont(CAMION, "Camion");
        sleep(3);
    }
}

int main() {
    pthread_t t_voitures[3], t_camions[2];
    for (int i = 0; i < 3; i++) pthread_create(&t_voitures[i], NULL, voiture, NULL);
    for (int i = 0; i < 2; i++) pthread_create(&t_camions[i], NULL, camion, NULL);

    for (int i = 0; i < 3; i++) pthread_join(t_voitures[i], NULL);
    for (int i = 0; i < 2; i++) pthread_join(t_camions[i], NULL);
    return 0;
}
