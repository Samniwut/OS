# Lab 4: build all with  make ,  remove binaries with  make clean
CC      = gcc
CFLAGS  = -Wall -Wextra -O2
LDLIBS  = -lrt
PROGS   = pipe_basic pipe_ls_wc pipe_upper pipe_capacity fifo_writer fifo_reader \
          shm_writer shm_reader shm_bounded sock_server sock_client osh_skeleton

all: $(PROGS)

clean:
	rm -f $(PROGS)
