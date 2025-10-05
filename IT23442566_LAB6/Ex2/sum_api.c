#include <mpi.h>
#include <stdio.h>

int main(int argc, char* argv[]) {
    long long int N = 10000000;
    int rank, size;
    long long int i, local_sum = 0, total_sum = 0;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    long long int start = rank * (N / size) + 1;
    long long int end = (rank + 1) * (N / size);

    for (i = start; i <= end; i++) {
        local_sum += i;
    }

    MPI_Reduce(&local_sum, &total_sum, 1, MPI_LONG_LONG, MPI_SUM, 0, MPI_COMM_WORLD);

    if (rank == 0)
        printf("Total Sum = %lld\n", total_sum);

    MPI_Finalize();
    return 0;
}

