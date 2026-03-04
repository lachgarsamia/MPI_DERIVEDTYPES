#include "data.h"

#include <stdlib.h>

static double rand_unit(void) {
    return (double)rand() / (double)RAND_MAX;
}

void generate_data(Sample *samples, int n_samples, unsigned int seed) {
    static const double true_w[N_FEATURES] = {1.9, -0.95, 0.5, 0.25, -1.2};
    const double bias = 0.3;

    srand(seed);

    for (int i = 0; i < n_samples; ++i) {
        double y = bias;

        for (int j = 0; j < N_FEATURES; ++j) {
            double x = 2.0 * rand_unit() - 1.0;
            samples[i].x[j] = x;
            y += true_w[j] * x;
        }

        /* Small noise to keep training realistic. */
        y += 0.01 * (2.0 * rand_unit() - 1.0);
        samples[i].y = y;
    }
}
