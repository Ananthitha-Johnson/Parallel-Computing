#include<stdio.h>
#include<mpi.h>

int main2() {
	int np;
	int pid;
	int mul;


	MPI_Init(NULL, NULL);
	MPI_Comm_size(MPI_COMM_WORLD, &np);
	MPI_Comm_rank(MPI_COMM_WORLD, &pid);
	MPI_Status sta;
	int arr[12];
	int recvarray[144];
	int value[12];
	int mult[12];

	if (pid == 0) {
		for (int i = 0; i < 12; i++) {
			mult[i] = i + 1;
			arr[i] = i + 4;
		}	
	}
	
	MPI_Bcast(&mult, 12, MPI_INT, 0, MPI_COMM_WORLD);
	int val[1];
	MPI_Scatter(&arr, 1, MPI_INT, &val, 1, MPI_INT, 0, MPI_COMM_WORLD);
	printf("My process id is %d Recieved data is %d and \n", pid, val[0]);
	
		for (int i = 0; i < 12; i++) {
			value[i] = val[0] * mult[i];
			printf("%d * %d = %d\n", val[0], mult[i], value[i]);
		}

	printf("The value I sent is table of %d \n",val[0]);

	MPI_Gather(&value, 12, MPI_INT, &recvarray, 12, MPI_INT, 0, MPI_COMM_WORLD);

	if (pid == 0) {
		printf("The final value I received is \n");
		for (int i = 0; i < 108; i++) {
		
				printf("%d , ", recvarray[i]);
				if (i % 12 == 0) {
					printf("\n");
				}
		}
		printf("\n");

	}

	MPI_Finalize();
	return 0;
}