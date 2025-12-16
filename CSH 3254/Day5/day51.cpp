#include<stdio.h>
#include<mpi.h>
#include<stdlib.h>

int main1() {

	int pid;
	int np;
	

	MPI_Init(NULL, NULL);
	MPI_Comm_size(MPI_COMM_WORLD, &np);
	MPI_Comm_rank(MPI_COMM_WORLD, &pid);
	MPI_Status sta;
	int arr[100];
	if (pid == 0) {

		for (int j = 0; j < 10; j++) {
			arr[j] = rand() % 1000;
		}
		
		for (int i = 0; i < 10; i++) {
			
			MPI_Send(&arr[i*10], 10, MPI_INT, i, 50, MPI_COMM_WORLD);

		}
		printf("My process id is %d and Data is\n", pid);
		
		
		int globalMaximum = 0;
		int globalMinimum = 1000;

		for (int i = 0; i < 10; i++) {
			printf("%d", arr[i]);
			if (arr[i] > globalMaximum) {
				globalMaximum = arr[i];
			}
			if (arr[i] < globalMinimum) {
				globalMinimum = arr[i];
			}
		}
		for (int i = 0; i < 10; i++) {
			int recMax, recMin;
			MPI_Recv(&recMax, 1, MPI_INT, i, 50, MPI_COMM_WORLD, &sta);
			MPI_Recv(&recMin, 1, MPI_INT, i, 51, MPI_COMM_WORLD, &sta);
			printf("From processor id %d, Recieved Max=%d,Min=%d\n",i,recMax,recMin);

			if (recMax > globalMaximum) {
				globalMaximum = recMax;
			}
			if (recMin < globalMinimum) {
				globalMinimum = recMin;
			}
		}
		printf("Global Maximum:%d , Global Minimum:%d at pid:%d\n", globalMaximum, globalMinimum, pid);


	}
	else {

		int recvarr[10];
		MPI_Recv(&recvarr, 10, MPI_INT, 0, 50, MPI_COMM_WORLD, &sta);
		printf("My process id is %d and Recieved Data is \n", pid);

		int localMaximum = 0;
		int localMinimum = 1000;

		for (int i = 0; i < 10; i++) {
			printf("%d", recvarr[i]);
			if (recvarr[i] > localMaximum) {
				localMaximum = recvarr[i];
			}
			if (recvarr[i] < localMinimum) {
				localMinimum = recvarr[i];
			}
		}
		printf("Local Maximum:%d , Local Minimum:%d at pid:%d\n",localMaximum, localMinimum, pid);
		for (int i = 0; i < 10; i++) {
			int Send_Max = localMaximum;
			int Send_Min = localMinimum;
			if (pid == i) {
				MPI_Send(&Send_Max, 1, MPI_INT, 0, 50, MPI_COMM_WORLD);
				MPI_Send(&Send_Min, 1, MPI_INT, 0, 51, MPI_COMM_WORLD);
			}
			}
	}

	MPI_Finalize();
	return 0;
}