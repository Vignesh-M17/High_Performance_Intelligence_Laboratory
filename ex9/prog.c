Script started on Wednesday 08 April 2026 03:59:49 PM IST
[23bcs123@mepcolinux ex9]$ls
a.out  ex9.prn  prog1.c  prog2.c  prog3.c
[23bcs123@mepcolinux ex9]$cat prog1.c
#include<stdio.h>
#include<stdlib.h>
#include<omp.h>

int main() {
    int n;
    printf("=================== Saddle Point ======================\n");
    printf("Enter number of rows and columns: ");
    scanf("%d",&n);

    int a[n][n];

    printf("Enter the elements of the matrix:\n");
    for (int i = 0; i<n; i++) {
        for (int j = 0; j<n; j++) {
            scanf("%d", &a[i][j]);
        }
    }

    int saddlePointCount = 0;

    for (int i = 0; i<n; i++) {
        int min = a[i][0];
     int minColIndex = 0;
        for (int j = 1; j<n; j++) {
            if (a[i][j] < min) {
                min = a[i][j];
                minColIndex = j;
            }
        }
        int isSaddle = 1;
        for (int k = 0; k<n; k++) {
            if (a[k][minColIndex] > min) {
                isSaddle = 0;
                break;
            }
        }

        if (isSaddle) {
            saddlePointCount++;
        }
    }

    printf("Number of saddle points: %d\n", saddlePointCount);

    return 0;
}
[23bcs123@mepcolinux ex9]$g++ prog1.c
[23bcs123@mepcolinux ex9]$./a.out
=================== Saddle Point ======================
Enter number of rows and columns: 3
Enter the elements of the matrix:
1 2 3
4 5 6
7 8 9
Number of saddle points: 1
[23bcs123@mepcolinux ex9]$cat prog2.c
#include<stdio.h>
#include<stdlib.h>
#include<omp.h>

int main(){
        printf("============================ Sum of all elements divisible by K ============================\n");
        int n,k,sum=0;
        int i,j;
        int a[100][100];
        printf("enter the rows and columns size :");
        scanf("%d",&n);
        printf("enter the matrix elements :\n");
        for (i=0;i<n;i++){
                for(j=0;j<n;j++){
                        scanf("%d",&a[i][j]);
                }
        }
        printf("enter the k value :");
        scanf("%d",&k);
        #pragma omp parallel for reduction(+:sum)
                for (i=0;i<n;i++){
                        for(j=0;j<n;j++){
                                if(a[i][j]%k==0){
                                        sum+=a[i][j];
                                }
                        }
                }
        printf("sum of all elements divisible by %d in a matrix :%d\n",k,sum);
        return 0;
}
[23bcs123@mepcolinux ex9]$g++ prog2.c
[23bcs123@mepcolinux ex9]$./a.out
============================ Sum of all elements divisible by K ============================
enter the rows and columns size :3
enter the matrix elements :
1 2 3
4 5 6
7 8 9
enter the k value :3
sum of all elements divisible by 3 in a matrix :18
[23bcs123@mepcolinux ex9]$cat prog3.c
#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

double f(double x) {
    return x * x;
}

int main() {
    double a, b;
    int n;
    double h, integral;
    printf("====================================== Trapezoidal Rule ============================================");
    printf("Enter lower limit (a): ");
    scanf("%lf", &a);
    printf("Enter upper limit (b): ");
    scanf("%lf", &b);
    printf("Enter number of trapezoids (n): ");
    scanf("%d", &n);
    h = (b - a) / n;
    integral = (f(a) + f(b)) / 2.0;
    double sum = 0.0;
    double critical_sum = 0.0;
    #pragma omp parallel
    {
        double local_sum = 0.0;
        #pragma omp for reduction(+:sum)
        for (int i = 1; i < n; i++) {
            double x = a + i * h;
            sum += f(x);
            local_sum += f(x);
        }
        #pragma omp critical
        {
            critical_sum += local_sum;
        }
    }
    integral = h * (integral + sum);
    printf("\nUsing reduction:");
    printf("\nApproximate integral = %lf\n", integral);
    printf("\nUsing critical (for verification):");
    printf("\nSum from critical = %lf\n", critical_sum);
    return 0;
}

[23bcs123@mepcolinux ex9]$g++ prog3.c
[23bcs123@mepcolinux ex9]$./a.out
====================================== Trapezoidal Rule ============================================Enter lower limit (a): 5
Enter upper limit (b): 10
Enter number of trapezoids (n): 2

Using reduction:
Approximate integral = 296.875000

Using critical (for verification):
Sum from critical = 56.250000
[23bcs123@mepcolinux ex9]$exit

Script done on Wednesday 08 April 2026 04:00:57 PM IST