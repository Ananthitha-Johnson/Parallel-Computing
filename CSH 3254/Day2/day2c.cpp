#include<stdio.h>
#include<mpi.h>

int main2() {
	int np;
	int pid;


	MPI_Init(NULL, NULL);
	MPI_Comm_size(MPI_COMM_WORLD, &np);
	MPI_Comm_rank(MPI_COMM_WORLD, &pid);
	MPI_Status sta;

	if (pid == 1) {
		char Send_msg = 'A';
		MPI_Send(&Send_msg, 1, MPI_CHAR, 0, 50, MPI_COMM_WORLD);//msg name,count of msg,msg type,reciever id,msg tag,communicator
		printf("My processor id is %c and I am the sender. The msg is %c\n", pid, Send_msg);
	}
	if (pid == 0) {
		char Recv_msg;
		MPI_Recv(&Recv_msg, 1, MPI_CHAR, 1 , 50, MPI_COMM_WORLD, &sta);//msg name,count of msg,msg type,sender id,msg tag,communicator,status of the msg
		printf("My processor id is %c and I am the reciever. The msg is %c\n", pid, Recv_msg);//msg tag has to be same,can use any values for the tag but int values
	}

	MPI_Finalize();
	return 0;
}