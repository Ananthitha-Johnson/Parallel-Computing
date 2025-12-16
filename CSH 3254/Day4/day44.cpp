#include<stdio.h>
#include<mpi.h>

int main4() {
	int np;
	int pid;

	MPI_Init(NULL, NULL);
	MPI_Comm_size(MPI_COMM_WORLD, &np);
	MPI_Comm_rank(MPI_COMM_WORLD, &pid);
	MPI_Status sta;

	if (pid == 0) {
		int Send_Num[5] = { 1,2,3,4,5 };
		MPI_Send(&Send_Num[2], 2, MPI_INT, 1, 50, MPI_COMM_WORLD);
		printf("My process id is %d and I am the sender\n", pid);
	}
	if (pid == 1) {
		int Recv_Msg[2];
		MPI_Recv(Recv_Msg, 2, MPI_INT, 0, 50, MPI_COMM_WORLD, &sta);
		printf("My process id is %d and I am the reciever\n", pid);
		for (int i = 0; i < 2; i++) {
			printf("num[%d]=%d\n", i, Recv_Msg[i]);
		}
	}
	MPI_Finalize();
	return 0;
}