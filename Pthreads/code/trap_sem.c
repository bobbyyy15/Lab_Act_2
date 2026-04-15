#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

long long thread_count;
double a = 0.0;
double b = 10.0;
int n = 1000000;
double total_integral = 0.0; 

sem_t sem;

double f(double x) {
    return x * x;
}

void* Trap(void* rank) {
    long long my_rank = (long long)rank;
    
    double h = (b - a) / n;
    int local_n = n / thread_count;
    double local_a = a + my_rank * local_n * h;
    double local_b = local_a + local_n * h;
    
    double local_integral = (f(local_a) + f(local_b)) / 2.0;
    for (int i = 1; i <= local_n - 1; i++) {
        double x_i = local_a + i * h;
        local_integral += f(x_i);
    }
    local_integral = local_integral * h;

    sem_wait(&sem);
    total_integral += local_integral;
    sem_post(&sem);
    
    return NULL;
}

int main(int argc, char* argv[]) {
    long long thread;
    pthread_t* thread_handles;
    
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <number_of_threads>\n", argv[0]);
        exit(0);
    }
    thread_count = strtol(argv[1], NULL, 10);
    thread_handles = malloc(thread_count * sizeof(pthread_t));
    
    sem_init(&sem, 0, 1);
    
    for (thread = 0; thread < thread_count; thread++) {
        pthread_create(&thread_handles[thread], NULL, Trap, (void*)thread);
    }
    
    for (thread = 0; thread < thread_count; thread++) {
        pthread_join(thread_handles[thread], NULL);
    }
    
    printf("With n = %d trapezoids, our estimate\n", n);
    printf("of the integral from %f to %f = %f\n", a, b, total_integral);
    
    sem_destroy(&sem);
    free(thread_handles);
    
    return 0;
}