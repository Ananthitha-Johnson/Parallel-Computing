#include<stdio.h>
#include<mpi.h>
#include<math.h>

int main1() {
	int np;
	int pid;
	//int b[100];
	//int y = 0;

	MPI_Init(NULL, NULL);
	MPI_Comm_size(MPI_COMM_WORLD, &np);
	MPI_Comm_rank(MPI_COMM_WORLD, &pid);

	if (pid == 0) {
		printf("Haiiiii\n");
		printf("I am the Master.My process id is %d\n", pid);
	}
	else if (pid == 1) {
		printf("Hello\n");
		printf("I am the Second Master.My process id is %d\n", pid);
	}
	else {
		printf("Hi\n");
		printf("I am a slave.My process id is %d\n",pid);
		if (pid > 1) {

			int cpid = 0;
			int i = 0;
			while (pid > 0) {
				int temp = pid % 2;
				pid = pid / 2;
				cpid = cpid + temp * pow(10, i);
				i++;
			}
			printf("Converted id is %d\n", cpid);
		}
	/*	int x=pid;
		for (int i = 0; i < x; i++) {
			b[i] = x % 2;
			x = x / 2;
			y = y + 1;
			if (x == 0)
				break;
		}
		
			printf("Hi\n");
			printf("I am a slave.My process id is %d\n");
			for (int j = y - 1; j > 0; j--) {
				printf("%d", b[j]);
			}
*/
		
	}

	MPI_Finalize();
	return 0;
}