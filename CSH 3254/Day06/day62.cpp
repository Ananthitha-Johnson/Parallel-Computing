#include<stdio.h>
#include<mpi.h>

int main1() {
	int np;
	int pid;

	MPI_Init(NULL, NULL);
	MPI_Comm_size(MPI_COMM_WORLD, &np);
	MPI_Comm_rank(MPI_COMM_WORLD, &pid);
	MPI_Status sta;
	int a;

	if (pid == 0) {
		a = 30;
	}
	MPI_Bcast(&a,1,MPI_INT,0,MPI_COMM_WORLD);
	
	printf("My process id is %d Recieved data is %d\n", pid,a);
	
	

	MPI_Finalize();
	return 0;
}