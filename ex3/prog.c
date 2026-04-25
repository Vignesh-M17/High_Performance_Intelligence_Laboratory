Script started on Wednesday 04 February 2026 03:42:55 PM IST
[23bcs123@mepcolinux 3b]$cat prog.c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size;
    int N = 0, search_number = 0;
    int local_count = 0, global_count = 0;
    int *array = NULL;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0)
    {
        // 1. Get N from user
        printf("Enter the number of elements: ");
        fflush(stdout);
        scanf("%d", &N);

        // Seed and generate random array
        srand(time(NULL)); // Use current time as seed
        array = (int *)malloc(N * sizeof(int));
        printf("Generated Array: ");
        for (int i = 0; i < N; i++)
        {
            array[i] = rand() % 10; // Fixed: Use rand() instead of srand()
            printf("%d ", array[i]);
        }

        printf("\nEnter number to search: ");
        fflush(stdout);
        scanf("%d", &search_number);
    }

    // 2. Broadcast N so all processes know how much memory to allocate
    MPI_Bcast(&N, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(&search_number, 1, MPI_INT, 0, MPI_COMM_WORLD);

    int local_n = N / size;
    int *local_array = (int *)malloc(local_n * sizeof(int));

    // 3. Scatter the array chunks
    MPI_Scatter(array, local_n, MPI_INT, local_array, local_n, MPI_INT, 0, MPI_COMM_WORLD);

    // 4. Local computation
    for (int i = 0; i < local_n; i++)
    {
        if (local_array[i] == search_number)
            local_count++;
    }

    printf("Process %d received %d elements and found %d occurrences\n", rank, local_n, local_count);

    // 5. Aggregate results
    MPI_Reduce(&local_count, &global_count, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);

    if (rank == 0)
    {
        printf("\nTotal frequency of %d = %d\n", search_number, global_count);
        free(array);
    }

    free(local_array);
    MPI_Finalize();
    return 0;
}
III-B2@gbl:~/23BCS123/ex3$ mpicc prog.c
III-B2@gbl:~/23BCS123/ex3$ mpiexec -n 4 ./a.out
Enter the number of elements: 20
Generated Array: 4 5 6 5 8 8 3 5 9 1 4 7 3 9 3 8 5 0 5 9
Enter number to search: 5
Process 0 received 5 elements and found 2 occurrences

Total frequency of 5 = 5
Process 1 received 5 elements and found 1 occurrences
Process 2 received 5 elements and found 0 occurrences
Process 3 received 5 elements and found 2 occurrences
III-B2@gbl:~/23BCS123/ex3$ mpiexec -n 4 ./a.out
Enter the number of elements: 900
Generated Array: 8 0 6 6 9 6 7 3 6 1 6 1 5 9 2 4 6 8 6 5 0 9 9 9 8 8 4 9 9 8 1 7 0 8 5 9 6 2 3 5 6 1 6 3 0 8 7 9 8 4 4 1 3 3 2 3 1 8 4 2 8 6 2 8 6 7 7 2 2 2 7 8 3 4 1 4 4 0 5 5 4 9 8 0 2 0 5 5 8 0 7 6 8 9 6 6 9 3 8 1 6 8 9 1 4 2 7 0 2 2 5 9 1 5 1 5 5 6 2 5 8 2 3 8 3 9 4 2 5 5 5 1 5 4 4 9 8 2 1 3 4 9 2 8 4 3 3 2 1 8 9 2 0 3 0 5 4 5 8 9 2 3 2 7 0 7 8 0 1 9 3 5 8 7 5 3 2 1 7 4 9 6 6 1 1 6 6 6 3 4 5 5 0 0 2 2 7 2 2 8 2 6 5 0 3 1 5 6 2 4 2 3 1 8 4 2 6 0 8 2 7 6 7 9 6 2 1 5 4 3 3 8 1 0 1 5 1 6 3 5 3 5 8 4 5 4 8 1 5 9 5 4 5 5 3 3 7 6 8 3 9 3 4 1 3 5 8 7 3 1 4 6 8 3 0 3 7 1 6 4 0 2 0 5 7 5 0 6 1 8 1 3 3 5 6 8 0 4 5 4 7 0 0 5 5 3 8 4 4 6 9 4 8 1 1 5 7 1 3 8 1 5 1 4 2 7 2 3 3 0 9 0 2 1 7 7 6 7 1 2 4 2 6 2 4 9 0 1 2 5 1 3 0 5 9 5 4 4 8 8 6 9 0 8 0 8 7 9 7 8 1 1 3 0 6 7 9 6 0 4 3 1 9 6 8 9 1 3 5 1 3 1 0 3 1 2 3 8 1 1 8 3 4 1 3 0 0 4 8 0 8 2 4 8 8 4 9 9 7 4 0 2 7 2 8 0 4 1 8 8 4 8 1 1 0 6 1 2 2 0 5 1 4 1 1 2 5 0 3 5 6 5 7 5 7 5 7 1 9 5 9 5 5 2 6 7 0 8 0 3 0 5 6 4 8 7 8 3 9 3 8 7 8 6 4 5 1 1 8 0 8 0 6 3 2 4 3 3 2 3 8 4 0 4 0 8 3 0 1 4 3 2 3 1 8 9 8 1 0 7 4 0 7 2 5 1 6 8 6 1 3 4 5 3 0 8 3 5 8 5 1 4 9 6 5 7 5 6 0 7 3 4 7 2 6 5 3 5 3 2 6 7 6 3 2 9 1 6 6 2 3 8 6 2 4 3 1 2 9 1 9 4 6 9 6 4 4 2 9 9 4 7 6 2 3 9 3 4 7 0 8 0 0 4 2 4 8 5 8 7 6 8 4 4 7 0 1 3 4 2 2 0 0 1 5 3 2 8 9 9 8 8 9 8 2 3 5 2 8 3 2 6 3 6 1 2 8 2 5 5 4 8 5 6 9 0 1 1 1 1 2 9 1 3 0 5 6 7 8 6 2 2 2 6 8 5 8 8 9 4 3 6 4 1 4 5 1 6 8 2 9 0 4 0 3 6 5 1 3 5 7 7 7 1 3 7 9 4 6 8 0 1 6 4 2 1 1 6 7 9 0 6 9 4 8 4 2 3 5 5 9 4 5 8 7 8 6 6 4 4 7 4 7 5 8 0 6 9 6 5 0 6 1 9 3 1 3 5 5 0 3 6 4 8 6 2 8 4 0 3 8 7 7 8 5 8 8 1 9 6 7 0 4 0 1 7 2 7 5 9 7 8 5 2 8 3 6 6 8 6 9 8 6 9 6 1 7 6 4 8 2 3 0 7 4 2 6 8 9 3 9 8 3 6 2 1 9 8 8 7 7 9 6 5 0 4 6 9 1 2 8 3 6 8 2 2 2 1 0 3 4 9 2 8 5 4 1 6 5 1 4 2 3 2 7 3 6 5 3 9 7 3 3 5 1 7 7 6 0 9 9 7 8 1 5 5 8 8 2 3 0 8 5 3 0 4 6 8 9 1
Enter number to search: 1
Process 3 received 225 elements and found 20 occurrences
Process 0 received 225 elements and found 20 occurrences

Total frequency of 1 = 96
Process 1 received 225 elements and found 36 occurrences
Process 2 received 225 elements and found 20 occurrences
[23bcs123@mepcolinux 3b]$exit

Script done on Wednesday 04 February 2026 03:43:02 PM IST
[23bcs123@mepcolinux 3b]$cat prog.c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size;
    int N = 0, search_number = 0;
    int local_count = 0, global_count = 0;
    int *array = NULL;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0)
    {
        // 1. Get N from user
        printf("Enter the number of elements: ");
        fflush(stdout);
        scanf("%d", &N);

        // Seed and generate random array
        srand(time(NULL)); // Use current time as seed
        array = (int *)malloc(N * sizeof(int));
        printf("Generated Array: ");
        for (int i = 0; i < N; i++)
        {
            array[i] = rand() % 10; // Fixed: Use rand() instead of srand()
            printf("%d ", array[i]);
        }

        printf("\nEnter number to search: ");
        fflush(stdout);
        scanf("%d", &search_number);
    }

    // 2. Broadcast N so all processes know how much memory to allocate
    MPI_Bcast(&N, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(&search_number, 1, MPI_INT, 0, MPI_COMM_WORLD);

    int local_n = N / size;
    int *local_array = (int *)malloc(local_n * sizeof(int));

    // 3. Scatter the array chunks
    MPI_Scatter(array, local_n, MPI_INT, local_array, local_n, MPI_INT, 0, MPI_COMM_WORLD);

    // 4. Local computation
    for (int i = 0; i < local_n; i++)
    {
        if (local_array[i] == search_number)
            local_count++;
    }

    printf("Process %d received %d elements and found %d occurrences\n", rank, local_n, local_count);

    // 5. Aggregate results
    MPI_Reduce(&local_count, &global_count, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);

    if (rank == 0)
    {
        printf("\nTotal frequency of %d = %d\n", search_number, global_count);
        free(array);
    }

    free(local_array);
    MPI_Finalize();
    return 0;
}
III-B2@gbl:~/23BCS123/ex3$ mpicc prog.c
III-B2@gbl:~/23BCS123/ex3$ mpiexec -n 4 ./a.out
Enter the number of elements: 20
Generated Array: 4 5 6 5 8 8 3 5 9 1 4 7 3 9 3 8 5 0 5 9
Enter number to search: 5
Process 0 received 5 elements and found 2 occurrences

Total frequency of 5 = 5
Process 1 received 5 elements and found 1 occurrences
Process 2 received 5 elements and found 0 occurrences
Process 3 received 5 elements and found 2 occurrences
III-B2@gbl:~/23BCS123/ex3$ mpiexec -n 4 ./a.out
Enter the number of elements: 900
Generated Array: 8 0 6 6 9 6 7 3 6 1 6 1 5 9 2 4 6 8 6 5 0 9 9 9 8 8 4 9 9 8 1 7 0 8 5 9 6 2 3 5 6 1 6 3 0 8 7 9 8 4 4 1 3 3 2 3 1 8 4 2 8 6 2 8 6 7 7 2 2 2 7 8 3 4 1 4 4 0 5 5 4 9 8 0 2 0 5 5 8 0 7 6 8 9 6 6 9 3 8 1 6 8 9 1 4 2 7 0 2 2 5 9 1 5 1 5 5 6 2 5 8 2 3 8 3 9 4 2 5 5 5 1 5 4 4 9 8 2 1 3 4 9 2 8 4 3 3 2 1 8 9 2 0 3 0 5 4 5 8 9 2 3 2 7 0 7 8 0 1 9 3 5 8 7 5 3 2 1 7 4 9 6 6 1 1 6 6 6 3 4 5 5 0 0 2 2 7 2 2 8 2 6 5 0 3 1 5 6 2 4 2 3 1 8 4 2 6 0 8 2 7 6 7 9 6 2 1 5 4 3 3 8 1 0 1 5 1 6 3 5 3 5 8 4 5 4 8 1 5 9 5 4 5 5 3 3 7 6 8 3 9 3 4 1 3 5 8 7 3 1 4 6 8 3 0 3 7 1 6 4 0 2 0 5 7 5 0 6 1 8 1 3 3 5 6 8 0 4 5 4 7 0 0 5 5 3 8 4 4 6 9 4 8 1 1 5 7 1 3 8 1 5 1 4 2 7 2 3 3 0 9 0 2 1 7 7 6 7 1 2 4 2 6 2 4 9 0 1 2 5 1 3 0 5 9 5 4 4 8 8 6 9 0 8 0 8 7 9 7 8 1 1 3 0 6 7 9 6 0 4 3 1 9 6 8 9 1 3 5 1 3 1 0 3 1 2 3 8 1 1 8 3 4 1 3 0 0 4 8 0 8 2 4 8 8 4 9 9 7 4 0 2 7 2 8 0 4 1 8 8 4 8 1 1 0 6 1 2 2 0 5 1 4 1 1 2 5 0 3 5 6 5 7 5 7 5 7 1 9 5 9 5 5 2 6 7 0 8 0 3 0 5 6 4 8 7 8 3 9 3 8 7 8 6 4 5 1 1 8 0 8 0 6 3 2 4 3 3 2 3 8 4 0 4 0 8 3 0 1 4 3 2 3 1 8 9 8 1 0 7 4 0 7 2 5 1 6 8 6 1 3 4 5 3 0 8 3 5 8 5 1 4 9 6 5 7 5 6 0 7 3 4 7 2 6 5 3 5 3 2 6 7 6 3 2 9 1 6 6 2 3 8 6 2 4 3 1 2 9 1 9 4 6 9 6 4 4 2 9 9 4 7 6 2 3 9 3 4 7 0 8 0 0 4 2 4 8 5 8 7 6 8 4 4 7 0 1 3 4 2 2 0 0 1 5 3 2 8 9 9 8 8 9 8 2 3 5 2 8 3 2 6 3 6 1 2 8 2 5 5 4 8 5 6 9 0 1 1 1 1 2 9 1 3 0 5 6 7 8 6 2 2 2 6 8 5 8 8 9 4 3 6 4 1 4 5 1 6 8 2 9 0 4 0 3 6 5 1 3 5 7 7 7 1 3 7 9 4 6 8 0 1 6 4 2 1 1 6 7 9 0 6 9 4 8 4 2 3 5 5 9 4 5 8 7 8 6 6 4 4 7 4 7 5 8 0 6 9 6 5 0 6 1 9 3 1 3 5 5 0 3 6 4 8 6 2 8 4 0 3 8 7 7 8 5 8 8 1 9 6 7 0 4 0 1 7 2 7 5 9 7 8 5 2 8 3 6 6 8 6 9 8 6 9 6 1 7 6 4 8 2 3 0 7 4 2 6 8 9 3 9 8 3 6 2 1 9 8 8 7 7 9 6 5 0 4 6 9 1 2 8 3 6 8 2 2 2 1 0 3 4 9 2 8 5 4 1 6 5 1 4 2 3 2 7 3 6 5 3 9 7 3 3 5 1 7 7 6 0 9 9 7 8 1 5 5 8 8 2 3 0 8 5 3 0 4 6 8 9 1
Enter number to search: 1
Process 3 received 225 elements and found 20 occurrences
Process 0 received 225 elements and found 20 occurrences

Total frequency of 1 = 96
Process 1 received 225 elements and found 36 occurrences
Process 2 received 225 elements and found 20 occurrences
[23bcs123@mepcolinux 3b]$exit

Script done on Wednesday 04 February 2026 03:43:02 PM IST