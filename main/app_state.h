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

}dogadaj_sistema;

#endif