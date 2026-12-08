/*
====================================================
main function/thread serves as PseudoScheduler (PS).
====================================================
1) It reads arriavl sequence for n number of threads from a file "arrival_seq.txt" and 
initialize an array "arrival_seq" with the values read from the file.

arrival sequence is a list of thread IDs in the order they arrive at ready queue for example, for n=4,
the arrival sequences can be

0, 1, 2, 3 or 
3, 2, 1, 0 or 
2, 1, 0, 3

2) It then initializes an array "IDs" that holds the IDs of MAX_THRD_COUNT threads. The array is initialize to values 
IDs[MAX_THRD_COUNT]={0,1,2,3,4, ....., MAX_THRD_COUNT-1}

3) Scheduler then spawns n number of threads and assigns them IDs[i] where i=0,...,n-1

4) scheduler then set GO=arrival_seq[0]

5) Finally scheduler waits fo n number of spawned threads to complete.

===============
spawned_thread:
===============

while(GO!=my ID){
sleep for user specified amount of time;
}

print "Thrdead_"+"my_ID"+" is schedled."

set GO equal to IDs of the thread that appears next in the arrival sequence.

terminate itself.
*/

#include "proj3ModB.h"
int main(int argc, char *argv[]){
    if (argc != 3) {
        printf("Usage: %s number_of_threads_to_be_spawned(must not be greater than %d) sleep_duration\n", argv[0], MAX_THRD_COUNT);
        return 1;
    }

    n=atoi(argv[1]);
    sleep_duration=atoi(argv[2]);

    pthread_t tid[MAX_THRD_COUNT];
    pthread_attr_t attr;  /* set of thread attributes */    
	pthread_attr_init (&attr);  /*initialize the attribute structre with default values*/
    
    /*Read arrival seq from the file "arrival_seq.txt"*/
    read_arrival_seq();

    /*initialize IDs array*/
    initialized_IDs();
    
    /*
    ToDo1:
    Before creation of threads, GO needs to be set a value such that none of the threads is 
    "pseudo-scheduled" untill all threads have been created.
    */
    GO = -1;

    /*
    ToDo2: 
    Create n number of threads, each passed IDs[i] as its ID. 
    Each thread executes the function "thread_function".

    Note that IDs[i] is a user-level argument passed to a thread which acts as its "fake ID". 
    Remember that real thread IDs are assigned but system (and returned in a pthread_t type variable), 
    and those IDs cannot be known in advance, until the threads are actually created
    */
    for (int i = 0; i < n; i++) {
        if (pthread_create(&tid[i], &attr, thread_function, (void *)&IDs[i]) != 0) {
            perror("pthread_create");
            return 1;
        }
    }

    /*
    ToDO3:
    Set GO to first thread ID appearing in the arrivale sequence
    */
    pthread_mutex_lock(&go_mutex);
    GO = arrival_seq[0];
    pthread_mutex_unlock(&go_mutex);

    /*
    ToDo4:
    Wait for all thread to completed
    */
    for (int i = 0; i < n; i++) {
        pthread_join(tid[i], NULL);
    }

    pthread_attr_destroy(&attr);

    return 0;
}