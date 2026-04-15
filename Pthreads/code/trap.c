#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

int thread_count;
double a = 0.0;           
double b = 10.0;          
int n = 1000000;          

double total_integral = 0.0; 

pthread_mutex_t mutex;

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
    
    pthread_mutex_lock(&mutex);
    total_integral += local_integral; 
    pthread_mutex_unlock(&mutex);
    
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
    
    pthread_mutex_init(&mutex, NULL);
    
    for (thread = 0; thread < thread_count; thread++) {
        pthread_create(&thread_handles[thread], NULL, Trap, (void*)thread);
    }
    
    for (thread = 0; thread < thread_count; thread++) {
        pthread_join(thread_handles[thread], NULL);
    }
    
    printf("With n = %d trapezoids, our estimate\n", n);
    printf("of the integral from %f to %f = %f\n", a, b, total_integral);
    
    pthread_mutex_destroy(&mutex);
    free(thread_handles);
    
    return 0;
}