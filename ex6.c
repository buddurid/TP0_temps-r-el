#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

void* tachePeriodique(void* periode) {
    pthread_cond_t cond;
    pthread_mutex_t verrou;
    struct timespec time;

    pthread_cond_init(&cond, NULL);
    pthread_mutex_init(&verrou, NULL);

    int i = 0;
    clock_gettime(CLOCK_REALTIME, &time);

    while (i < 10) {
        pthread_mutex_lock(&verrou);

        time.tv_sec += (int)periode;

        printf("La tache %s s'exécute périodiquement à l'instant %d secondes\n",
               "t1", (int)time.tv_sec);

        // Suite du code
        pthread_cond_timedwait(&cond, &verrou, &time);
        pthread_mutex_unlock(&verrou);

        i++;
    }

    pthread_cond_destroy(&cond);
    pthread_mutex_destroy(&verrou);

    return NULL;
}
/**
 * this program prints "la tache blabla" every 5 secs
 */
int main(void) {
    pthread_t tache1;

    // La tache1 est périodique de période 5s
    pthread_create(&tache1, NULL, tachePeriodique, (void*)5);

    pthread_join(tache1, NULL);
    return 0;
}
