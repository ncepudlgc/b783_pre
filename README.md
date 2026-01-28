# matrix_operations

This program performs a variety of matrix operations on matrices of specified size 

## Usage

after running the Makefile

```bash
make
```

The syntax for executing the program is the following: 

```bash
./myAO print_flag operation nA mA nB mB
```

Where the inputs are described below:
| Input Type	| Description	| Possible Values	| 
| :--- | --- | :--- |
| print_flag | Controls weather the initial and resulting Matrices are printed | 0 or 1 |
| operation | Intended matrix operation to preform | see chart below |
| nA | Number of rows in A | Any Integer > 0* |
| mA | Number of rows in A | Any Integer > 0* |
| nB | Number of rows in A | Any Integer > 0* |
| mB | Number of rows in A | Any Integer > 0* |

The operations are as follows:
| operation | Matrix operation | *Size Requirements | Input Format |
| --- | --- | --- | --- |
| + | add two matricies A and B | nA = nB and mA = mB | ./myAO print_flag + nA mA nB mB |
| - | subtract Matrix B from Matrix A | nA = nB and mA = mB | ./myAO print_flag - nA mA nB mB |
| \\* | Multiply Matrix A and B | nA = mB and mA = nB | ./myAO print_flag \\* nA mA nB mB |
| T | Transpose Matrix A | nA > 1 and mA > 1 | ./myAO print_flag T nA mA |
| s | Solve Ax=B with Gauss-Siedel Elimination | nA = mA = nB and mB = 1 | ./myAO print_flag s nA mA nB 1 |

