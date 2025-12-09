#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a large array size (must be divisible by the number of processes for simplicity)
#define N 1000000 

int main(int argc, char** argv) {
    int rank, size;
    double start_time, end_time;

    // Initialize the MPI environment
    MPI_Init(&argc, &argv);

    // Get the number of processes and the rank of this process
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    
    // Check if N is divisible by size (for simplicity in this basic program)
    if (N % size != 0) {
        if (rank == 0) {
            fprintf(stderr, "Error: Array size N must be divisible by the number of processes.\n");
        }
        MPI_Finalize();
        return 1;
    }
    
    // 1. Determine local array size and allocate memory
    int local_n = N / size;
    long long *local_array = (long long *)malloc(local_n * sizeof(long long));
    
    // 2. Initialize local data (simplified: each process initializes its own block)
    // For a real scenario, this data would typically be scattered from a master array.
    srand(time(NULL) + rank); // Seed random number generator differently for each process
    for (int i = 0; i < local_n; i++) {
        local_array[i] = (long long)(rand() % 10); 
    }

    // Start timing from the beginning of the computation (after setup)
    MPI_Barrier(MPI_COMM_WORLD); // Ensure all processes start timing together
    start_time = MPI_Wtime();

    // 3. Local Sum Calculation
    long long local_sum = 0;
    for (int i = 0; i < local_n; i++) {
        local_sum += local_array[i];
    }
    
    // 4. Global Reduction Operation
    long long global_sum = 0;
    
    // MPI_Reduce(send_buf, recv_buf, count, datatype, op, root, communicator)
    MPI_Reduce(&local_sum, &global_sum, 1, MPI_LONG_LONG, MPI_SUM, 0, MPI_COMM_WORLD);

    // Stop timing
    end_time = MPI_Wtime();

    // 5. Output the result on the root process (Rank 0)
    if (rank == 0) {
        printf("Total array size N = %d\n", N);
        printf("Number of processes = %d\n", size);
        printf("Calculated Global Sum: %lld\n", global_sum);
        printf("Total Parallel Time: %.6f seconds\n", end_time - start_time);
    }
    
    free(local_array);

    // Finalize the MPI environment
    MPI_Finalize();
    
    return 0;
}