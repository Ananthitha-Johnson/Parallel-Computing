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
		int words[8][8] = { {0,2,0,3,4,12,8,2},{7,20,12,0,13,8,19,24},{14,17,6,0,13,8,25,4},{2,0,11,0,13,3,0,17},{10,4,24,1,14,0,17,3},
							{15,4,0,2,4,5,20,11},{17,4,18,4,0,17,2,7},{21,14,11,0,19,8,11,4}
							};

		char alphabet[26] = { 'A','B','C','D','E','F','G','H','I','J','K','L','M','N','O','P','Q','R','S','T','U','V','W','X','Y','Z' };

		for (int i = 0; i < 10; i++) {

			MPI_Send(&words[i-1], 8, MPI_INT, i, 50, MPI_COMM_WORLD);
			MPI_Send(&alphabets[i-1], 8, MPI_INT, i, 50, MPI_COMM_WORLD);

			char recv_msg[9];
			printf("I am processor 0");
			for (int i = 1; i < 9; i++) {
				MPI_Recv(&recv_msg, 9, MPI_CHAR, i, 51, MPI_COMM_WORLD, &sta);
				printf("I received decoded word %s From %d. \n",recv_msg,i)
			}

		}
	}
	else {
		int Recv_num[8];
		char Recv_alpha[26];
		MPI_Recv(&Recv_num, 8, MPI_INT, 0, 50, MPI_COMM_WORLD,&sta);
		MPI_Recv(&Recv_alpha, 26, MPI_INT, 0, 50, MPI_COMM_WORLD, &sta);
		printf("My Pid is %d I recevied:", pid);

		for (int i = 0; i < 8; i++) 
			printf("%d", Recv_num[i]);
		printf("\n");

		char decode[9];
		
	}







	return 0;
}