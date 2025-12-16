#include<stdio.h>
#include<mpi.h>

int main1() {
	int np;
	int pid;

	MPI_Init(NULL, NULL);
	MPI_Comm_size(MPI_COMM_WORLD, &np);
	MPI_Comm_rank(MPI_COMM_WORLD, &pid);
	MPI_Status sta;

	if (pid == 0) {
		int Send_msg = 10;
		printf("My pid is %d and I am the sender.The msg is %d\n", pid, Send_msg);
		for (int i = 1; i <= np; i++) {
			MPI_Send(&Send_msg, 1, MPI_INT, i, 50, MPI_COMM_WORLD);
		}
	}
	else {
		int Recv_msg;
		MPI_Recv(&Recv_msg, 1, MPI_INT, 0, 50, MPI_COMM_WORLD, &sta);
		printf("My pid is %d and I am the reciever.The msg is %d\n",pid, Recv_msg);
	}

	MPI_Finalize();
	return 0;
}