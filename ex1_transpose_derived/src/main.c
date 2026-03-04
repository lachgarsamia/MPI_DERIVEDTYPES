#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

#include "mpi_utils.h"

#define ROWS 4
#define COLS 5

static void fill_matrix(int a[ROWS][COLS]) {
    int v = 1;
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            a[i][j] = v++;
        }
    }
}

static void print_matrix_a(const int a[ROWS][COLS]) {
    printf("Process 0 - Matrix a (%dx%d):\n", ROWS, COLS);
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            printf("%4d", a[i][j]);
        }
        printf("\n");
    }
}

static void print_matrix_at(const int at[COLS][ROWS], int rank) {
    printf("Process %d - Matrix transposee at (%dx%d):\n", rank, COLS, ROWS);
    for (int i = 0; i < COLS; ++i) {
        for (int j = 0; j < ROWS; ++j) {
            printf("%4d", at[i][j]);
        }
        printf("\n");
    }
}

int main(int argc, char **argv) {
    MPI_CHECK(MPI_Init(&argc, &argv));

    MPI_Comm comm = MPI_COMM_WORLD;
    int rank = mpi_rank(comm);
    int size = mpi_size(comm);

    if (size != 2) {
        if (rank == 0) {
            fprintf(stderr, "This exercise requires exactly 2 MPI processes.\n");
        }
        MPI_CHECK(MPI_Finalize());
        return 1;
    }

    const int tag = 42;
    int a[ROWS][COLS] = {{0}};
    int at[COLS][ROWS] = {{0}};

    if (rank == 0) {
        fill_matrix(a);
        print_matrix_a(a);
        fflush(stdout);

        MPI_CHECK(MPI_Send(&a[0][0], ROWS * COLS, MPI_INT, 1, tag, comm));
    } else if (rank == 1) {
        MPI_Datatype col_layout;
        MPI_Datatype transpose_type;

        MPI_CHECK(MPI_Type_vector(COLS, 1, ROWS, MPI_INT, &col_layout));
        MPI_CHECK(MPI_Type_create_hvector(ROWS, 1, (MPI_Aint)sizeof(int), col_layout,
                                          &transpose_type));
        MPI_CHECK(MPI_Type_commit(&transpose_type));

        MPI_Status status;
        MPI_CHECK(MPI_Recv(&at[0][0], 1, transpose_type, 0, tag, comm, &status));

        print_matrix_at(at, rank);
        fflush(stdout);

        MPI_CHECK(MPI_Type_free(&transpose_type));
        MPI_CHECK(MPI_Type_free(&col_layout));
    }

    MPI_CHECK(MPI_Finalize());
    return 0;
}
