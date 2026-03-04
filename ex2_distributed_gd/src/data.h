#ifndef TP6_MPI_EX2_DATA_H
#define TP6_MPI_EX2_DATA_H

#include "config.h"

typedef struct {
    double x[N_FEATURES];
    double y;
} Sample;

void generate_data(Sample *samples, int n_samples, unsigned int seed);

#endif
