#include<stdio.h>
#include<mpi.h>

int main() {
	int np;
	int pid;
	

	MPI_Init(NULL, NULL);
	MPI_Comm_size(MPI_COMM_WORLD, &np);
	MPI_Comm_rank(MPI_COMM_WORLD, &pid);
	MPI_Status sta;

	if (pid == 1) {
		int Send_msg = 5;
		MPI_Send(&Send_msg,1,MPI_INT,0,50,MPI_COMM_WORLD);//msg name,count of msg,msg type,reciever id,msg tag,communicator
		printf("My processor id is %d and I am the sender. The msg is %d\n", pid,Send_msg);
		int Recv_msg;
		MPI_Recv(&Recv_msg, 1, MPI_INT, 0, 50, MPI_COMM_WORLD, &sta);//msg name,count of msg,msg type,sender id,msg tag,communicator,status of the msg
		printf("My processor id is %d and I am the reciever. The msg is %d\n", pid, Recv_msg);
	}
	if (pid == 0) {
		int Recv_msg;
		MPI_Recv(&Recv_msg,1,MPI_INT,1,50, MPI_COMM_WORLD, &sta);//msg name,count of msg,msg type,sender id,msg tag,communicator,status of the msg
		printf("My processor id is %d and I am the reciever. The msg is %d\n", pid, Recv_msg);//msg tag has to be same,can use any values for the tag but int values
		
		int Send_msg = 10; 
		MPI_Send(&Send_msg, 1, MPI_INT, 1, 50, MPI_COMM_WORLD);//msg name,count of msg,msg type,reciever id,msg tag,communicator
		printf("My processor id is %d and I am the sender. The msg is %d\n", pid, Send_msg);
	}

	MPI_Finalize();
	return 0;
}