#include<stdio.h>
#include<mpi.h>

int main2() {
	int np;
	int pid;

	MPI_Init(NULL, NULL);
	MPI_Comm_size(MPI_COMM_WORLD, &np);
	MPI_Comm_rank(MPI_COMM_WORLD, &pid);
	MPI_Status sta;
	int arr[6];

	if (pid == 0) {
		arr[0] = 1;
		arr[1] = 2;
		arr[2] = 3;
		arr[3] = 4;
		arr[4] = 5;
		arr[5] = 6;
	}
	int recvarr[2];
	MPI_Scatter(&arr,2,MPI_INT,&recvarr,2,MPI_INT,0,MPI_COMM_WORLD);
	printf("My process id is %d Recieved data is \n", pid);
	for (int i = 0; i < 2; i++) {
		printf("%d",recvarr[i]);
	}
	printf("\n");
	
	MPI_Finalize();
	return 0;
}