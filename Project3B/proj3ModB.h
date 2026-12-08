#ifndef PROJECT3MODB
#define PROJECT3MODB

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h> /*for sleep() */
#include <pthread.h> /*for pthread library*/

#define MAX_THRD_COUNT 8

#define MAX_LINE 1024   // maximum length of input line

//int all_thread_created=0;
int n; //actual number of thread to be created <= MAX_THRD_COUNT
int GO;
int arrival_index=0;
int sleep_duration;
int arrival_seq[MAX_THRD_COUNT];//={5,0,4,2,3,7,1,6};
int IDs[MAX_THRD_COUNT];

// mutex for safe accessing of GO and arrival_index
static pthread_mutex_t go_mutex = PTHREAD_MUTEX_INITIALIZER;

int read_arrival_seq()
{
    char line[MAX_LINE];
    int count=0;
    FILE *Fin=fopen("arrival_seq.txt", "rb");

    if (Fin==NULL){
        printf("Failure in opening the file arrival_seq.txt\n");
        return 1;
    }

    // Read one line from the file
    if (fgets(line, sizeof(line), Fin) != NULL) {
        // Tokenize the line using comma as delimiter
        char *token = strtok(line, ",");
        while (token != NULL && count < n) {
            arrival_seq[count++] = atoi(token);  // convert string to integer
            token = strtok(NULL, ",");
        }
    }

    fclose(Fin);
    return 0;
}

void initialized_IDs()
{
    for (int i=0; i<MAX_THRD_COUNT;i++){
        IDs[i]=i;
    }
}

void* thread_function(void *arg){
    /*
    ToDo5:
    Encode the following pesudocode.

    while(GO!=my ID){
    sleep for user specified amount of time;
    }

    print "Thrdead_"+"my_ID"+" is schedled."

    set GO equal to IDs of the thread that appears next in the arrival sequence.

    terminate itself.
    */
    int my_ID = *(int *)arg;
    int current_GO;

    while (1) {
        pthread_mutex_lock(&go_mutex);
        current_GO = GO;
        pthread_mutex_unlock(&go_mutex);

        if (current_GO == my_ID) {
            break;
        }

        sleep(sleep_duration);
    }

    printf("Thread_%d is scheduled.\n", my_ID);
    fflush(stdout);

    pthread_mutex_lock(&go_mutex);

    arrival_index++;

    if (arrival_index < n) {
        GO = arrival_seq[arrival_index];
    } else {
        GO = -1; /* last scheduled thread */
    }

    pthread_mutex_unlock(&go_mutex);

    pthread_exit(NULL);
}
#endif