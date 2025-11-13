#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

void* print_numbers(void* thread_id) {

    long tid = (long)thread_id;

    for(int i = 1; i <= 5; i++) {

        printf("Thread %ld: Number %d\n", tid, i);

    }

    pthread_exit(NULL);

}

int main() {

    pthread_t threads[3];
    int rc;
    long t;


    for(t = 0; t < 3; t++) {


        rc = pthread_create(&threads[t], NULL, print_numbers, (void*)t);

        if(rc) {

            printf("Error: unable to create thread %ld, %d\n", t, rc);

            return -1;

        }
    }

    for(t = 0; t < 3; t++) {

        pthread_join(threads[t], NULL);

    }


    return 0;

}
