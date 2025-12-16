#include<stdio.h>
#include<mpi.h>

int main2() {
	int np;
	int pid;
	int n;

	MPI_Init(NULL, NULL);
	MPI_Comm_size(MPI_COMM_WORLD, &np);
	MPI_Comm_rank(MPI_COMM_WORLD, &pid);
	MPI_Status sta;

	if (pid == 0) {
		int Recv_msg;
		for (int i = 1; i <= np-1; i++) {
			MPI_Recv(&Recv_msg, 1, MPI_INT, i, 50, MPI_COMM_WORLD, &sta);
			printf("My pid is %d and I am the reciever.The msg is %d\n.This msg recieved from %d\n", pid, Recv_msg,i);
		}
	}
	else {
		int Send_msg = 3;
		MPI_Send(&Send_msg, 1, MPI_INT, 0, 50, MPI_COMM_WORLD);
		printf("My pid is %d and I am the sender.The msg is %d\n", pid, Send_msg);
	}

	MPI_Finalize();
	return 0;
}