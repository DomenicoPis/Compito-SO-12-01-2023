#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/msg.h>
#include <sys/wait.h>

#include "buffer.h"

int main() {

    printf("[%d] Creazione coda dei lettori\n", getpid());
    
    /* TODO: creazione chiave coda di messaggi */

    key_t chiave_queue = ftok(".", 'a');
   
    int queue = msgget(chiave_queue, IPC_CREAT | 0664);
    if(queue < 0){
        perror("errore msgget");
        exit(1);
    }
    
    printf("[%d] Creazione shared memory\n", getpid());

    /* TODO: creazione chiave shared memory */

    key_t chiave_shm = ftok(".", 'b');

    int shm_id = shmget(chiave_shm, sizeof(buffer), IPC_CREAT | 0664);
    if(shm_id < 0) {
        perror("Errore creazione shared memory");
        exit(1);
    }

    buffer * b = (buffer *) shmat(shm_id, NULL, 0);
    if(b == (void*)-1) {
        perror("Errore attach shared memory");
        exit(1);
    }

    /* TODO: inizializzare il buffer condiviso e le variabili per la sincronizzazione */

    b->num_lettori = 0;
    b->num_scrittori = 0;
    b->char_1 = 0;
    b->char_2 = 0;

    printf("[%d] Creazione semafori\n", getpid());

    /* TODO: creazione chiave semafori */

    key_t sem_chiave = ftok(".", 'c');

    int sem_id = semget(sem_chiave, 4, IPC_CREAT | 0664);
    if(sem_id < 0){
        perror("errore semget");
        exit(1);
    }

    /* TODO: Inizializzazione semafori per la sincronizzazione tra lettori e scrittori */

    int err;

    err = semctl(sem_id, SYNCH, SETVAL, 1);
    if(err < 0){
        perror("errore inizializzazione SYNCH");
        exit(1);
    }

    err = semctl(sem_id, MUTEXS, SETVAL, 1);
    if (err < 0){
        perror("errore inizializzazione MUTEXS");
        exit(1);
    }

    err = semctl(sem_id, MUTEXL, SETVAL, 1);
    if(err < 0){
        perror("errore inizializzazione MUTEXL");
        exit(1);
    }

    err = semctl(sem_id, MUTEX, SETVAL, 1);
    if(err < 0){
        perror("errore inizializzazione MUTEX");
        exit(1);
    }

    
    printf("[%d] Creazione semafori corretta!\n", getpid());

    pid_t pid;

    for(int i=0; i<NUM_SCRITTORI; i++) {
    
        printf("[%d] Creazione processo scrittore #%d\n", getpid(), i);
            
        /* TODO: creazione del processo scrittore tramite primitive della famiglia exec*/

        pid = fork();

        if(pid == 0){
            execl("./scrittore", "scrittore", NULL);
            perror("errore execl scrittore");
            exit(1);
        }else if(pid < 0){
            perror("errore fork scrittore");
            exit(1);
        }

    }
    

    for(int i=0; i<NUM_LETTORI; i++) {

        printf("[%d] Creazione processo lettore #%d\n", getpid(), i);
        
        /* TODO: creazione del processo lettore tramite primitive della famiglia exec */

        pid = fork();

        if(pid == 0){
            execl("./lettore", "lettore", NULL);
            perror("errore execl lettore");
            exit(1);
        }else if(pid < 0){
            perror("errore fork lettore");
            exit(1);
        }

    }

    /* TODO: attendere la ricezione dei messaggi da parte dei lettori e stamparli a video */

    Messaggio m;
    int totale_messaggi = NUM_LETTORI * NUMERO_LETTURE; // 5 lettori * 5 letture = 25 messaggi

    for (int i = 0; i < totale_messaggi; i++) {
        err = msgrcv(queue, &m, sizeof(Messaggio) - sizeof(long), 1, 0);
        if(err < 0){
            perror("errore msgrcv");
            exit(1);
        }

    }
        
    m.carattere_minuscolo = b->char_1;
    m.carattere_maiuscolo = b->char_2;
    
    printf("[%d] In attesa di terminazione dei processi\n", getpid());

    /* TODO: attendere la terminazione dei processi lettori e scrittori */

    int status;

    for(int i=0; i<8; i++){
        wait(&status);
    }

    printf("[%d] Deallocazione risorse\n", getpid());

    /* TODO: deallocazione delle risorse create */

    msgctl(queue, IPC_RMID, NULL);

    shmdt(b);
    shmctl(shm_id, IPC_RMID, NULL);

    semctl(sem_id, 0, IPC_RMID);

    return(0);
}
