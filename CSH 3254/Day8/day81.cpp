#include<stdio.h>
#include<mpi.h>

int main1() {
	int np;
	int pid;
	int mul;
	

	MPI_Init(NULL, NULL);
	MPI_Comm_size(MPI_COMM_WORLD, &np);
	MPI_Comm_rank(MPI_COMM_WORLD, &pid);
	MPI_Status sta;
	int arr[6];
	int recvarray[6];

	if (pid == 0) {
		mul = 2;
		arr[0] = 1;
		arr[1] = 2;
		arr[2] = 3;
		arr[3] = 4;
		arr[4] = 5;
		arr[5] = 6;
	}
	MPI_Bcast(&mul, 1, MPI_INT, 0, MPI_COMM_WORLD);
	int recvarr[1];
	MPI_Scatter(&arr, 1, MPI_INT, &recvarr, 1, MPI_INT, 0, MPI_COMM_WORLD);
	printf("My process id is %d Recieved data is %d and \n", pid,mul);
	printf("%d\n",recvarr[0]);
	int value = mul * recvarr[0];
	printf("The value I sent is %d \n",value);

	MPI_Gather(&value, 1, MPI_INT, &recvarray, 1, MPI_INT, 0, MPI_COMM_WORLD);

	if (pid == 0) {
		printf("The value I received is \n");
		for (int i = 0; i < 6; i++) {
			printf("%d ", recvarray[i]);
		}
		printf("\n");
	}

	MPI_Finalize();
	return 0;
}