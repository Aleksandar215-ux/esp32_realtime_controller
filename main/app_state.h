#ifndef APP_STATE_H
#define APP_STATE_H

#define TEMP_WARNING_ON 31 //stepen
#define TEMP_WARNING_OFF 29 //stepen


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