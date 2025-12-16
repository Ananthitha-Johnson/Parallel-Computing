#include<mpi.h>
#include<stdio.h>
int main1() {

	int np;
	int pid;

	MPI_Init(NULL, NULL);
	MPI_Comm_size(MPI_COMM_WORLD, &np);
	MPI_Comm_rank(MPI_COMM_WORLD, &pid);
	MPI_Status sta;
	int N=64;
	int num_ele = ((N) / np);
	int start, end;

	if (pid < np-1) {

		start = (pid * num_ele) + 1;
		end = (start + num_ele) - 1;

	}
	else {
		start = pid * num_ele;
		end = N;
	}
	int local_sum = 0;

	for (int i = start; i < end; i++) {
		local_sum += i;
	}
	printf("I am pid %d.My local sum is %d\n.................................\n", pid, local_sum);

	if (pid != 0) {

		MPI_Send(&local_sum, 1, MPI_INT, 0, 50, MPI_COMM_WORLD);
	}
	if (pid == 0)
	{
		int tot = local_sum;

		for (int i = 1; i < np; i++) {
			MPI_Recv(&local_sum, 1, MPI_INT, i, 50, MPI_COMM_WORLD, &sta);
			tot += local_sum;
		}


		printf(".................................\n Summation from 1 to 64 =%d\n.................................\n", tot);

	}
	/*C:\Users\2020asp60\Desktop\3.2\CSH 3254\day6\day7\x64\Debug>mpiexec -n 6 day7.exe
I am pid 2.My local sum is 225
.................................
I am pid 0.My local sum is 45
.................................
.................................
 Summation from 1 to 64 =1916
.................................
I am pid 5.My local sum is 791
.................................
I am pid 1.My local sum is 135
.................................
I am pid 3.My local sum is 315
.................................
I am pid 4.My local sum is 405
.................................*/
	MPI_Finalize();
	return 0;
}