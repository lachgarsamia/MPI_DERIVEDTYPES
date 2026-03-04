#include "mpi_types.h"

#include <stddef.h>

#include "data.h"
#include "mpi_utils.h"

MPI_Datatype create_sample_mpi_type(void) {
    MPI_Datatype sample_type;

    int block_lengths[2] = {N_FEATURES, 1};
    MPI_Aint displs[2];
    MPI_Datatype types[2] = {MPI_DOUBLE, MPI_DOUBLE};

    displs[0] = offsetof(Sample, x);
    displs[1] = offsetof(Sample, y);

    MPI_CHECK(MPI_Type_create_struct(2, block_lengths, displs, types, &sample_type));
    MPI_CHECK(MPI_Type_commit(&sample_type));

    return sample_type;
}
