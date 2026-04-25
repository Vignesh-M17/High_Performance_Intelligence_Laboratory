Script started on Wednesday 18 February 2026 03:38:28 PM IST
[23bcs123@mepcolinux ex5]$cat prog.c
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

int thread_count;
void *Hello(void* rank);

int main(int argc, char** argv) {
    long thread;
    pthread_t* thread_handles;

    if (argc < 2) {
        printf("Error: Please provide the number of threads.\n");
        printf("Usage: %s <number>\n", argv[0]);
        return 1;
    }

    thread_count = strtol(argv[1], NULL, 10);


    if (thread_count <= 0) return 0;

    thread_handles = (pthread_t*)malloc(thread_count * sizeof(pthread_t));

    for (thread = 0; thread < thread_count; thread++) {
        pthread_create(&thread_handles[thread], NULL, Hello, (void*)thread);
    }

    printf("Hello From Main Thread\n");

    for (thread = 0; thread < thread_count; thread++) {
        pthread_join(thread_handles[thread], NULL);
    }

    free(thread_handles);
    return 0;
}

void* Hello(void* rank) {
    long my_rank = (long)rank;
    printf("Hello from thread %ld of %d\n", my_rank, thread_count);
    return NULL;
}

[23bcs123@mepcolinux ex5]$./thread 6
Hello from thread 0 of 6
Hello from thread 1 of 6
Hello from thread 2 of 6
Hello from thread 3 of 6
Hello from thread 4 of 6
Hello From Main Thread
Hello from thread 5 of 6
[23bcs123@mepcolinux ex5]$cat prog2.c
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

int arr[100];
int n, num_threads;
int partial_sum[10];

void* sumArray(void* arg) {
    int thread_id = *(int *)arg;
    int start = thread_id * (n / num_threads);
    int end = (thread_id == num_threads - 1) ? n : start + (n / num_threads);

    partial_sum[thread_id] = 0;

    for (int i = start; i < end; i++) {
        partial_sum[thread_id] += arr[i];
    }

    return NULL;
}

int main() {
    pthread_t threads[10];
    int thread_id[10];
    int total_sum = 0;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter Array Elements: ");
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    printf("Enter Number of threads: ");
    scanf("%d", &num_threads);
    for (int i = 0; i < num_threads; i++) {
        thread_id[i] = i;
        pthread_create(&threads[i], NULL, sumArray, &thread_id[i]);
    }
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
        printf("Thread %d partial sum: %d\n", i, partial_sum[i]);
        total_sum += partial_sum[i];
    }

    printf("Total Sum is %d\n", total_sum);
    return 0;
}

[23bcs123@mepcolinux ex5]$./thread2
Enter number of elements: 10
Enter Array Elements: 1 23 34 54 67 76 87 98 100 34
Enter Number of threads: 2
Thread 0 partial sum: 179
Thread 1 partial sum: 395
Total Sum is 574
[23bcs123@mepcolinux ex5]$cat prog1.c
#include <stdio.h>
#include <pthread.h>
#define MAX 10
int A[MAX][MAX], B[MAX][MAX], Sum[MAX][MAX], Mul[MAX][MAX]={0};
int r, c;
void* add_matrices(void* arg) {
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            Sum[i][j] = A[i][j] + B[i][j];
        }
    }
    return NULL;
}
void* mul_matrices(void* arg) {
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
           for (int k=0; k<r; k++){
            Mul[i][j] += A[i][k] * B[k][j];
           }
        }
    }
    return NULL;
}
int main() {
    pthread_t thread1, thread2;
    printf("Enter rows and columns: ");
    scanf("%d %d", &r, &c);
    printf("Enter Matrix A:\n");
    for(int i=0; i<r; i++){
       for(int j=0; j<c; j++){
          scanf("%d", &A[i][j]);
       }
    }
    printf("Enter Matrix B:\n");
    for(int i=0; i<r; i++){
       for(int j=0; j<c; j++){
          scanf("%d", &B[i][j]);
       }
    }
    pthread_create(&thread1, NULL, add_matrices, NULL);
    pthread_create(&thread2, NULL, mul_matrices, NULL);
    pthread_join(thread1, NULL);
    if (r!=c){
       printf("Cannot Do multiplication\n");
       return 0;
    }
    pthread_join(thread2, NULL);
    printf("\nAddition Result:\n");
    for(int i=0; i<r; i++) {
        for(int j=0; j<c; j++) printf("%d ", Sum[i][j]);
        printf("\n");
    }
    printf("\nMultiplication Result:\n");
    for(int i=0; i<r; i++) {
        for(int j=0; j<c; j++) printf("%d ", Mul[i][j]);
        printf("\n");
    }
    return 0;
}

[23bcs123@mepcolinux ex5]$./thread1
Enter rows and columns: 3
3
Enter Matrix A:
1
2
3
4
5
6
7
8
9
Enter Matrix B:
9
8
7
6
5
4
3
2
1

Addition Result:
10 10 10
10 10 10
10 10 10

Multiplication Result:
30 24 18
84 69 54
138 114 90
[23bcs123@mepcolinux ex5]$exit

Script done on Wednesday 18 February 2026 03:41:04 PM IST