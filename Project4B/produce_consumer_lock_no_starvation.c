#include "project4ModB.h"

int main(int argc, char *argv[]) {

    pthread_t tid[THRD_COUNT];
    pthread_attr_t attr;  // set of thread attributes 
	pthread_attr_init (&attr);  // initialize the attribute structre with default values

    void *func_ptr[THRD_COUNT] = {producer, consumer};  
    
    // Create THRD_COUNT threads
    for (int i = 0; i< THRD_COUNT; i++) {
        /*
        ToDo1: Modify the thread creation code such that IDs[0] is passed as argument to "producer" function
        and IDs[1] is passed as argument to consumer function.

        These IDs are to be served purpose of variable "i" as explained in Slides W12D2.
        */

        int ret = pthread_create( &tid[i], &attr, func_ptr[i], &IDs[i]); // pass

        if (ret != 0) {
            printf("Failure in creating thread_%d\n", i);
            exit(0);
        }

    }

    for (int i = 0; i < THRD_COUNT; i++){
        pthread_join(tid[i], NULL/*exit status is not copied*/);
    }

    return 0;
}
