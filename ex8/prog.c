Script done on Wednesday 08 April 2026 04:00:57 PM IST
[23bcs123@mepcolinux ex9]$cd ..
[23bcs123@mepcolinux hpcl]$cd ex8
[23bcs123@mepcolinux ex8]$ls
b  ex8.prn  prog1  prog1.c  prog2  prog2.c  prog3  prog3.c  prog4  prog4.c
[23bcs123@mepcolinux ex8]$cat ex8.prn
Script started on Wednesday 25 March 2026 03:58:54 PM IST
[23bcs123@mepcolinux ex8]$ls
a.out  b  ex8.prn  prog1  prog1.c  prog2  prog2.c  prog3  prog3.c  prog4  prog4.c
[23bcs123@mepcolinux ex8]$cat prog1.c
#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

int main() {
    int n;
    int *A, *B, *C;
    printf("\nAddition of two large arrays\n");

    // Get array size from user
    printf("Enter the size of arrays: ");
    scanf("%d", &n);

    // Allocate memory dynamically
    A = (int*) malloc(n * sizeof(int));
    B = (int*) malloc(n * sizeof(int));
    C = (int*) malloc(n * sizeof(int));

    // Input elements for array A
    printf("Enter elements of array A:\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &A[i]);
    }

    // Input elements for array B
    printf("Enter elements of array B:\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &B[i]);
    }

    // Parallel addition using OpenMP
    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        C[i] = A[i] + B[i];
    }

    // Display result
    printf("\nResultant array (A + B):\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", C[i]);
    }
    printf("\n");

    // Free memory
    free(A);
    free(B);
    free(C);

    return 0;
}
[23bcs123@mepcolinux ex8]$./prog1

Addition of two large arrays
Enter the size of arrays: 10
Enter elements of array A:
1
2
3
4
5
6
7
8
9
10
Enter elements of array B:
10
9
8
7
6
5
4
3
2
1

Resultant array (A + B):
11 11 11 11 11 11 11 11 11 11
[23bcs123@mepcolinux ex8]$cat prog2.c
#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

int main() {
    int n, constant;
    int *arr;
    printf("\nAddition of constant valu with array elements\n");
    // Get array size
    printf("Enter the size of the array: ");
    scanf("%d", &n);

    if (n <= 0) {
        printf("Invalid size!\n");
        return 1;
    }

    // Allocate memory
    arr = (int*) malloc(n * sizeof(int));

    // Get array elements
    printf("Enter %d elements:\n", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    // Get constant value
    printf("Enter the constant value to add: ");
    scanf("%d", &constant);

    // Parallel addition
    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        arr[i] = arr[i] + constant;
    }

    // Print result
    printf("\nUpdated array:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Free memory
    free(arr);

    return 0;
}
[23bcs123@mepcolinux ex8]$./prog2

Addition of constant valu with array elements
Enter the size of the array: 10
Enter 10 elements:
1
2
3
4
5
6
7
8
9
10
Enter the constant value to add: 6

Updated array:
7 8 9 10 11 12 13 14 15 16
[23bcs123@mepcolinux ex8]$cat prog3.c
#include<stdio.h>
#include<stdlib.h>
#include<omp.h>

int main(){
        printf("\nMirror image of an array\n");
        int m;
        int u,i,j;
        int a[100][100];
        int res[100][100];
        printf("enter the matrix size :");
        scanf("%d",&m);
        u = m-1;
        printf("enter the matrix element :\n");
        for(i=0;i<m;i++){
                for(j=0;j<m;j++){
                        scanf("%d",&a[i][j]);
                }
        }
        #pragma omp parallel for
        for(i=0;i<m;i++){
                for(j=0;j<m;j++){
                        res[i][j] = a[i][u];
                        u = u-1;
                }
                u = m-1;
        }
        printf("Resultant Matrix :\n");
        for(i=0;i<m;i++){
                for(j=0;j<m;j++){
                        printf("%d ",res[i][j]);
                }
                printf("\n");
        }
}
[23bcs123@mepcolinux ex8]$./prog3

Mirror image of an array
enter the matrix size :3
enter the matrix element :
1 2 3
4 5 6
7 8 9
Resultant Matrix :
3 2 1
6 5 4
9 8 7
[23bcs123@mepcolinux ex8]$cat prog4.c
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n, i;

    printf("Enter the size of array: ");
    scanf("%d", &n);

    int a[n], res[n];

    printf("Enter %d elements:\n", n);
    for(i = 0; i < n; i++) {
        scanf("%d", &a[i]);
    }

    // Running minimum logic
    res[0] = a[0];

    for(i = 1; i < n; i++) {
        if(a[i] < res[i - 1]) {
            res[i] = a[i];
        } else {
            res[i] = res[i - 1];
        }
    }

    // Output result
    printf("\nRunning Minimum Array:\n");
    for(i = 0; i < n; i++) {
        printf("%d ", res[i]);
    }

    printf("\n");

    return 0;
}
[23bcs123@mepcolinux ex8]$./prog4
Enter the size of array: 5
Enter 5 elements:
5
3
6
2
9

Running Minimum Array:
5 3 3 2 2
[23bcs123@mepcolinux ex8]$exit

Script done on Wednesday 25 March 2026 04:00:47 PM IST