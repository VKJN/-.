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

    if((shmid = shmget(key, 1024*sizeof(char), 0)) < 0){
            printf("Can\'t create shared memory\n");
            exit(-1);
    } 
    
    if((array = (char *)shmat(shmid, NULL, 0)) == (char *)(-1)){
        printf("Can't attach shared memory\n");
        exit(-1);
    }

    int k;
    printf("На сколько сдвинтуь? ");
    scanf("%d", &k);

    int len = strlen(array);
    char temp[1024];
    k = k % len;

    int j = 0;
    for(int i = k; i < len; i++){
        temp[j++] = array[i];
    }

    for(int i = 0; i < k; i++){
        temp[j++] = array[i];
    }

    temp[j] = '\0';
    strcpy(array, temp);
    printf("Результат: %s\n", array);

    if(shmdt(array) < 0){
        printf("Can't detach shared memory\n");
        exit(-1);
    }

    shmctl(shmid, IPC_RMID, NULL);
    return 0;
}
