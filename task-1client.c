#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

int main()
{
    char *array;    
    int shmid;      

    char pathname[] = "task-1client.c"; 

    key_t key; 
    
    if((key = ftok(pathname,0)) < 0){
        printf("Can\'t generate key\n");
        exit(-1);
    }

    if((shmid = shmget(key, 1024*sizeof(char), 0666|IPC_CREAT)) < 0){
            printf("Can\'t create shared memory\n");
            exit(-1);
    } 
    
    if((array = (char *)shmat(shmid, NULL, 0)) == (char *)(-1)){
        printf("Can't attach shared memory\n");
        exit(-1);
    }

    printf("Введите строку: ");
    fgets(array, 1024, stdin);
    array[strcspn(array, "\n")] = '\0';

    if(shmdt(array) < 0){
        printf("Can't detach shared memory\n");
        exit(-1);
    }

    return 0;
}