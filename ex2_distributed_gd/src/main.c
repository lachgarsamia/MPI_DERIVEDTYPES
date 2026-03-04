#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "data.h"
#include "gradient.h"
#include "io.h"
#include "mpi_types.h"
#include "mpi_utils.h"
#include "timing.h"

static void usage(const char *prog) {
    fprintf(stderr,
            "Usage: %s -n N [--epochs E] [--lr alpha] [--tol eps] [--seed S] [--csv PATH] [--quiet]\n"
            "Distributed batch gradient descent with MPI derived type (Sample).\n",
            prog);
}

static int parse_int_arg(const char *s, int *out) {
    char *end = NULL;
    long v = strtol(s, &end, 10);
    if (!s[0] || (end && *end != '\0')) return 0;
    if (v <= 0 || v > 1000000000L) return 0;
    *out = (int)v;
    return 1;
}

static int parse_uint_arg(const char *s, unsigned int *out) {
    char *end = NULL;
    unsigned long v = strtoul(s, &end, 10);
    if (!s[0] || (end && *end != '\0')) return 0;
    if (v > 0xFFFFFFFFUL) return 0;
    *out = (unsigned int)v;
    return 1;
}

static int parse_double_arg(const char *s, double *out) {
    char *end = NULL;
    double v = strtod(s, &end);
    if (!s[0] || (end && *end != '\0')) return 0;
    *out = v;
    return 1;
}

int main(int argc, char **argv) {
    MPI_CHECK(MPI_Init(&argc, &argv));

    MPI_Comm comm = MPI_COMM_WORLD;
    int rank = mpi_rank(comm);
    int size = mpi_size(comm);

    int n_samples = 0;
    int max_epochs = 2000;
    double lr = 0.03;
    double tol = 1e-2;
    unsigned int seed = 42;
    const char *csv_path = NULL;
    int quiet = 0;

    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "-n") == 0 && i + 1 < argc) {
            if (!parse_int_arg(argv[++i], &n_samples)) {
                if (rank == 0) fprintf(stderr, "Invalid N: %s\n", argv[i]);
                usage(argv[0]);
                MPI_Finalize();
                return 2;
            }
        } else if (strcmp(argv[i], "--epochs") == 0 && i + 1 < argc) {
            if (!parse_int_arg(argv[++i], &max_epochs)) {
                if (rank == 0) fprintf(stderr, "Invalid epochs: %s\n", argv[i]);
                usage(argv[0]);
                MPI_Finalize();
                return 2;
            }
        } else if (strcmp(argv[i], "--lr") == 0 && i + 1 < argc) {
            if (!parse_double_arg(argv[++i], &lr) || lr <= 0.0) {
                if (rank == 0) fprintf(stderr, "Invalid learning rate: %s\n", argv[i]);
                usage(argv[0]);
                MPI_Finalize();
                return 2;
            }
        } else if (strcmp(argv[i], "--tol") == 0 && i + 1 < argc) {
            if (!parse_double_arg(argv[++i], &tol) || tol <= 0.0) {
                if (rank == 0) fprintf(stderr, "Invalid tolerance: %s\n", argv[i]);
                usage(argv[0]);
                MPI_Finalize();
                return 2;
            }
        } else if (strcmp(argv[i], "--seed") == 0 && i + 1 < argc) {
            if (!parse_uint_arg(argv[++i], &seed)) {
                if (rank == 0) fprintf(stderr, "Invalid seed: %s\n", argv[i]);
                usage(argv[0]);
                MPI_Finalize();
                return 2;
            }
        } else if (strcmp(argv[i], "--csv") == 0 && i + 1 < argc) {
            csv_path = argv[++i];
        } else if (strcmp(argv[i], "--quiet") == 0) {
            quiet = 1;
        } else {
            if (rank == 0) fprintf(stderr, "Unknown argument: %s\n", argv[i]);
            usage(argv[0]);
            MPI_Finalize();
            return 2;
        }
    }

    if (n_samples <= 0) {
        if (rank == 0) {
            fprintf(stderr, "Missing required -n N\n");
            usage(argv[0]);
        }
        MPI_Finalize();
        return 2;
    }

    int *counts = (int *)xmalloc((size_t)size * sizeof(int));
    int *displs = (int *)xmalloc((size_t)size * sizeof(int));
    compute_counts_displs_1d(n_samples, size, counts, displs);

    int local_n = counts[rank];
    Sample *local_data = (Sample *)xmalloc((size_t)local_n * sizeof(Sample));

    Sample *all_data = NULL;
    if (rank == 0) {
        all_data = (Sample *)xmalloc((size_t)n_samples * sizeof(Sample));
        generate_data(all_data, n_samples, seed);
    }

    MPI_Datatype sample_type = create_sample_mpi_type();
    MPI_CHECK(MPI_Scatterv(all_data, counts, displs, sample_type,
                           local_data, local_n, sample_type,
                           0, comm));

    double w[N_FEATURES] = {0.0};
    double local_grad[N_FEATURES] = {0.0};
    double global_grad[N_FEATURES] = {0.0};

    double final_mse = 0.0;
    int final_epoch = max_epochs;

    mpi_timer_t timer;
    timer_start(&timer, comm);

    for (int epoch = 1; epoch <= max_epochs; ++epoch) {
        double local_loss_sum = 0.0;
        double global_loss_sum = 0.0;
        int stop_flag = 0;

        compute_local_gradient_and_loss(local_data, local_n, w, local_grad, &local_loss_sum);

        MPI_CHECK(MPI_Reduce(local_grad, global_grad, N_FEATURES, MPI_DOUBLE, MPI_SUM, 0, comm));
        MPI_CHECK(MPI_Reduce(&local_loss_sum, &global_loss_sum, 1, MPI_DOUBLE, MPI_SUM, 0, comm));

        if (rank == 0) {
            final_mse = global_loss_sum / (double)n_samples;

            for (int j = 0; j < N_FEATURES; ++j) {
                w[j] -= lr * (global_grad[j] / (double)n_samples);
            }

            if (!quiet && epoch % 10 == 0) {
                printf("Epoch %d | Loss (MSE): %.6f | w[0]: %.4f, w[1]: %.4f\n",
                       epoch, final_mse, w[0], w[1]);
            }

            if (final_mse < tol) {
                stop_flag = 1;
                final_epoch = epoch;
                if (!quiet) {
                    printf("Early stopping at epoch %d -- loss %.6f < %.1e\n",
                           epoch, final_mse, tol);
                }
            }
        }

        MPI_CHECK(MPI_Bcast(w, N_FEATURES, MPI_DOUBLE, 0, comm));
        MPI_CHECK(MPI_Bcast(&stop_flag, 1, MPI_INT, 0, comm));

        if (stop_flag) {
            break;
        }
    }

    timer_stop(&timer, comm);
    double elapsed = timer_seconds(&timer);

    if (rank == 0) {
        printf("Training time: %.6f seconds (MPI)\n", elapsed);
        printf("RESULT N=%d P=%d epochs=%d time=%.9f mse=%.9f w0=%.6f w1=%.6f\n",
               n_samples, size, final_epoch, elapsed, final_mse, w[0], w[1]);
        fflush(stdout);

        if (csv_path) {
            char row[256];
            snprintf(row, sizeof(row), "%d,%d,%d,%.9f,%.9f", n_samples, size,
                     final_epoch, elapsed, final_mse);
            (void)csv_append_row(csv_path, "N,P,epochs,time,mse", row);
        }
    }

    MPI_CHECK(MPI_Type_free(&sample_type));

    free(local_data);
    free(displs);
    free(counts);
    if (rank == 0) {
        free(all_data);
    }

    MPI_CHECK(MPI_Finalize());
    return 0;
}
