#include<mpi.h>
#include<stdio.h>
int main() {

	int np;
	int pid;

	MPI_Init(NULL, NULL);
	MPI_Comm_size(MPI_COMM_WORLD, &np);
	MPI_Comm_rank(MPI_COMM_WORLD, &pid);
	MPI_Status sta;
	int sub_arr[8];
	int sum = 0;
	int arr[64];

	if (pid == 0) {

		for (int i = 0; i < 64; i++) {
			arr[i] = i + 1;
		}

	}
	MPI_Scatter(&arr, 8, MPI_INT, sub_arr, 8, MPI_INT, 0, MPI_COMM_WORLD);
	for (int i = 0; i < 8; i++) {
		sum += sub_arr[i];
	}
	printf("I am pid %d.My local sum is %d\n", pid, sum);
	printf(".................................\n");


	int rec_local[8];
	MPI_Gather(&sum, 1, MPI_INT, &rec_local, 1, MPI_INT, 0, MPI_COMM_WORLD);
	/*if (pid != 0) {

		MPI_Send(&sum, 1, MPI_INT, 0, 50, MPI_COMM_WORLD);
	}
	if (pid == 0)
	{
		

		printf("I am pid %d.My local sum is %d\n.................................\n", pid, sum);
		tot = tot + sum;
*/	if (pid == 0){
	int tot = 0;
		for (int i = 1; i < 8; i++) {
		
			tot += rec_local[i];
		}


		printf(".................................\n Summation from 1 to 64 =%d\n.................................\n", tot);

	}
	
	MPI_Finalize();
	return 0;
}
