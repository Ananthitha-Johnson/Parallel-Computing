#include<stdio.h>
#include<mpi.h>

int main() {
	int np;
	int pid;

	MPI_Init(NULL, NULL);
	MPI_Comm_size(MPI_COMM_WORLD, &np);
	MPI_Comm_rank(MPI_COMM_WORLD, &pid);
	MPI_Status sta;

	if (pid == 0) {
		int Send_Num1[4][4] = { {2,1,7,5},
							{1,1,8,7},
							{0,1,3,1},
							{3,9,3,2} };
		int Send_Num2[4][4] = { {3,9,5,7},
							{0,2,2,5},
							{1,8,9,2},
							{1,2,9,7} };
		for(int i=1;i<=4;i++){ 
			MPI_Send(&Send_Num1[i - 1][0], 4, MPI_INT, i, 50, MPI_COMM_WORLD); 
			MPI_Send(&Send_Num2[0][0], 4, MPI_INT, i, 51, MPI_COMM_WORLD);
			MPI_Send(&Send_Num2[1][0], 4, MPI_INT, i, 51, MPI_COMM_WORLD);
			MPI_Send(&Send_Num2[2][0], 4, MPI_INT, i, 51, MPI_COMM_WORLD);
			MPI_Send(&Send_Num2[3][0], 16, MPI_INT, i, 51, MPI_COMM_WORLD);
		}
		
		printf("My process id is %d and I am the sender\n", pid);
	}
	if (pid == 1) {
		int Recv_Msg1[4];
		int Recv_Msg2[4][4];

		MPI_Recv(Recv_Msg1, 4, MPI_INT, 0, 50, MPI_COMM_WORLD, &sta);
		MPI_Recv(Recv_Msg2, 16, MPI_INT, 0, 51, MPI_COMM_WORLD, &sta);
		printf("My process id is %d and I am the reciever\n", pid);
		for (int i = 0; i < 4; i++) {
			
		}
	}
	if (pid == 2) {
		int Recv_Msg[4];
		int Recv_Msg2[4][4];
		MPI_Recv(&Recv_Msg, 4, MPI_INT, 0, 50, MPI_COMM_WORLD, &sta);
		MPI_Recv(&Recv_Msg2, 16, MPI_INT, 0, 51, MPI_COMM_WORLD, &sta);
		printf("My process id is %d and I am the reciever\n", pid);
		for (int i = 0; i < 4; i++) {
			for (int j = 0; j < 4; j++) {
				
			}
		}
	if (pid == 3) {
		int Recv_Msg[4];
		int Recv_Msg2[4][4];
		MPI_Recv(&Recv_Msg, 4, MPI_INT, 0, 50, MPI_COMM_WORLD, &sta);
		MPI_Recv(&Recv_Msg2, 16, MPI_INT, 0, 51, MPI_COMM_WORLD, &sta);
		printf("My process id is %d and I am the reciever\n", pid);
		for (int i = 0; i < 4; i++) {
			printf("num[%d]=%d\n", i, Recv_Msg[i]);
		}
	if (pid == 4) {
		int Recv_Msg[4];
		int Recv_Msg2[4][4];
		MPI_Recv(&Recv_Msg, 4, MPI_INT, 0, 50, MPI_COMM_WORLD, &sta);
		MPI_Recv(&Recv_Msg2, 16, MPI_INT, 0, 51, MPI_COMM_WORLD, &sta);
		printf("My process id is %d and I am the reciever\n", pid);
		for (int i = 0; i < 4; i++) {
			printf("num[%d]=%d\n", i, Recv_Msg[i]);
		}
	MPI_Finalize();
	return 0;
}