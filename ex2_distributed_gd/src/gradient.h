#ifndef TP6_MPI_EX2_GRADIENT_H
#define TP6_MPI_EX2_GRADIENT_H

#include "config.h"
#include "data.h"

double predict(const double *w, const double *x);
void compute_local_gradient_and_loss(const Sample *samples, int local_n,
                                     const double *w,
                                     double *grad_out,
                                     double *loss_sum_out);

#endif
