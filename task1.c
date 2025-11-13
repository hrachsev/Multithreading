#include <stdio.h>
#include <pthread.h>
#include <unistd.h>





void* print_message(void* thread_id) {

   long tid = (long)thread_id;

    printf("Thread %ld is running\n", tid);
    pthread_exit(NULL);

}


int main() {

    pthread_t threads[3];
    int rc;
    long t;


    for(t = 0; t < 3; t++) {

        printf("Creating thread %ld\n", t);

        rc = pthread_create(&threads[t], NULL, print_message, (void*)t);

        if(rc) {

            printf("Error: unable to create thread, %d\n", rc);
            return -1;

        }

    }


    for(t = 0; t < 3; t++) {

        pthread_join(threads[t], NULL);

        printf("Thread %ld has completed\n", t);

    }







    return 0;

}
