#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_PONT 15
#define CAMION 15
#define VOITURE 5

pthread_mutex_t verrou = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond_camion = PTHREAD_COND_INITIALIZER;
pthread_cond_t cond_voiture = PTHREAD_COND_INITIALIZER;

int charge_actuelle = 0;
int camions_en_attente = 0;
int voitures_en_attente = 0;

void entrer_pont(int poids, char *type) {
    pthread_mutex_lock(&verrou);
    if (poids == CAMION)
        camions_en_attente++;
    else
        voitures_en_attente++;

    while (charge_actuelle + poids > MAX_PONT ||
           (poids == VOITURE && camions_en_attente > 0)) {
        if (poids == CAMION)
            pthread_cond_wait(&cond_camion, &verrou);
        else
            pthread_cond_wait(&cond_voiture, &verrou);
    }

    if (poids == CAMION)
        camions_en_attente--;
    else
        voitures_en_attente--;

    charge_actuelle += poids;
    printf("%s entre (charge=%d)\n", type, charge_actuelle);
    pthread_mutex_unlock(&verrou);
}

void sortir_pont(int poids, char *type) {
    pthread_mutex_lock(&verrou);
    charge_actuelle -= poids;
    printf("%s sort (charge=%d)\n", type, charge_actuelle);

    if (camions_en_attente > 0)
        pthread_cond_signal(&cond_camion);
    else
        pthread_cond_broadcast(&cond_voiture);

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
