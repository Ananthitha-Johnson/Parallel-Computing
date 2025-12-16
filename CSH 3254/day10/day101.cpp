#include<stdio.h>
#include<mpi.h>

int main() {
	int np;
	int pid;

	MPI_Init(NULL, NULL);
	MPI_Comm_size(MPI_COMM_WORLD, &np);
	MPI_Comm_rank(MPI_COMM_WORLD, &pid);
	MPI_Status sta;
	int arr[80];
	int recvarr[10];
	int val[10];

	if (pid == 0) {
		
		arr[0] = 10; arr[1] = 25; arr[2] = 40; arr[3] = 60; arr[4] = 80; arr[5] = 100; arr[6] = 120; arr[7] = 150; arr[8] = 200; arr[9] = 250;
		arr[10] = 10; arr[11] = 25; arr[12] = 25; arr[13] = 60; arr[14] = 80; arr[15] = 80; arr[16] = 120; arr[17] = 150; arr[18] = 150; arr[19] = 200;
		arr[20] = 10; arr[21] = 25; arr[22] = 40; arr[23] = 40; arr[24] = 80; arr[25] = 100; arr[26] = 120; arr[27] = 150; arr[28] = 200; arr[29] = 250;
		arr[30] = 10; arr[31] = 25; arr[32] = 25; arr[33] = 60; arr[34] = 80; arr[35] = 80; arr[36] = 120; arr[37] = 150; arr[38] = 150; arr[39] = 200;
		arr[40] = 10; arr[41] = 25; arr[42] = 40; arr[43] = 60; arr[44] = 60; arr[45] = 100; arr[46] = 100; arr[47] = 150; arr[48] = 200; arr[49] = 200;
		arr[50] = 10; arr[51] = 10; arr[52] = 40; arr[53] = 60; arr[54] = 80; arr[55] = 100; arr[56] = 120; arr[57] = 120; arr[5] = 200; arr[59] = 250;
		arr[60] = 10; arr[61] = 25; arr[62] = 25; arr[63] = 60; arr[64] = 80; arr[65] = 80; arr[66] = 120; arr[67] = 120; arr[68] = 200; arr[69] = 250;
		arr[70] = 10; arr[71] = 40; arr[72] = 40; arr[73] = 60; arr[74] = 100; arr[75] = 100; arr[76] = 120; arr[77] = 150; arr[78] = 200; arr[79] = 250;
		
	val[0] = 10;
		val[1] = 25;
		val[2] = 40;
		val[3] = 60;
		val[4] = 80;
		val[5] = 100;
		val[6] = 120;
		val[7] = 150;
		val[8] = 200;
		val[9] = 250;
		
	}
	MPI_Scatter(&arr, 10, MPI_INT, &recvarr, 10, MPI_INT, 0, MPI_COMM_WORLD);
	MPI_Bcast(&val, 10, MPI_INT, 0, MPI_COMM_WORLD);

	int lval_count[10] = {};
	int gval_count[10] = {0};
	 

	
	for (int i = 0; i < 10; i++ ) {
		for (int j = 0; j < 10; j++) {
			if (val[i] == recvarr[j]) {
				lval_count[i]++;
			}
			 
		}
	}

	MPI_Reduce(&lval_count,&gval_count, 10, MPI_INT,MPI_SUM, 0, MPI_COMM_WORLD);

	if (pid == 0) {
		for (int i = 0; i < 10; i++){
			printf("The no. of %d is %d\n", val[i],gval_count[i]);
		}
	}
	MPI_Finalize();
	return 0;
}