#include "mpi_utils.h"

#include <stdio.h>
#include <stdlib.h>

int mpi_rank(MPI_Comm comm) {
    int r = 0;
    MPI_CHECK(MPI_Comm_rank(comm, &r));
    return r;
}

int mpi_size(MPI_Comm comm) {
    int s = 1;
    MPI_CHECK(MPI_Comm_size(comm, &s));
    return s;
}

void *xmalloc(size_t nbytes) {
    void *p = malloc(nbytes);
    if (!p && nbytes != 0) {
        fprintf(stderr, "malloc(%zu) failed\n", nbytes);
        MPI_Abort(MPI_COMM_WORLD, 1);
    }
    return p;
}

void compute_counts_displs_1d(int n, int p, int *counts, int *displs) {
    int base = (p > 0) ? (n / p) : 0;
    int rem = (p > 0) ? (n % p) : 0;

    int disp = 0;
    for (int r = 0; r < p; ++r) {
        counts[r] = base + (r < rem ? 1 : 0);
        displs[r] = disp;
        disp += counts[r];
    }
}
