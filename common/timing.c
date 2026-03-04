#include "timing.h"

void timer_start(mpi_timer_t *timer, MPI_Comm comm) {
    MPI_Barrier(comm);
    timer->t0 = MPI_Wtime();
}

void timer_stop(mpi_timer_t *timer, MPI_Comm comm) {
    MPI_Barrier(comm);
    timer->t1 = MPI_Wtime();
}

double timer_seconds(const mpi_timer_t *timer) {
    return timer->t1 - timer->t0;
}
