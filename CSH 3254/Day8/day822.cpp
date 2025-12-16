#include<stdio.h>
#include<mpi.h>

int main() {
	int np;
	int pid;
	int mul;


	MPI_Init(NULL, NULL);
	MPI_Comm_size(MPI_COMM_WORLD, &np);
	MPI_Comm_rank(MPI_COMM_WORLD, &pid);
	MPI_Status sta;
	int arr[12];
	int recvarray[144];
	int value[16];
	int mult[12];
	int val[12];
	int recvarr[12];

	if (pid == 0) {
		for (int i = 0; i < 12; i++) {
			mult[i] = i + 1;
			arr[i] = i + 4;
		}
	}

	if(pid<4)
	{
		MPI_Send(&arr[0], 4, MPI_INT, &val[0], 4, MPI_INT, 0, MPI_COMM_WORLD);
		MPI_Send(&mult[0], 4, MPI_INT, &val[0], 4, MPI_INT, 0, MPI_COMM_WORLD);
	}
	if (pid < 8 && pid>3)
	{
		MPI_Send(&arr[4], 4, MPI_INT, &val[4], 4, MPI_INT, 0, MPI_COMM_WORLD);
		MPI_Scatter(&mult[4], 4, MPI_INT, &val[4], 4, MPI_INT, 0, MPI_COMM_WORLD);
	}
	if (pid > 8)
	{
		MPI_Scatter(&arr[8], 4, MPI_INT, &val[8], 4, MPI_INT, 0, MPI_COMM_WORLD);
		MPI_Scatter(&mult[8], 4, MPI_INT, &val[8], 4, MPI_INT, 0, MPI_COMM_WORLD);
	}
	
		

		for (int i = 0; i < 4; i++) {
			value[i] = val[0] * recvarr[i];
			printf("%d * %d = %d\n", val[0], recvarr[i], value[i]);
		}
	
	
	printf("The value I sent is table of %d \n", val[0]);

	MPI_Gather(&value, 12, MPI_INT, &recvarray, 12, MPI_INT, 0, MPI_COMM_WORLD);

	if (pid == 0) {
		printf("The value I received is \n");
		for (int i = 0; i < 144; i++) {

			printf("%d , ", recvarray[i]);
			if (i % 12 == 0) {
				printf("\n");
			}
		}

	}

	MPI_Finalize();
	return 0;
}
