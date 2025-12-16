#include<mpi.h>
#include<stdio.h>
int main1() {
	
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

	if(pid!=0) {
	
		MPI_Send(&sum, 1, MPI_INT, 0, 50, MPI_COMM_WORLD);
	}
	if(pid==0)
	{
		int tot = 0;
		
		printf("I am pid %d.My local sum is %d\n.................................\n", pid, sum);
		tot = tot + sum;

		for (int i = 1; i < 8; i++) {
			MPI_Recv(&sum, 1, MPI_INT, i, 50, MPI_COMM_WORLD, &sta);
			tot += sum;
		}

		
		printf(".................................\n Summation from 1 to 64 =%d\n.................................\n", tot);

	}
	
	MPI_Finalize();
	return 0;
}
/*
C:\Users\2020asp60\Desktop\3.2\CSH 3254\day6\day7\x64\Debug>mpiexec -n 8 day7.exe
I am pid 6.My local sum is 420
.................................
I am pid 7.My local sum is 484
.................................
I am pid 2.My local sum is 164
.................................
I am pid 0.My local sum is 36
.................................
I am pid 0.My local sum is 36
.................................
.................................
 Summation from 1 to 64 =2080
.................................
I am pid 3.My local sum is 228
.................................
I am pid 5.My local sum is 356
.................................
I am pid 1.My local sum is 100
.................................
I am pid 4.My local sum is 292
.................................


*/