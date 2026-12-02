#include "app_state.h"

const char *ime_stanja(stanje_sistema stanje)
{
  switch (stanje)
  {
  case STANJE_IDLE:
    return "STANJE_IDLE";
  
  case STANJE_RUNNING:
     return "STANJE_RUNNING";
  
  case STANJE_WARNING:
       return "STANJE_WARNING";
    
  case STANJE_FAULT:
       return "STANJE_FAULT";
    
  default:
     return "Nedefinisano stanje";
    
  }

}
const char *ime_dogadjaja(dogadaj_sistema dogadjaj)
{
  switch (dogadjaj)
  {
  case DOGADJAJ_START:
    return "DOGADJAJ_START";
  
  case DOGADJAJ_GRESKA_SENZORA:
     return "DOGADJAJ_GRESKA_SENZORA";
  
  case DOGADJAJ_MERENJE:
       return "DOGADJAJ_MERENJE";
    
  case DOGADJAJ_RESET:
       return "DOGADJAJ_RESET";
    
  default:
     return "Nedefinisano stanje";
    
  }

}
void machine_stepSteps(fsm_t *fsm, dogadaj_sistema dogadjaj,float temperatura) // za sad samo kao primer temp, posle prava
{
  switch (fsm->stanje)
  {
  case STANJE_IDLE:
  fsm->brojac_gresaka = 0;
  switch(dogadjaj)
  {
   case DOGADJAJ_START:
   fsm->stanje = STANJE_RUNNING;
   break;
   case DOGADJAJ_RESET:
   fsm->stanje = STANJE_IDLE;
   break;
   default:
   break;
  }  
  break;
  case STANJE_RUNNING:
  switch (dogadjaj)
  {
  case DOGADJAJ_MERENJE:
    fsm->brojac_gresaka =0;
    if(temperatura>=TEMP_WARNING_ON)
    {
     fsm->stanje = STANJE_WARNING;
    }
    else
    {
        fsm->stanje = STANJE_RUNNING;
    }
    break;
    case DOGADJAJ_GRESKA_SENZORA:
        
        fsm->brojac_gresaka++;
        if(fsm->brojac_gresaka>=3)
        {
            fsm->stanje = STANJE_FAULT;
        }
    break;
    case DOGADJAJ_RESET:
    {
      fsm->stanje = STANJE_IDLE;
      fsm->brojac_gresaka = 0;
    }
    break;
  default:
    break;
  }
     break;

  case STANJE_WARNING:
  switch (dogadjaj)
  {
   case DOGADJAJ_MERENJE:
   fsm->brojac_gresaka = 0;
   if(temperatura<=TEMP_WARNING_OFF)
   {
    fsm->stanje=STANJE_RUNNING;
   }
   else
   {
    fsm->stanje=STANJE_WARNING;
   }
   break;
   case DOGADJAJ_GRESKA_SENZORA:
        fsm->brojac_gresaka++;
        if(fsm->brojac_gresaka>=3)
        {
            fsm->stanje = STANJE_FAULT;
        }
   break;
   case DOGADJAJ_RESET:
       fsm->stanje = STANJE_IDLE;
       fsm->brojac_gresaka = 0;
    break;
   default:
     break;
    }
    break;
  case STANJE_FAULT:
  switch (dogadjaj)
  {
  case DOGADJAJ_RESET:
    fsm->stanje = STANJE_IDLE;
    fsm->brojac_gresaka =0;
    break;
  default:
    break;
  }
  break;

 default:
    break;
  }
}