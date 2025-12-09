#include <stdio.h>
#include <omp.h>
#include <time.h> 

// Forward declaration of the parallel function
long int fib(long int n); 

// --------------------- SERIAL FIBONACCI FUNCTION --------------------- 
// Serial Fibonacci calculation function 
long int ser_fib(long int n) { 
    if (n < 2) 
        return n;
    
    long int x, y; 
    x = ser_fib(n - 1); // Note: Call to serial function
    y = ser_fib(n - 2); // Note: Call to serial function
    return x + y; 
} 

// --------------------- PARALLEL FIBONACCI FUNCTION --------------------- 
long int fib(long int n) { 
    if (n < 2) 
        return n;
    
    long int x, y; 
    
    // Create a task for fib(n-1) and share the result variable x
    #pragma omp task shared(x) 
    x = fib(n - 1);
    
    // Create a task for fib(n-2) and share the result variable y
    #pragma omp task shared(y) 
    y = fib(n - 2); 
    
    // Wait for the two child tasks to complete
    #pragma omp taskwait 
    
    return x + y; 
} 

// --------------------- MAIN FUNCTION --------------------- 
int main() { 
    long int n = 10, result; 
    clock_t start, end; 
    double cpu_time;
    
    printf("\n enter the value of n: "); 
    scanf("%ld",&n); 
    
    // ---------- PARALLEL CALCULATION ----------
    start = clock(); 
    #pragma omp parallel 
    { 
        #pragma omp single 
        result = fib(n); 
    } 
    end = clock();
    
    cpu_time = ((double) (end - start)) / CLOCKS_PER_SEC; 
    printf("\nFibonacci(%ld) = %ld\n", n, result);
    printf("The time used to execute the program in parallel mode = %f seconds\n", cpu_time); 

    // ---------- SEQUENTIAL CALCULATION ----------
    start = clock(); 
    result = ser_fib(n); 
    end = clock();
    
    cpu_time = ((double) (end - start)) / CLOCKS_PER_SEC; 
    printf("\nFibonacci(%ld) = %ld\n", n, result);
    printf("The time used to execute the program in sequential mode = %f seconds\n", cpu_time);
    
    return 0;
}