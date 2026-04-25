Script started on Wednesday 14 January 2026 03:12:46 PM IST
[23bcs123@mepcolinux ex1]$ls
ex1.prn  prog1.c  prog2  prog2.c
[23bcs123@mepcolinux ex1]$cat prog2.c
#define _XOPEN_SOURCE 700
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <time.h>

// Function to print matrices stored in a 1D array format
void print_matrix(const char* name, int* mat, int rows, int cols) {
    printf("\nMatrix %s (%dx%d):\n", name, rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d\t", mat[i * cols + j]);
        }
        printf("\n");
    }
}

void run_serial(int m) {
    int n = m, p = m, mlp = 10;
    int size = m * n;
    int *shm = (int *)malloc((size * 3) * sizeof(int));

    if (shm == NULL) { perror("malloc failed"); exit(1); }

    srand(time(NULL));
    int *mat1 = shm;
    int *mat2 = shm + size;
    int *res  = shm + (size * 2);

    for (int i = 0; i < size; i++) mat1[i] = rand() % mlp;
    for (int i = 0; i < size; i++) mat2[i] = rand() % mlp;
    if (m<=10){
        print_matrix("A", mat1, m, n);
        print_matrix("B", mat2, n, p);
     }

    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);

    for(int i = 0; i < m; i++) {
        for(int j = 0; j < p; j++) {
            res[i * p + j] = 0;
            for(int k = 0; k < n; k++) {
                res[i * p + j] += mat1[i * n + k] * mat2[k * p + j];
            }
        }
    }

    clock_gettime(CLOCK_MONOTONIC, &end);
    if (m<=10){
        print_matrix("Result (Serial)", res, m, p);
    }
    double stime = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
    printf("\nSerial Execution Time: %lf seconds\n", stime);
    free(shm);
}

void run_parallel(int m) {
    int n = m, p = m, mlp = 10;
    srand(time(NULL));

    // Shared memory for matrices and for individual process timing
    int shmid = shmget(IPC_PRIVATE, (m*n + n*p + m*p) * sizeof(int), IPC_CREAT | 0666);
    int shmtid = shmget(IPC_PRIVATE, m * sizeof(double), IPC_CREAT | 0666);

    int *shm = (int *)shmat(shmid, 0, 0);
    double *shmt = (double *)shmat(shmtid, 0, 0);

    int *mat1 = shm;
    int *mat2 = shm + m*n;
    int *res  = shm + m*n + n*p;

    for (int i = 0; i < m*n; i++) mat1[i] = rand() % mlp;
    for (int i = 0; i < n*p; i++) mat2[i] = rand() % mlp;
    if (m<=10){
        print_matrix("A", mat1, m, n);
        print_matrix("B", mat2, n, p);
     }
    for (int i = 0; i < m; i++) {
        pid_t pid = fork(); // Each child calculates one row
        if (pid == 0) {
            struct timespec start, end;
            clock_gettime(CLOCK_MONOTONIC, &start);
            for (int j = 0; j < p; j++) {
                res[i * p + j] = 0;
                for (int k = 0; k < n; k++) {
                    res[i * p + j] += mat1[i * n + k] * mat2[k * p + j];
                }
            }
            clock_gettime(CLOCK_MONOTONIC, &end);
            shmt[i] = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
            exit(0);
        }
    }

    for (int i = 0; i < m; i++) wait(NULL); // Parent waits for all children
    if(m<=10){
        print_matrix("Result (Parallel)", res, m, p);
    }
    double max_ptime = 0;
    for(int i = 0; i < m; i++) if(shmt[i] > max_ptime) max_ptime = shmt[i];

    printf("\nParallel Execution Time (Longest Child): %lf seconds\n", max_ptime);

    shmdt(shm); shmctl(shmid, IPC_RMID, NULL);
    shmdt(shmt); shmctl(shmtid, IPC_RMID, NULL);
}

int main() {
    int choice, m;
    printf("\n--- Matrix Multiplication Menu ---\n");
    printf("Enter matrix order (m x m): ");
    scanf("%d", &m);
    run_serial(m);
    run_parallel(m);
    return 0;
}

[23bcs123@mepcolinux ex1]$./prog2

--- Matrix Multiplication Menu ---
Enter matrix order (m x m): 5

Matrix A (5x5):
2       2       2       4       2
8       7       1       1       5
7       4       0       8       6
3       1       0       7       1
1       8       7       3       9

Matrix B (5x5):
9       2       0       0       2
7       5       5       9       9
7       9       6       0       0
4       0       4       6       8
0       1       9       1       8

Matrix Result (Serial) (5x5):
62      34      56      44      70
132     65      90      74      127
123     40      106     90      162
62      12      42      52      79
126     114     175     99      170

Serial Execution Time: 0.000002 seconds

Matrix A (5x5):
2       2       2       4       2
8       7       1       1       5
7       4       0       8       6
3       1       0       7       1
1       8       7       3       9

Matrix B (5x5):
9       2       0       0       2
7       5       5       9       9
7       9       6       0       0
4       0       4       6       8
0       1       9       1       8

Matrix Result (Parallel) (5x5):
62      34      56      44      70
132     65      90      74      127
123     40      106     90      162
62      12      42      52      79
126     114     175     99      170

Parallel Execution Time (Longest Child): 0.000010 seconds
[23bcs123@mepcolinux ex1]$./prog2

--- Matrix Multiplication Menu ---
Enter matrix order (m x m): 500

Serial Execution Time: 1.453454 seconds

Parallel Execution Time (Longest Child): 0.019188 seconds
[23bcs123@mepcolinux ex1]$exit

Script done on Wednesday 14 January 2026 03:13:17 PM IST