#ifndef _BUFFER_H_
#define _BUFFER_H_

#include "semafori.h"

#define NUM_LETTORI 5
#define NUM_SCRITTORI 3
#define NUMERO_LETTURE 5
#define NUMERO_SCRITTURE 5

/* TODO: definire le macro necessarie per la sincronizzazione e lo scambio di messaggi su coda */

#define SYNCH 0
#define MUTEXS 1
#define MUTEXL 2
#define MUTEX 3


typedef struct {
    /* TODO: definire i campi del buffer condiviso e le varibili di sincronizzazione */
    char car_minuscolo;
    char car_maiuscolo;
    int num_lettori;
    int num_scrittori;

} buffer;

typedef struct {
    /* TODO: definire i campi dei messaggi scambiati tra lettori e master */
    long mtype;
    char carattere_minuscolo;
    char carattere_maiuscolo;

} Messaggio;

void leggi_buffer(buffer * b, int sem_id, char *val_1, char *val_2, int queue);
void scrivi_buffer(buffer *b, int sem_id, char val_1, char val_2);

#endif
