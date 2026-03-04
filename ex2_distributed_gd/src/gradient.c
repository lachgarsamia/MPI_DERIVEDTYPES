#include "gradient.h"

#include <string.h>

double predict(const double *w, const double *x) {
    double yhat = 0.0;
    for (int j = 0; j < N_FEATURES; ++j) {
        yhat += w[j] * x[j];
    }
    return yhat;
}

void compute_local_gradient_and_loss(const Sample *samples, int local_n,
                                     const double *w,
                                     double *grad_out,
                                     double *loss_sum_out) {
    memset(grad_out, 0, (size_t)N_FEATURES * sizeof(double));
    *loss_sum_out = 0.0;

    for (int i = 0; i < local_n; ++i) {
        double yhat = predict(w, samples[i].x);
        double err = yhat - samples[i].y;
        *loss_sum_out += err * err;

        for (int j = 0; j < N_FEATURES; ++j) {
            grad_out[j] += err * samples[i].x[j];
        }
    }
}
