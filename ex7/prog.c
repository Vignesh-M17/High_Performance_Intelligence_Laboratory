Script started on Wednesday 25 March 2026 04:01:55 PM IST
[23bcs123@mepcolinux ex7]$ls
a.out  ex7.prn  prog2.c  prog.c
[23bcs123@mepcolinux ex7]$cat prog.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define BUFFER_SIZE 20
#define MAX_WORD_LEN 50
#define NUM_THREADS 3

// Shared buffers
char input_buffer[BUFFER_SIZE][MAX_WORD_LEN];
char result_buffer[BUFFER_SIZE][MAX_WORD_LEN + 30];

int input_count = 0;
int result_count = 0;
int total_words = 0;
int processed_count = 0;

// Dictionary
const char *dictionary[] = {
    "apple", "ball", "cat", "dog",
    "linux", "pthreads", "server", "code"
};
int dict_size = 8;

// Synchronization
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond_input = PTHREAD_COND_INITIALIZER;
pthread_cond_t cond_result = PTHREAD_COND_INITIALIZER;

// Worker thread
void* spell_check_thread(void* arg) {
    while (1) {
        char word[MAX_WORD_LEN];

        pthread_mutex_lock(&mutex);

        // Wait for input
        while (input_count == 0 && processed_count < total_words) {
            pthread_cond_wait(&cond_input, &mutex);
        }

        // Exit condition
        if (processed_count >= total_words && input_count == 0) {
            pthread_mutex_unlock(&mutex);
            break;
        }

        // Take word (LIFO)
        strcpy(word, input_buffer[--input_count]);
        pthread_mutex_unlock(&mutex);

        // Spell check
        int is_correct = 0;
        for (int i = 0; i < dict_size; i++) {
            if (strcmp(word, dictionary[i]) == 0) {
                is_correct = 1;
                break;
            }
        }

        // Store result
        pthread_mutex_lock(&mutex);

        if (is_correct) {
            sprintf(result_buffer[result_count++], "%s: Correct", word);
        } else {
            sprintf(result_buffer[result_count++], "%s: Word Not Found", word);
        }

        processed_count++;

        pthread_cond_signal(&cond_result);
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

int main() {
    int n;

    printf("Enter the number of words to check: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > BUFFER_SIZE) {
        printf("Invalid input. Enter between 1 and %d.\n", BUFFER_SIZE);
        return 1;
    }

    total_words = n;

    pthread_t threads[NUM_THREADS];

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, spell_check_thread, NULL);
    }

    // Input words
    pthread_mutex_lock(&mutex);
    printf("Enter %d words:\n", n);

    for (int i = 0; i < n; i++) {
        scanf("%s", input_buffer[input_count++]);
    }

    pthread_cond_broadcast(&cond_input);
    pthread_mutex_unlock(&mutex);

    // Print results
    printf("\n--- Spell Check Results ---\n");

    pthread_mutex_lock(&mutex);

    while (processed_count < total_words) {
        while (result_count == 0 && processed_count < total_words) {
            pthread_cond_wait(&cond_result, &mutex);
        }

        while (result_count > 0) {
            printf("%s\n", result_buffer[--result_count]);
        }
    }

    pthread_mutex_unlock(&mutex);

    // 🔥 IMPORTANT FIX: Wake up all worker threads so they can exit
    pthread_mutex_lock(&mutex);
    pthread_cond_broadcast(&cond_input);
    pthread_mutex_unlock(&mutex);

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("\nAll words processed. Goodbye!\n");

    return 0;
}
[23bcs123@mepcolinux ex7]$g++ prog.c -lpthread
[23bcs123@mepcolinux ex7]$./a.out
Enter the number of words to check: 3
Enter 3 words:
apple
linux
axe

--- Spell Check Results ---
apple: Correct
linux: Correct
axe: Word Not Found

All words processed. Goodbye!
[23bcs123@mepcolinux ex7]$cat prog2.c
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
int pending_submissions = 0;
int max_limit = 0;
int evaluation_done = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond_evaluator = PTHREAD_COND_INITIALIZER;
pthread_cond_t cond_submitter = PTHREAD_COND_INITIALIZER;
void* student_submitter(void* arg) {
    char input;
    printf("\n--- COMMANDS ---\nType 's' and press Enter to SUBMIT a script.\n----------------\n");
    while (1) {
        // Wait for user to type 's'
        scanf(" %c", &input);
        if (input == 's' || input == 'S') {
            pthread_mutex_lock(&mutex);

            // Check if limit is reached
            while (pending_submissions >= max_limit) {
                printf("[System] LIMIT REACHED (%d). Waiting for evaluator...\n", max_limit);
                pthread_cond_wait(&cond_submitter, &mutex);
            }

            pending_submissions++;
            printf("[Student] Submission successful! Pending: %d\n", pending_submissions);

            pthread_cond_signal(&cond_evaluator);
            pthread_mutex_unlock(&mutex);
        }
        else if(input=='E'){
           exit(0);
        }else {
            printf("Invalid command. Use 's' to submit.\n");
        }
    }
    return NULL;
}

void* evaluator(void* arg) {
    while (1) {
        pthread_mutex_lock(&mutex);
        while (pending_submissions == 0) {
            pthread_cond_wait(&cond_evaluator, &mutex);
        }

        // Simulating evaluation time
        printf("[Evaluator] Starting evaluation...\n");
        pthread_mutex_unlock(&mutex);

        sleep(3); // Evaluation takes 3 seconds

        pthread_mutex_lock(&mutex);
        pending_submissions--;
        evaluation_done = 1;
        printf("[Evaluator] Finished. Remaining in queue: %d\n", pending_submissions);

        pthread_cond_signal(&cond_submitter);
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

void* monitor(void* arg) {
    int last_seen = -1;
    while (1) {
        pthread_mutex_lock(&mutex);
        if (pending_submissions != last_seen) {
            printf("\n>>> [Monitor] Queue Status: %d scripts waiting.\n", pending_submissions);
            last_seen = pending_submissions;
        }
        pthread_mutex_unlock(&mutex);
        usleep(500000);
    }
    return NULL;
        }

void* result_publisher(void* arg) {
    while (1) {
        pthread_mutex_lock(&mutex);
        if (evaluation_done) {
            printf("[Publisher] Result published for an evaluated script.\n");
            evaluation_done = 0;
        }
        pthread_mutex_unlock(&mutex);
        usleep(100000);
    }
    return NULL;
}

int main() {
    pthread_t t1, t2, t3, t4;

    printf("Enter the MAX capacity of the submission queue: ");
    scanf("%d", &max_limit);

    pthread_create(&t1, NULL, student_submitter, NULL);
    pthread_create(&t2, NULL, evaluator, NULL);
    pthread_create(&t3, NULL, monitor, NULL);
    pthread_create(&t4, NULL, result_publisher, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);
    pthread_join(t4, NULL);

    return 0;
}

[23bcs123@mepcolinux ex7]$g++ prog2.c -lpthread
[23bcs123@mepcolinux ex7]$./a.out
Enter the MAX capacity of the submission queue: 3

--- COMMANDS ---
Type 's' and press Enter to SUBMIT a script.
----------------

>>> [Monitor] Queue Status: 0 scripts waiting.
s
[Student] Submission successful! Pending: 1
[Evaluator] Starting evaluation...

>>> [Monitor] Queue Status: 1 scripts waiting.
s
[Student] Submission successful! Pending: 2

>>> [Monitor] Queue Status: 2 scripts waiting.
s
[Student] Submission successful! Pending: 3

>>> [Monitor] Queue Status: 3 scripts waiting.
s
[System] LIMIT REACHED (3). Waiting for evaluator...
s
[Evaluator] Finished. Remaining in queue: 2
[Evaluator] Starting evaluation...
[Student] Submission successful! Pending: 3
[System] LIMIT REACHED (3). Waiting for evaluator...
[Publisher] Result published for an evaluated script.
s
[Evaluator] Finished. Remaining in queue: 2
[Evaluator] Starting evaluation...
[Student] Submission successful! Pending: 3
[System] LIMIT REACHED (3). Waiting for evaluator...
[Publisher] Result published for an evaluated script.
[Evaluator] Finished. Remaining in queue: 2
[Evaluator] Starting evaluation...
[Student] Submission successful! Pending: 3
[Publisher] Result published for an evaluated script.
[Evaluator] Finished. Remaining in queue: 2
[Evaluator] Starting evaluation...
[Publisher] Result published for an evaluated script.

>>> [Monitor] Queue Status: 2 scripts waiting.
[Evaluator] Finished. Remaining in queue: 1
[Evaluator] Starting evaluation...
[Publisher] Result published for an evaluated script.

>>> [Monitor] Queue Status: 1 scripts waiting.
[Evaluator] Finished. Remaining in queue: 0
[Publisher] Result published for an evaluated script.

>>> [Monitor] Queue Status: 0 scripts waiting.
E
[23bcs123@mepcolinux ex7]$exit

Script done on Wednesday 25 March 2026 04:03:14 PM IST