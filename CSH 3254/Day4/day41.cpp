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
		int a = 10;
		int b = 5;
		for (int i = 1; i <= np - 1; i++) {
			MPI_Send(&a, 1, MPI_INT, i, 50, MPI_COMM_WORLD);
			MPI_Send(&b, 1, MPI_INT, i, 51, MPI_COMM_WORLD);
		}
		int Recv_msg_add;
		MPI_Recv(&Recv_msg_add, 1, MPI_INT, 1, 52, MPI_COMM_WORLD, &sta);
		printf("My pid is %d and I am the reciever.The Addition is %d\n", pid, Recv_msg_add);
		int Recv_msg_sub;
		MPI_Recv(&Recv_msg_sub, 1, MPI_INT, 2, 53, MPI_COMM_WORLD, &sta);
		printf("My pid is %d and I am the reciever.The Subraction is %d\n", pid, Recv_msg_sub);
		int Recv_msg_div;
		MPI_Recv(&Recv_msg_div, 1, MPI_INT, 3, 54, MPI_COMM_WORLD, &sta);
		printf("My pid is %d and I am the reciever.The Division is %d\n", pid, Recv_msg_div);
	}
	else {
		int a;
		MPI_Recv(&a, 1, MPI_INT, 0, 50, MPI_COMM_WORLD, &sta);
		int b;
		MPI_Recv(&b, 1, MPI_INT, 0, 51, MPI_COMM_WORLD, &sta);
		if (pid == 1) {
			int Send_msg = a + b;
			MPI_Send(&Send_msg, 1, MPI_INT, 0, 52, MPI_COMM_WORLD);
			printf("I am %d. I did the Addition.\n", pid);
		}
		if (pid == 2) {

			int Send_msg = a - b;
			MPI_Send(&Send_msg, 1, MPI_INT, 0, 53, MPI_COMM_WORLD);
			printf("I am %d. I did the Subraction.\n", pid);
		}

		if (pid == 3) {
			int Send_msg = a / b;
			MPI_Send(&Send_msg, 1, MPI_INT, 0, 54, MPI_COMM_WORLD);
			printf("I am %d. I did the Division.\n", pid);
		}
	}
	MPI_Finalize();
	return 0;
}