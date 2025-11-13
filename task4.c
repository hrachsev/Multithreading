#include <stdio.h>
#include <pthread.h>
#define NUM_COUNT 5

typedef struct {

    int number;
    int index;

} number_data_t;

void* calculate_square(void* arg) {

    number_data_t* data = (number_data_t*)arg;

    int square = data->number * data->number;


    printf("Square of %d is %d\n", data->number, square);

    pthread_exit(NULL);

}

int main() {

    int numbers[NUM_COUNT] = {1, 2, 3, 4, 5};
    pthread_t threads[NUM_COUNT];

    number_data_t thread_data[NUM_COUNT];


    for(int i = 0; i < NUM_COUNT; i++) {

        thread_data[i].number = numbers[i];
        thread_data[i].index = i;

        int rc = pthread_create(&threads[i], NULL, calculate_square, &thread_data[i]);

        if(rc) {

            printf("Error: unable to create thread for number %d, %d\n", numbers[i], rc);

            return -1;

        }
    }

    for(int i = 0; i < NUM_COUNT; i++) {

        pthread_join(threads[i], NULL);

    }


    return 0;

}
