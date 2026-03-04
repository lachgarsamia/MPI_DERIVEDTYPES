CC      := mpicc
CFLAGS  := -O2 -std=c11 -Wall -Wextra -Wpedantic
INCLUDES:= -I./src -I../common
BIN     := distrib_gd_ex2
SRC     := \
	src/main.c \
	src/data.c \
	src/gradient.c \
	src/mpi_types.c \
	../common/io.c \
	../common/mpi_utils.c \
	../common/timing.c

all: $(BIN)

$(BIN): $(SRC)
	$(CC) $(CFLAGS) $(INCLUDES) -o $@ $(SRC)

clean:
	rm -f $(BIN)

.PHONY: all clean
