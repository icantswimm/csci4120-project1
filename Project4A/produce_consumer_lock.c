#include "project4ModA.h"

int main(int argc, char *argv[]) {
    

    pthread_t tid[THRD_COUNT];
    pthread_attr_t attr;  /* set of thread attributes */    
	pthread_attr_init (&attr);  /*initialize the attribute structre with default values*/

    //array of function pointers
    void *func_ptr[THRD_COUNT]={producer,consumer};  

    /*Create THRD_COUNT threads*/
    for (int i=0;i<THRD_COUNT;i++){
        if(pthread_create(
            &(tid[i]) /*address of the thread id*/, 
            &attr /*start the thread with specified attributes */,                        				
            func_ptr[i] /*function executed by the thread*/,  
            NULL /*argument for the function i.e., its ID*/
            )!=0){
                printf("Failure in creating thread_%d\n",i);
                exit(0);
            }
    }

    for (int i=0;i<THRD_COUNT;i++){
        pthread_join(tid[i],NULL/*exit status is not copied*/);
    }


    return 0;
}
