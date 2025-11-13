#include <stdio.h>
#include <pthread.h>
#define ARRAY_SIZE 10


typedef struct {

    int* array;

    int start;

    int end;

} thread_data_t;


void* partial_sum(void* arg) {

    thread_data_t* data = (thread_data_t*)arg;

    int sum = 0;



    for(int i = data->start; i < data->end; i++) {

        sum += data->array[i];
    }

    printf("Partial sum from index %d to %d: %d\n", data->start, data->end - 1, sum);

    pthread_exit(NULL);


}

int main() {

    int array[ARRAY_SIZE] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    printf("Array: {1, 2, 3, 4, 5, 6, 7, 8, 9, 10}\n");

    pthread_t threads[2];
    thread_data_t thread_data[2];


    int mid = ARRAY_SIZE / 2;


    thread_data[0].array = array;
    thread_data[0].start = 0;
    thread_data[0].end = mid;

    pthread_create(&threads[0], NULL, partial_sum, &thread_data[0]);


    thread_data[1].array = array;
    thread_data[1].start = mid;
    thread_data[1].end = ARRAY_SIZE;

    pthread_create(&threads[1], NULL, partial_sum, &thread_data[1]);


    pthread_join(threads[0], NULL);
    pthread_join(threads[1], NULL);





    printf("Array processing complete.\n");




    return 0;



}
