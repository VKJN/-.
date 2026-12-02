#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <time.h>
#include <unistd.h>

int main(int stgs, char *avgv[])
{
    int n = atoi(avgv[1]);

    if(n < 2){
        printf("N must be >= 2");
        exit(-1);
    }

    int *array;   
    int shmid;  
    int is_first = 0;
    char pathname[] = "task-2.c"; 
    key_t key;

    if((key = ftok(pathname,0)) < 0){
        printf("Can\'t generate key\n");
        exit(-1);
    }

    int t = 3 + n * n;

    if((shmid = shmget(key, t * sizeof(int), 0666|IPC_CREAT|IPC_EXCL)) < 0){
        if(errno != EEXIST){
            printf("Can\'t create shared memory\n");
            exit(-1);
        } 
        else {
            if((shmid = shmget(key, t * sizeof(int), 0)) < 0){
                printf("Can\'t find shared memory\n");
                exit(-1);
            }
            is_first = 0;
        }
    }
    else{
        is_first = 1;
    }

    if((array = (int *)shmat(shmid, NULL, 0)) == (int *)(-1)){
        printf("Can't attach shared memory\n");
        exit(-1);
    }

    int my_id;

    if(is_first){
        array[0] = 1;
        array[1] = 0;
        array[2] = 0;

        my_id = 1;
        
        while(array[0] < n){
            usleep(100000);
        }

        srand(time(NULL));
        for(int i = 0; i < n * n; i++){
            array[3 + i] = rand() % n + 1;
        }

        array[1] = 1;

        while(array[2] < n - 1){
            usleep(100000);
        }

        printf("result: \n");
        for(int i = 0; i < n * n; i++){
            printf("%d ", array[3 + i]);
        }

        if(shmdt(array) < 0){
            printf("Can't detach shared memory\n");
            exit(-1);
        }
        shmctl(shmid, IPC_RMID, NULL);
    }

    else{
        array[0] += 1;
        my_id = array[0];

        while(array[1] == 0){
            usleep(100000);
        }

        int count = 0;;
        for( int i = 0; i < n * n; i++){
            if(array[3 + i] == my_id){
                count++;
            }
        }
        
        printf("Process %d: count = %d\n", my_id, count);

        array[2] += 1;

        if(shmdt(array) < 0){
            printf("Can't detach shared memory\n");
            exit(-1);
        }
    }

    return 0;
}