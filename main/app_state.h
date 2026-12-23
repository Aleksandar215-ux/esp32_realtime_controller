#ifndef APP_STATE_H
#define APP_STATE_H
#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"
#include <stdbool.h>
#define TEMP_WARNING_ON 27 //stepen 31
#define TEMP_WARNING_OFF 25 //stepen 29
#define EVENT_RUNNING (1u<<0)
#define EVENT_WARNING (1u<<1)
#define EVENT_FAULT   (1u<<2)
#define EVENT_BLINK    (1u<<3)


typedef enum{
    STANJE_IDLE,
    STANJE_RUNNING,
    STANJE_WARNING,
    STANJE_FAULT,
} stanje_sistema;

typedef enum{
    DOGADJAJ_START,
    DOGADJAJ_MERENJE,
    DOGADJAJ_GRESKA_SENZORA,
    DOGADJAJ_RESET,

} dogadaj_sistema;

typedef struct 
{
 stanje_sistema stanje;
 int brojac_gresaka;
} fsm_t;
typedef struct 
{
 dogadaj_sistema dogadjaj;
 float temperatura;
} poruka_sistema_t;
typedef struct 
{
 float temperatura;
 stanje_sistema stanje;
 dogadaj_sistema dogadjaj;
 int brojac_gresaka;
 bool ima_merenje;

} status_sistema_t;


void machine_stepSteps(fsm_t *fsm, dogadaj_sistema dogadjaj,float temperatura);
const char *ime_stanja(stanje_sistema stanje);
const char *ime_dogadjaja(dogadaj_sistema dogadjaj);
#endif