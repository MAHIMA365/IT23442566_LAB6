#include <mpi.h>
#include <stdio.h>

int main(int argc, char* argv[]) {
    int rank;
    int data = 42;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    if (rank == 0) {
        MPI_Send(&data, 1, MPI_INT, 1, 0, MPI_COMM_WORLD);
        printf("Process 0 sent data = %d\n", data);
    } else if (rank == 1) {
        // Expecting data from a wrong source (2)
        MPI_Recv(&data, 1, MPI_INT, 2, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        printf("Process 1 received data = %d\n", data);
    }

    MPI_Finalize();
    return 0;
}

