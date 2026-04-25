[23bcs123@mepcolinux ex10]$cat p3.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>

#define MAX_QUEUE 10
#define MAX_LINE 100
#define NUM_PRODUCERS 2
#define NUM_CONSUMERS 2

char *queue[MAX_QUEUE];
int front = 0, rear = 0, count = 0;

omp_lock_t lock;

int producers_done = 0;

void enqueue(char *line)
{
    omp_set_lock(&lock);

    if (count < MAX_QUEUE)
    {
        queue[rear] = strdup(line);
        rear = (rear + 1) % MAX_QUEUE;
        count++;
    }

    omp_unset_lock(&lock);
}

char* dequeue()
{
    char *line = NULL;

    omp_set_lock(&lock);

    if (count > 0)
    {
        line = queue[front];
        front = (front + 1) % MAX_QUEUE;
        count--;
    }

    omp_unset_lock(&lock);

    return line;
}

void producer(int id)
{
    char filename[20];
    sprintf(filename, "file%d.txt", id + 1);

    FILE *fp = fopen(filename, "r");
    if (!fp)
    {
#pragma omp critical
        printf("Producer %d: Cannot open %s\n", id, filename);
#pragma omp atomic
        producers_done++;
        return;
    }

    char line[MAX_LINE];

    while (fgets(line, MAX_LINE, fp))
    {
        while (1)
        {
            omp_set_lock(&lock);
            if (count < MAX_QUEUE)
            {
                queue[rear] = strdup(line);
                rear = (rear + 1) % MAX_QUEUE;
                count++;

#pragma omp critical
                printf("Producer %d produced: %s", id, line);

                omp_unset_lock(&lock);
                break;
            }
            omp_unset_lock(&lock);
        }
    }

    fclose(fp);

#pragma omp critical
    printf("Producer %d finished\n", id);

#pragma omp atomic
    producers_done++;
}

void consumer(int id)
{
    while (1)
    {
        char *line = dequeue();

        if (line == NULL)
        {
            if (producers_done == NUM_PRODUCERS)
                break;
            continue;
        }

        char *token = strtok(line, " \t\n");

        while (token != NULL)
        {
#pragma omp critical
            printf("Consumer %d: %s\n", id, token);

            token = strtok(NULL, " \t\n");
        }

        free(line);
    }

#pragma omp critical
    printf("Consumer %d exiting\n", id);
}

int main()
{
    omp_init_lock(&lock);

#pragma omp parallel num_threads(NUM_PRODUCERS + NUM_CONSUMERS)
    {
        int tid = omp_get_thread_num();

        if (tid < NUM_PRODUCERS)
            producer(tid);
        else
            consumer(tid - NUM_PRODUCERS);
    }

    omp_destroy_lock(&lock);
    return 0;
}
[23bcs123@mepcolinux ex10]$g++ p3.c -fopenmp
[23bcs123@mepcolinux ex10]$./a.out
Producer 0 produced: Hello, I am Vignesh
Producer 1 produced: Hello World,there is a cat below the table.
Consumer 0: Hello,
Consumer 1: Hello
Consumer 0: World,there
Consumer 1: is
Producer 0 produced: This is to test EX-10
Consumer 1: cat
Consumer 0: a
Consumer 1: below
Consumer 0: the
Producer 0 finished
Consumer 0: This
Consumer 0: is
Consumer 0: to
Consumer 0: test
Consumer 0: EX-10
Consumer 1: table.
Producer 1 finished
Consumer 0 exiting
Consumer 1 exiting
[23bcs123@mepcolinux ex10]$cat file1.txt file2.txt
Hello, I am Vignesh
This is to test EX-10
Hello World,there is a cat below the table.
[23bcs123@mepcolinux ex10]$cat p4.c
#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <time.h>

#define QUEUE_SIZE 20
#define NUM_ITEMS 10
#define NUM_PRODUCERS 2
#define NUM_CONSUMERS 2

int queue[QUEUE_SIZE];
int front = 0, rear = 0, count = 0;

omp_lock_t lock;

float mean = 0, variance = 0;
int producers_done = 0;

int dequeue()
{
    int val = -1;

    omp_set_lock(&lock);

    if (count > 0)
    {
        val = queue[front];
        front = (front + 1) % QUEUE_SIZE;
        count--;
    }

    omp_unset_lock(&lock);

    return val;
}

void producer(int id)
{
    int produced = 0;
    unsigned int seed = time(NULL) + id;

    while (produced < NUM_ITEMS)
    {
        int value = rand_r(&seed) % 10;

        while (1)
        {
            omp_set_lock(&lock);

            if (count < QUEUE_SIZE)
            {
                queue[rear] = value;
                rear = (rear + 1) % QUEUE_SIZE;
                count++;

#pragma omp critical
                {
                    printf("Producer %d produced: %d\n", id, value);
                }

                omp_unset_lock(&lock);
                break;
            }

            omp_unset_lock(&lock);
        }

        produced++;
    }

#pragma omp atomic
    producers_done++;
}

void consumer(int id)
{
    int arr[NUM_ITEMS];
    int consumed = 0;

    while (1)
    {
        int val = dequeue();

        if (val == -1)
        {
            if (producers_done == NUM_PRODUCERS)
                break;
            continue;
        }

#pragma omp critical
        {
            printf("Consumer %d consumed: %d\n", id, val);
        }

        arr[consumed++] = val;

        if (consumed == NUM_ITEMS)
            break;
    }

    float local_mean = 0;
    for (int i = 0; i < consumed; i++)
        local_mean += arr[i];

    if (consumed > 0)
        local_mean /= consumed;

#pragma omp atomic
    mean += local_mean;

    float local_var = 0;
    for (int i = 0; i < consumed; i++)
        local_var += (arr[i] - local_mean) * (arr[i] - local_mean);

    if (consumed > 0)
        local_var /= consumed;

#pragma omp atomic
    variance += local_var;

#pragma omp critical
    {
        printf("Consumer %d done. Mean=%.2f Variance=%.2f\n", id, local_mean, local_var);
    }
}

int main()
{
    omp_init_lock(&lock);

    int total_threads = NUM_PRODUCERS + NUM_CONSUMERS;

#pragma omp parallel num_threads(total_threads)
    {
        int id = omp_get_thread_num();

        if (id < NUM_PRODUCERS)
            producer(id);
        else
            consumer(id - NUM_PRODUCERS);
    }

    printf("\nFinal Mean (sum): %.2f\n", mean);
    printf("Final Variance (sum): %.2f\n", variance);

    omp_destroy_lock(&lock);
    return 0;
}
[23bcs123@mepcolinux ex10]$g++ p4.c -fopenmp
[23bcs123@mepcolinux ex10]$./a.out
Producer 0 produced: 2
Producer 0 produced: 3
Consumer 1 consumed: 2
Producer 0 produced: 1
Consumer 0 consumed: 3
Producer 0 produced: 1
Producer 1 produced: 9
Producer 1 produced: 9
Producer 1 produced: 5
Producer 1 produced: 0
Producer 1 produced: 9
Producer 1 produced: 7
Consumer 1 consumed: 1
Producer 1 produced: 6
Producer 1 produced: 7
Consumer 0 consumed: 1
Consumer 1 consumed: 9
Producer 1 produced: 7
Producer 1 produced: 5
Consumer 0 consumed: 9
Consumer 1 consumed: 5
Producer 0 produced: 1
Producer 0 produced: 7
Consumer 0 consumed: 0
Consumer 1 consumed: 9
Producer 0 produced: 6
Consumer 1 consumed: 7
Producer 0 produced: 8
Producer 0 produced: 3
Producer 0 produced: 9
Consumer 1 consumed: 6
Consumer 1 consumed: 7
Consumer 1 consumed: 7
Consumer 1 consumed: 1
Consumer 1 done. Mean=5.40 Variance=8.44
Consumer 0 consumed: 5
Consumer 0 consumed: 7
Consumer 0 consumed: 6
Consumer 0 consumed: 8
Consumer 0 consumed: 3
Consumer 0 consumed: 9
Consumer 0 done. Mean=5.10 Variance=9.49

Final Mean (sum): 10.50
Final Variance (sum): 17.93
[23bcs123@mepcolinux ex10]$exit

Script done on Sat Apr 25 14:45:23 2026