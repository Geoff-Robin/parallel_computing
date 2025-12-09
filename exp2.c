#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

int main() {
    int n, n_threads;
    printf("Enter the number of tasks (iterations): ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        fprintf(stderr, "Invalid number of tasks.\n");
        return 1;
    }
    n_threads = 12; 
    omp_set_num_threads(n_threads);
    printf("Enter the number of threads: %d\n", n_threads);
    printf("--------------------------------------\n");
    #pragma omp parallel for schedule(static, 2)
    for (int i = 0; i < n; i++) {
        int thread_id = omp_get_thread_num();
        printf("Thread %d executes iteration %d\n", thread_id, i);
    }

    return 0;
}