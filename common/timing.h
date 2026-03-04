#ifndef TP6_MPI_TIMING_H
#define TP6_MPI_TIMING_H

#include <mpi.h>

typedef struct {
    double t0;
    double t1;
} mpi_timer_t;

void timer_start(mpi_timer_t *timer, MPI_Comm comm);
void timer_stop(mpi_timer_t *timer, MPI_Comm comm);
double timer_seconds(const mpi_timer_t *timer);

#endif
