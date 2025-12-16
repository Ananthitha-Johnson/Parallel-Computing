#include<stdio.h>
#include<mpi.h>

int main2() {
	int np;
	int pid;

	MPI_Init(NULL, NULL);
	MPI_Comm_size(MPI_COMM_WORLD, &np);
	MPI_Comm_rank(MPI_COMM_WORLD, &pid);
	MPI_Status sta;

	if (pid == 0) {

		int fact = 1;
		printf("X");
	}
	MPI_Finalize();
	return 0;
}