#ifndef TP6_MPI_IO_H
#define TP6_MPI_IO_H

#ifdef __cplusplus
extern "C" {
#endif

int csv_append_row(const char *path, const char *header, const char *row);

#ifdef __cplusplus
}
#endif

#endif
