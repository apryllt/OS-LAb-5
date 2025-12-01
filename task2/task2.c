#include <stdio.h>
#include <stdlib.h>

typedef int (*OperationFunc) (int a, int b);

int add (int a, int b);
int subtract (int a, int b);
int multiply (int a, int b);
int divide (int a, int b);
int exit_program(int a, int b);
int invalid_input(int a, int b);


int main (void)
{
	const int a = 6;
	const int b = 3;
	int final_op_index;

	//Define the array of function pointers
	//0-4 for valid input. 5 for invalid input.
	OperationFunc operations[] = {
		&add,
		&subtract,
		&multiply,
		&divide,
		&exit_program,
		&invalid_input
	};

	//Calculate the number of operations available
	const int NUM_OPS = sizeof(operations) / sizeof(operations[0]);
	const int MAX_VALID_CHAR = 4;

	int running = 1;

	while(running){
		printf("Operand 'a' : %d | Operand 'b' : %d\n", a, b);
		printf("Specify the operation to perform (0 : add | 1 : subtract | 2 : multiply | 3 : divide | 4 : exit): ");

		//Read input
		char input;
		scanf(" %c", &input);
		
		// Convert char to integer
		int index = input - '0';

		//if input is outside range 0 - 4, evaluates to 1 (true). Otherwise, 0 (false)
		int invalid_check = (index < 0) || (index > MAX_VALID_CHAR);

		//redirects invalid input to index 5
		final_op_index = index + (invalid_check * (NUM_OPS - 1 - index));

		//calls the function pointer selected by the calculated index
		int x = operations[final_op_index](a, b);
		printf("x = %d\n", x);
		printf("\n");

	}

	return 0;
}

/* Function definitions*/
int add (int a, int b) { 
	printf ("Adding 'a' and 'b'\n"); 
	return a + b; 
}

int subtract (int a, int b) { 
	printf ("Subtracting 'b' from 'a'\n"); 
	return a - b; 
}

int multiply (int a, int b) { 
	printf ("Multiplying 'a' and 'b'\n"); 
	return a * b; 
}

int divide (int a, int b) { 
	printf ("Dividing 'a' by 'b'\n");
	int result = (b != 0) ? (a/b) : 0;
	(b==0) ? printf("Divide by zero error!\n") : 0;
	return result;
}

int exit_program(int a, int b){
	printf("Exiting program.\n");
	exit(0);
	return 0;
}

int invalid_input(int a, int b){
	printf("Invalid operation specified.\n");
	return 0;
}