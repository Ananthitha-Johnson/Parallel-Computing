#include<mpi.h>//contain the mpi function type declarations
#include<stdio.h>//stands for standard input output

int main() {

	int np;//To store no.of processes
	int pid;//Assign process id

	//initialize mpi execution environment
	MPI_Init(NULL, NULL);//Program will be executed in all processes after this initialization

	//Determines the size of the group associated with the communicator
	MPI_Comm_size(MPI_COMM_WORLD, &np);//MPI_COMM_WORLD is the default communicator

	//Determines the rank of the calling process in the communicator
	MPI_Comm_rank(MPI_COMM_WORLD, &pid);

	printf("\n No. of Processes connected with the communicator is %d\n",np);
	printf("\nHello World with process with id. %d\n",pid);

	//Terminates the MPI executuion environment
	MPI_Finalize();//After this can't use any MPI related functions

	return 0;

}
