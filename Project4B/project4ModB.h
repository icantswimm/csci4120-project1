#ifndef PROJECT4MODB
#define PROJECT4MODB

#define _GNU_SOURCE /*For CPU_SET*/

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h> /*for pthread library*/
#include <unistd.h> /* For sleep()*/
#include <threads.h>

#define BUFFER_SIZE 10
#define THRD_COUNT 2

int lock = 0;
int count = 0;
bool waiting[THRD_COUNT];

int IDs[THRD_COUNT] = {0, 1};

struct student_record {
    int student_ID;
};

struct student_record *sharred_buffer[BUFFER_SIZE];

void* producer(void *arg) {
    int *my_ID_ptr = (int*)(arg);
    int my_ID = *my_ID_ptr;

    printf("Producer ID is %d\n", my_ID);

    struct student_record* next_record;

    int next_ID;
    int key;

    int i = 0;
    int in = 0;
    while(true){

        // Remainder Section

        // produce an item
        next_record = (struct student_record*)malloc(sizeof(struct student_record));

        // initialize the item
        next_record->student_ID = i++;

        // wait if buffer is full
        while(count==BUFFER_SIZE){
            sleep(1); // sleep for sometime to avoid busy waiting
        }

        // place new item in the shared buffer
        sharred_buffer[in] = next_record;

        // increment in
        in = (in+1) % BUFFER_SIZE;

        // ToDo2: implement Entry Section for producer

        waiting[my_ID] = true;

        key = 1;
        while (waiting[my_ID] && key == 1) {
            key = !__sync_bool_compare_and_swap(&lock, 0, 1);
        }
        
        waiting[my_ID] = false;

        // End ToDo2

        // Critical Section

        ++count; // increment count
        printf("Producer placed record of student %d in the shared buffer\n", next_record->student_ID);

        //sleep(1);

        // ToDo4: implement Exit Section for producer
        
        next_ID = (my_ID + 1) % THRD_COUNT; // step through thread ids
        while ( (next_ID != my_ID) && !waiting[next_ID]) {
            next_ID = (next_ID + 1) % THRD_COUNT;
        }

        if (next_ID == my_ID) {
            lock = 0; // no waits, release lock
        } else {
            waiting[next_ID] = false; // hand over to waiting thread
        }

        // End ToDo4
    }
}

void* consumer(void *arg){
    int *my_ID_ptr = (int*)(arg);
    int my_ID = *my_ID_ptr;

    printf("Consumer ID is %d\n", my_ID);

    struct student_record* pick_record;

    int next_ID;
    int key;

    int out = 0;
    while (true){
        // Remainder Section

        // wait if shared buffer is empty
        while(count==0){
            sleep(1); // sleep for sometime to avoid busy waiting
        }

        // retrieve a record
        pick_record = sharred_buffer[out];

        // increment out
        out = (out+1) % BUFFER_SIZE;

        // ToDo3: implement Entry Section for consumer
        
        waiting[my_ID] = true;

        key = 1;
        while (waiting[my_ID] && key == 1) {
            key = !__sync_bool_compare_and_swap(&lock, 0, 1);
        }
        
        waiting[my_ID] = false;

        // End Todo3

        // Critical Section

        --count; // decrement count
        
        // ToDo5: implement Exit Section for consumer

        next_ID = (my_ID + 1) % THRD_COUNT; // step through thread ids
        while ( (next_ID != my_ID) && !waiting[next_ID]) {
            next_ID = (next_ID + 1) % THRD_COUNT;
        }

        if (next_ID == my_ID) {
            lock = 0; // no waits, release lock
        } else {
            waiting[next_ID] = false; // hand over to waiting thread
        }

        // End ToDo5

        // Remainder Section

        // consume the retrieved item
        printf("Consumer picked record of student %d from the shared buffer\n", pick_record->student_ID);
        free(pick_record);
    }
}

#endif