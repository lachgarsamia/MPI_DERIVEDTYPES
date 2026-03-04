CC      := mpicc
CFLAGS  := -O2 -std=c11 -Wall -Wextra -Wpedantic
INCLUDES:= -I../common
BIN     := transpose_ex1
SRC     := src/main.c ../common/mpi_utils.c

all: $(BIN)

$(BIN): $(SRC)
	$(CC) $(CFLAGS) $(INCLUDES) -o $@ $(SRC)

clean:
	rm -f $(BIN)

.PHONY: all clean
