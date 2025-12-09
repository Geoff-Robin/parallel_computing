#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the total size of the array
#define GLOBAL_SIZE 12 
#define FACTOR 2

int main(int argc, char** argv) {
    int rank, size;
    
    // Initialize the MPI environment
    MPI_Init(&argc, &argv);

    // Get the number of processes and the rank of this process
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    
    // Check if the global size is divisible by the number of processes
    if (GLOBAL_SIZE % size != 0) {
        if (rank == 0) {
            fprintf(stderr, "Error: Global array size must be divisible by the number of processes.\n");
        }
        MPI_Finalize();
        return 1;
    }

    int local_size = GLOBAL_SIZE / size;
    int *global_array = NULL;
    int *local_array = (int *)malloc(local_size * sizeof(int));
    int *result_array = NULL; // Only used by root for final result

    // 1. Root Process (Rank 0) Setup
    if (rank == 0) {
        // Allocate and initialize the main array on the root
        global_array = (int *)malloc(GLOBAL_SIZE * sizeof(int));
        result_array = (int *)malloc(GLOBAL_SIZE * sizeof(int));
        
        printf("Initial Array on Rank 0: [ ");
        for (int i = 0; i < GLOBAL_SIZE; i++) {
            global_array[i] = i + 1; // Example data: 1, 2, 3, 4, ...
            printf("%d ", global_array[i]);
        }
        printf("]\n");
        printf("Factor: %d\n", FACTOR);
        printf("------------------------------------\n");
    }

    // 2. Scatter the data from Rank 0 to all processes
    // MPI_Scatter(send_buf, send_count, send_type, recv_buf, recv_count, recv_type, root, communicator)
    MPI_Scatter(global_array, local_size, MPI_INT, 
                local_array, local_size, MPI_INT, 
                0, MPI_COMM_WORLD);

    // 3. Parallel Computation (Element-wise multiplication)
    printf("Process %d received: [ ", rank);
    for (int i = 0; i < local_size; i++) {
        printf("%d ", local_array[i]);
        local_array[i] = local_array[i] * FACTOR;
    }
    printf("]\n");
    
    printf("Process %d calculated local result: [ ", rank);
    for (int i = 0; i < local_size; i++) {
        printf("%d ", local_array[i]);
    }
    printf("]\n");

    // 4. Gather the results back to the root process (Rank 0)
    // The locally computed array (`local_array`) is the send buffer.
    // The final `result_array` on Rank 0 is the receive buffer.
    // MPI_Gather(send_buf, send_count, send_type, recv_buf, recv_count, recv_type, root, communicator)
    MPI_Gather(local_array, local_size, MPI_INT, 
               result_array, local_size, MPI_INT, 
               0, MPI_COMM_WORLD);

    // 5. Final Output on Root Process (Rank 0)
    if (rank == 0) {
        printf("------------------------------------\n");
        printf("Final Array on Rank 0: [ ");
        for (int i = 0; i < GLOBAL_SIZE; i++) {
            printf("%d ", result_array[i]);
        }
        printf("]\n");

        free(global_array);
        free(result_array);
    }

    free(local_array);
    
    // Finalize the MPI environment
    MPI_Finalize();
    
    return 0;
}   