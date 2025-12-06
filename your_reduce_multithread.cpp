#include "your_reduce.h"
#include <mpi.h>
#include <cstring>

void YOUR_Reduce(const int *sendbuf, int *recvbuf, int count) {
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if(size == 2) {
        if(rank == 1) {
            MPI_Send(sendbuf, count, MPI_INT, 0, 0, MPI_COMM_WORLD);
        } else if(rank == 0) {
            MPI_Recv(recvbuf, count, MPI_INT, 1, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            #pragma omp parallel for
            for(int i=0;i<count;i++)
                recvbuf[i] += sendbuf[i];
        }
    } else if(size == 4) {
        if(rank == 1) {
            MPI_Send(sendbuf, count, MPI_INT, 0, 0, MPI_COMM_WORLD);
        } else if(rank == 3) {
            MPI_Send(sendbuf, count, MPI_INT, 2, 0, MPI_COMM_WORLD);
        } else if(rank == 2) {
            MPI_Recv(recvbuf, count, MPI_INT, 3, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

            #pragma omp parallel for
            for(int i=0;i<count;i++)
                recvbuf[i] += sendbuf[i];

            MPI_Send(recvbuf, count, MPI_INT, 0, 0, MPI_COMM_WORLD);
        } else if(rank == 0) {
            MPI_Recv(recvbuf, count, MPI_INT, 1, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);   
            #pragma omp parallel for
            for(int i=0;i<count;i++)
                recvbuf[i] += sendbuf[i];
            int *tmp = new int[count];
            MPI_Recv(tmp, count, MPI_INT, 2, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

            #pragma omp parallel for
            for(int i=0;i<count;i++)
                recvbuf[i] += tmp[i];
            delete[] tmp;
        }
    }
}
