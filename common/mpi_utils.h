#ifndef TP6_MPI_MPI_UTILS_H
#define TP6_MPI_MPI_UTILS_H

#include <mpi.h>
#include <stddef.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

#define MPI_CHECK(call)                                                        \
    do {                                                                       \
        int _mpi_check_err = (call);                                           \
        if (_mpi_check_err != MPI_SUCCESS) {                                   \
            char _mpi_check_errstr[MPI_MAX_ERROR_STRING];                      \
            int _mpi_check_len = 0;                                            \
            MPI_Error_string(_mpi_check_err, _mpi_check_errstr, &_mpi_check_len); \
            fprintf(stderr, "MPI error: %s\n", _mpi_check_errstr);             \
            MPI_Abort(MPI_COMM_WORLD, _mpi_check_err);                         \
        }                                                                      \
    } while (0)

int mpi_rank(MPI_Comm comm);
int mpi_size(MPI_Comm comm);
void *xmalloc(size_t nbytes);

void compute_counts_displs_1d(int n, int p, int *counts, int *displs);

#ifdef __cplusplus
}
#endif

#endif
