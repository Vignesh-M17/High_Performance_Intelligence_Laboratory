Script started on Wednesday 21 January 2026 04:20:04 PM IST
[23bcs115@mepcolinux ex2]$cat matos.c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <time.h>
#include <stdlib.h>
int main() {
    int i,j,k,n;
    int **A,**B,**C;
    printf("Matrix Addition,Subtraction,Multiplication and Transpose\n");
    printf("Enter the dimension of the matrix:");
    scanf("%d", &n);
    A=(int**)malloc(n*sizeof(int*));
    for(i=0;i<n;i++)
    {
       A[i]=(int*)malloc(n*sizeof(int));
    }
    B=(int**)malloc(n*sizeof(int*));
    for(i=0;i<n;i++)
    {
       B[i]=(int*)malloc(n*sizeof(int));
    }
    C=(int**)malloc(n*sizeof(int*));
    for(i=0;i<n;i++)
    {
       C[i]=(int*)malloc(n*sizeof(int));
    }
    for (i = 0; i < n; i++){
        for (j = 0; j < n; j++){
            A[i][j]=rand()%100;
        }
    }
    for (i = 0; i < n; i++){
        for (j = 0; j < n; j++){
            B[i][j]=rand()%100;
        }
    }
        struct timespec start, end;
        clock_gettime(CLOCK_MONOTONIC, &start);
        for (i = 0; i < n; i++){
            for (j = 0; j < n; j++) {
                 C[i][j] = A[i][j] + B[i][j];
              }
        }
        for (i = 0; i < n; i++){
            for (j = 0; j < n; j++) {
                 C[i][j] = A[i][j] - B[i][j];
            }
        }
        for (i = 0; i < n; i++){
            for (j = 0; j < n; j++) {
                for (k = 0; k < n; k++)
                    C[i][j] += A[i][k] * B[k][j];
            }
         }
         for (i = 0; i < n; i++){
                for (j = 0; j < n; j++) {
                 C[i][j] = A[j][i];
                }
          }
        clock_gettime(CLOCK_MONOTONIC, &end);
        double stime = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec)/1e9;
       /* if(n<=5)
        {
           printf("Matrix A:\n");
           for (i = 0; i < n; i++){
             for (j = 0; j < n; j++){
                 printf("%d ",A[i*n+j]);
             }
             printf("\n");
           }
           printf("Matrix B:\n");
           for (i = 0; i < n; i++){
              for (j = 0; j < n; j++){
                 printf("%d ",B[i*n+j]);
             }
              printf("\n");
           }
           printf("Result:\n");
         for (i = 0; i < n; i++){
           for (j = 0; j < n; j++){
                 printf("%d ",C[i*n+j]);
           }
           printf("\n");
         }
        }*/
        printf("Serial execution time for dimension %dx%d: %lf seconds\n", n,n,stime);
    return 0;
}
[23bcs115@mepcolinux ex2]$cat matop.c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <time.h>
int main() {
    int i, j, k, n;
    printf("Matrix Operations using TASK PARALLELISM\n");
    int **A,**B,**C;
    printf("Enter the dimension of the matrix:");
    scanf("%d", &n);
    A=(int**)malloc(n*sizeof(int*));
    for(i=0;i<n;i++)
    {
       A[i]=(int*)malloc(n*sizeof(int));
    }
    B=(int**)malloc(n*sizeof(int*));
    for(i=0;i<n;i++)
    {
       B[i]=(int*)malloc(n*sizeof(int));
    }
    C=(int**)malloc(n*sizeof(int*));
    for(i=0;i<n;i++)
    {
       C[i]=(int*)malloc(n*sizeof(int));
    }
    for (i = 0; i < n; i++){
        for (j = 0; j < n; j++){
            A[i][j]=rand()%100;
        }
    }
    for (i = 0; i < n; i++){
        for (j = 0; j < n; j++){
            B[i][j]=rand()%100;
        }
    }
    int shmid = shmget(IPC_PRIVATE, 4 * sizeof(double), IPC_CREAT | 0666);
    if (shmid < 0) {
        perror("shmget time");
        exit(1);
    }
    double *time = (double *)shmat(shmid, NULL, 0);
    if (fork() == 0) {
        struct timespec s, e;
        clock_gettime(CLOCK_MONOTONIC, &s);
        for (i = 0; i < n; i++){
            for (j = 0; j < n; j++){
                C[i][j] = A[i][j] + B[i][j];
            }
        }
        clock_gettime(CLOCK_MONOTONIC, &e);
        time[0] = (e.tv_sec - s.tv_sec) + (e.tv_nsec - s.tv_nsec) / 1e9;
        exit(0);
    }
    if (fork() == 0) {
        struct timespec s, e;
        clock_gettime(CLOCK_MONOTONIC, &s);
        for (i = 0; i < n; i++){
            for (j = 0; j < n; j++){
                C[i][j] = A[i][j] - B[i][j];
             }
         }
        clock_gettime(CLOCK_MONOTONIC, &e);
        time[1] = (e.tv_sec - s.tv_sec) + (e.tv_nsec - s.tv_nsec) / 1e9;
        exit(0);
    }
    if (fork() == 0) {
        struct timespec s, e;
        clock_gettime(CLOCK_MONOTONIC, &s);
        for (i = 0; i < n; i++) {
            for (j = 0; j < n; j++) {
                int sum = 0;
                for (k = 0; k < n; k++)
                    sum += A[i][k] * B[k][j];
                C[i][j] = sum;
            }
        }
        clock_gettime(CLOCK_MONOTONIC, &e);
        time[2] = (e.tv_sec - s.tv_sec) + (e.tv_nsec - s.tv_nsec) / 1e9;
        exit(0);
    }
    if (fork() == 0) {
        struct timespec s, e;
        clock_gettime(CLOCK_MONOTONIC, &s);
        for (i = 0; i < n; i++){
            for (j = 0; j < n; j++){
                C[i][j] = A[j][i];
            }
        }
        clock_gettime(CLOCK_MONOTONIC, &e);
        time[3] = (e.tv_sec - s.tv_sec) + (e.tv_nsec - s.tv_nsec) / 1e9;
        exit(0);
    }
    for (i = 0; i < 4; i++)
        wait(NULL);
    double max_time = -1;
    for (i = 0; i < 4; i++) {
        if (time[i] > max_time)
            max_time = time[i];
    }
  /* if(n<=5)
        {
           printf("Matrix A:\n");
           for (i = 0; i < n; i++){
             for (j = 0; j < n; j++){
                 printf("%d ",A[i*n+j]);
             }
             printf("\n");
           }
           printf("Matrix B:\n");
           for (i = 0; i < n; i++){
              for (j = 0; j < n; j++){
                 printf("%d ",B[i*n+j]);
             }
              printf("\n");
           }
           printf("Result:\n");
         for (i = 0; i < n; i++){
           for (j = 0; j < n; j++){
                 printf("%d ",C[i*n+j]);
           }
           printf("\n");
         }
        }*/
    printf("Parallel Execution Time (MAX task time): %.6f seconds\n", max_time);
    shmdt(time);
    shmctl(shmid, IPC_RMID, NULL);
    return 0;
}
[23bcs115@mepcolinux ex2]$cat res.txt
[23bcs115@mepcolinux ex2]$./a.out
Matrix Operations using TASK PARALLELISM
Enter the dimension of the matrix:10
Parallel Execution Time (MAX task time): 0.000012 seconds
[23bcs115@mepcolinux ex2]$./a.out
Matrix Operations using TASK PARALLELISM
Enter the dimension of the matrix:100
Parallel Execution Time (MAX task time): 0.008469 seconds
[23bcs115@mepcolinux ex2]$./a.out
Matrix Operations using TASK PARALLELISM
Enter the dimension of the matrix:500
Parallel Execution Time (MAX task time): 1.141246 seconds
[23bcs115@mepcolinux ex2]$./a.out
Matrix Operations using TASK PARALLELISM
Enter the dimension of the matrix:1000
Parallel Execution Time (MAX task time): 14.329240 seconds
[23bcs115@mepcolinux ex2]$cc matos.c
[23bcs115@mepcolinux ex2]$./a.out
Matrix Addition,Subtraction,Multiplication and Transpose
Enter the dimension of the matrix:10
Serial execution time for dimension 10x10: 0.000014 seconds
[23bcs115@mepcolinux ex2]$./a.out
Matrix Addition,Subtraction,Multiplication and Transpose
Enter the dimension of the matrix:100
Serial execution time for dimension 100x100: 0.015947 seconds
[23bcs115@mepcolinux ex2]$./a.out
Matrix Addition,Subtraction,Multiplication and Transpose
Enter the dimension of the matrix:500
Serial execution time for dimension 500x500: 2.197451 seconds
[23bcs115@mepcolinux ex2]$./a.out
Matrix Addition,Subtraction,Multiplication and Transpose
Enter the dimension of the matrix:1000
Serial execution time for dimension 1000x1000: 20.956693 seconds
[23bcs115@mepcolinux ex2]$exit
exit

Script done on Wednesday 21 January 2026 04:20:26 PM IST