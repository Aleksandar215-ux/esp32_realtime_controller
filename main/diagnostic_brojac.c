#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "diagnostic_brojac.h"
#include <stdio.h>

static SemaphoreHandle_t xSemaphore;
static diagnostics_t diagnostic;
bool diagnostic_init(void)
{
   diagnostic.broj_merenja = 0;
   diagnostic.broj_gresaka_senzora = 0;
   diagnostic.broj_gresaka_komunikacije = 0;
   diagnostic.broj_prelaza_stanja = 0;
   diagnostic.broj_warning = 0;
   diagnostic.broj_fault = 0;
   xSemaphore = xSemaphoreCreateMutex();
   if (xSemaphore != NULL)
   {
      printf("Semafor je pravilno kreiran\n");
      return true;
   }
   else
   {
      printf("Semafor nije pravilno kreiran\n");
      return false;
   }
}
bool brojac_uvecavanje(DIAG_BROJAC brojac)
{
    if(xSemaphoreTake(xSemaphore, pdMS_TO_TICKS(100)) != pdTRUE)      //semafor uspeh nema printf jer treba da se sto pre odradi
        return false;
   switch (brojac)
   {
   case DIAG_BROJ_MERENJA:
        diagnostic.broj_merenja ++;
      break;
   case DIAG_BROJ_GRESAKA_SENZORA:
        diagnostic.broj_gresaka_senzora ++;
      break;
   case DIAG_BROJ_GRESAKA_KOMUNIKACIJE:
        diagnostic.broj_gresaka_komunikacije ++;
      break;
   case DIAG_BROJ_PRELAZA_STANJA:
        diagnostic.broj_prelaza_stanja ++;
      break;
   case DIAG_BROJ_WARNING:
        diagnostic.broj_warning ++;
      break;
   case DIAG_BROJ_FAULT:
        diagnostic.broj_fault ++;
      break;
   default:
    xSemaphoreGive( xSemaphore ); 
      return false;
   }
   xSemaphoreGive( xSemaphore ); 
      return true;
}
bool diagnostic_snimak(diagnostics_t *kopija)
{
    if(kopija ==NULL)
       return false;
    if(xSemaphoreTake(xSemaphore, pdMS_TO_TICKS(100)) != pdTRUE)      //semafor uspeh nema printf jer treba da se sto pre odradi
        return false;
   *kopija = diagnostic;
   xSemaphoreGive( xSemaphore ); 
   return true;
}