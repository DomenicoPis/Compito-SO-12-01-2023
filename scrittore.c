#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/shm.h>

#include "buffer.h"

int main()
{
    printf("[%d] Avvio scrittore\n", getpid());

    key_t chiave_shm = ftok(".", 'b');

    int shm_id = shmget(chiave_shm, sizeof(buffer), 0);
    if(shm_id < 0) {
        perror("Errore creazione shared memory");
        exit(1);
    }

    buffer * b = (buffer *) shmat(shm_id, NULL, 0);
    if(b == (void*)-1) {
        perror("Errore attach shared memory");
        exit(1);
    }

        key_t sem_chiave = ftok(".", 'c');

    int sem_id = semget(sem_chiave, 4, 0);
    if(sem_id < 0){
        perror("errore semget");
        exit(1);
    }

    srand(getpid());

    for(int i=0; i<NUMERO_SCRITTURE; i++) {

        char val_1 = 'A' + (rand() % 26);
        char val_2 = 'a' + (rand() % 26);

        scrivi_buffer(b, sem_id, val_1, val_2);
    }

    return 0;

}
