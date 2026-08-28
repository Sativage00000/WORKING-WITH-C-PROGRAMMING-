#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>




double pi = 0.0;  // Global variable to represnt Pi
pthread_mutex_t pi_mutex;  // i used mutex for safe access to Pi

void *calculate_pi(void *arg) {
    long long *range = (long long *)arg;
    long long start = range[0];
    long long end = range[1];
    double sum_of = 0.0;





    // with the use of Leibniz formula to compute the patial sum 
    for (long long i = start; i < end; i++) {
        sum_of += (i % 2 == 0 ? 1.0 : -1.0) / (2 * i + 1);
    }

    
    pthread_mutex_lock(&pi_mutex);
    pi += sum_of;
    pthread_mutex_unlock(&pi_mutex);

    free(arg);  
    return NULL;
}




int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Error: Please provide the number of iterations and the number of threads.\n");
        exit(1);
    }

    long long total_iterations = atoll(argv[1]);
    int num_threads = atoi(argv[2]);

    long long chunk_size = total_iterations / num_threads;
    long long remaining_iterations = total_iterations % num_threads;

    pthread_t *threads = malloc(sizeof(pthread_t) * num_threads);

    pthread_mutex_init(&pi_mutex, NULL);

    long long current_start = 0;
    for (int i = 0; i < num_threads; i++) {
        long long *thread_data = malloc(2 * sizeof(long long));
        thread_data[0] = current_start;
        thread_data[1] = current_start + chunk_size + (i < remaining_iterations ? 1 : 0);
        current_start = thread_data[1];

        pthread_create(&threads[i], NULL, calculate_pi, thread_data);
    }




    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    pi *= 4.0;

    printf("The calculated value of Pi is: %.15f\n", pi);

    pthread_mutex_destroy(&pi_mutex);
    free(threads);

    return 0;
}

