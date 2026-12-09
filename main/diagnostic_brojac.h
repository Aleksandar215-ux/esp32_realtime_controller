#ifndef DIAGNOSTIC_BROJAC_H
#define DIAGNOSTIC_BROJAC_H
#include <stdbool.h>
#include <stdint.h>

typedef struct
{
    uint32_t broj_merenja;
    uint32_t broj_gresaka_senzora;
    uint32_t broj_gresaka_komunikacije;
    uint32_t broj_prelaza_stanja;
    uint32_t broj_warning;
    uint32_t broj_fault;

} diagnostics_t;
typedef enum
{
    DIAG_BROJ_MERENJA,
    DIAG_BROJ_GRESAKA_SENZORA,
    DIAG_BROJ_GRESAKA_KOMUNIKACIJE,
    DIAG_BROJ_PRELAZA_STANJA,
    DIAG_BROJ_WARNING,
    DIAG_BROJ_FAULT,
} DIAG_BROJAC;
bool diagnostic_init(void); 
bool brojac_uvecavanje(DIAG_BROJAC brojac); 
bool diagnostic_snimak(diagnostics_t *kopija);
#endif