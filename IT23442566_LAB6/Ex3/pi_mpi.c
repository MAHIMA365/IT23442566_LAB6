#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char* argv[]) {
    long long int n = 10000000;
    int rank, size;
    long long int count = 0, total = 0;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    long long int local_n = n / size;
    srand(time(NULL) + rank); // Different seed per process

    for (long long int i = 0; i < local_n; i++) {
        double x = (double)rand() / RAND_MAX;
        double y = (double)rand() / RAND_MAX;
        if (x * x + y * y <= 1.0) count++;
    }

    MPI_Reduce(&count, &total, 1, MPI_LONG_LONG, MPI_SUM, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        double pi = (4.0 * total) / n;
        printf("Estimated Pi = %f\n", pi);
    }

    MPI_Finalize();
    return 0;
}

