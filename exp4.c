#include <stdio.h>
#include <omp.h>
#include <time.h>
#include <math.h>

// Helper function to check for primality
int is_prime(int n) {
    if (n <= 1) return 0; // Not prime
    if (n <= 3) return 1; // Prime
    if (n % 2 == 0 || n % 3 == 0) return 0; // Skip multiples of 2 and 3
    
    // Check for factors up to sqrt(n)
    for (int i = 5; i * i <= n; i = i + 6) {
        if (n % i == 0 || n % (i + 2) == 0)
            return 0; // Not prime
    }
    return 1; // Prime
}

int main() {
    long int n = 0;
    clock_t start, end;
    double cpu_time;
    
    printf("Enter the range (n) to find primes from 1 to n: "); 
    scanf("%ld", &n);

    // ------------------ 1. SEQUENTIAL CALCULATION ------------------
    printf("\nFinding primes serially...\n");
    start = clock();
    
    // Serial loop
    for (int i = 1; i <= n; i++) {
        is_prime(i); 
    }
    
    end = clock();
    cpu_time = ((double) (end - start)) / CLOCKS_PER_SEC; 
    printf("Time to compute prime numbers serially: %f\n", cpu_time);

    // ------------------ 2. PARALLEL CALCULATION ------------------
    printf("\nFinding primes in parallel...\n");
    start = clock();
    
    // Parallel loop using the 'parallel for' directive
    #pragma omp parallel for
    for (int i = 1; i <= n; i++) { 
        is_prime(i); 
    } 
    
    end = clock();
    cpu_time = ((double) (end - start)) / CLOCKS_PER_SEC; 
    printf("Time to compute prime numbers Parallel: %f\n", cpu_time); 

    return 0;
}