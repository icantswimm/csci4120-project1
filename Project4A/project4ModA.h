#ifndef PROJECT4MODA
#define PROJECT4MODA

/*
In the output the producer runs many times(students 0–9, then later 11–20)
before the consumer gets a long turn, and vice versa.
Nothing in the lock implementation guarantees that a thread that is waiting
to enter its critical section will eventually be allowed in within a finite
number of entries by the other thread.
A thread can keep re-acquiring the lock immediately after releasing it,
so the other thread can be postponed indefinitely.
*/

#define _GNU_SOURCE /*For CPU_SET*/

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h> /*for pthread library*/
#include <unistd.h> /* For sleep()*/

#include <threads.h>

#define BUFFER_SIZE 10
#define THRD_COUNT 2

int lock=0;
int count=0;
struct student_record {
    int student_ID;
};

struct student_record *sharred_buffer[BUFFER_SIZE];

void* producer(void *arg){

    struct student_record* next_record;
    int i=0;
    int in=0;
    while(true){
        /*
        =================================
        Remainder Section
        =================================
        */
        //produce an item
        next_record=(struct student_record*)malloc(sizeof(struct student_record));
        //initialize the item
        next_record->student_ID=i++;

        //wait if buffer is full
        while(count==BUFFER_SIZE){
            //sleep for sometime to avoid busy wait
            sleep(1);
        }
        
        //place new item in the shared buffer
        sharred_buffer[in]=next_record;
        //increment in
        in = (in+1)%BUFFER_SIZE;

        /*
        =================================
        Entry Section
        =================================
        */

        /*
        ToDo1: Aquire the lock using compare and swap atomic instruction.
        Also, if a thread fails to aquire the lock, sleep for 1 second (i.e., sleep(1))
        to avoid busy waiting.
        */
       while (!__sync_bool_compare_and_swap(&lock, 0, 1)){
        sleep(1);
       }

        /*
        =================================
        Critical Section
        =================================
        */

        //increment count
        ++count;

        printf("Producer placed record of student %d in the shared buffer\n", next_record->student_ID);

        /*
        =================================
        Exit Section
        =================================
        */

        /*
        ToDo3: Release the lock
        */
       lock = 0;

        //sleep(1);
        
    }
    
    
}

void* consumer(void *arg){
    struct student_record* pick_record;
    int out=0;
    while (true){
        /*
        =================================
        Remainder Section
        =================================
        */
        //wait if shared buffer is empty
        while(count==0){
            //sleep for sometime to avoid busy wait
            sleep(1);
        }
        

        
        //retrieve a record
        pick_record=sharred_buffer[out];
        //increment out
        out=(out+1)%BUFFER_SIZE;

        /*
        =================================
        Entry Section
        =================================
        */

        /*
        ToDo2: Aquire the lock using compare and swap atomic instruction.
        Also, if a thread fails to aquire the lock, sleep for 1 second (i.e., sleep(1))
        to avoid busy waiting.
        */
        while (!__sync_bool_compare_and_swap(&lock, 0, 1)){
        sleep(1);
       }
        /*
        =================================
        Critical Section
        =================================
        */

        //decrement count
        --count;

        /*
        =================================
        Exit Section
        =================================
        */

        /*
        ToDo4: Release the lock
        */
       lock = 0;

        /*
        =================================
        Remainder Section
        =================================
        */
        //consume the retrieved item
        printf("Consumer picked record of student %d from the shared buffer\n", pick_record->student_ID);
        free(pick_record);
        
    }
    
}

#endif