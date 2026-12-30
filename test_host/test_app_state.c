#include "unity.h"
#include "app_state.h"

void setUp(void) {} // Unity traži ove dve funkcije, makar prazne
void tearDown(void) {}
fsm_t prelaz_stanja(stanje_sistema pocetno)
{
    fsm_t fsm;
    fsm.stanje = pocetno;
    fsm.brojac_gresaka = 0;
    return fsm;
}

void test_running(void)
{
  // stanje_RUNNING
    fsm_t fsm;
    fsm = prelaz_stanja(STANJE_RUNNING);
    machine_stepSteps(&fsm, DOGADJAJ_START, 25);
    TEST_ASSERT_EQUAL(STANJE_RUNNING, fsm.stanje);
    TEST_ASSERT_EQUAL(0, fsm.brojac_gresaka);
    machine_stepSteps(&fsm, DOGADJAJ_MERENJE, 25);
    TEST_ASSERT_EQUAL(STANJE_RUNNING, fsm.stanje);
    TEST_ASSERT_EQUAL(0, fsm.brojac_gresaka);
    machine_stepSteps(&fsm, DOGADJAJ_MERENJE, 31);
    TEST_ASSERT_EQUAL(STANJE_WARNING, fsm.stanje);
    TEST_ASSERT_EQUAL(0, fsm.brojac_gresaka);
    fsm = prelaz_stanja(STANJE_RUNNING);
    machine_stepSteps(&fsm, DOGADJAJ_GRESKA_SENZORA, 0);
    TEST_ASSERT_EQUAL(STANJE_RUNNING, fsm.stanje);
    TEST_ASSERT_EQUAL(1, fsm.brojac_gresaka);
    machine_stepSteps(&fsm, DOGADJAJ_GRESKA_SENZORA, 0);
    TEST_ASSERT_EQUAL(STANJE_RUNNING, fsm.stanje);
    TEST_ASSERT_EQUAL(2, fsm.brojac_gresaka);
    machine_stepSteps(&fsm, DOGADJAJ_GRESKA_SENZORA, 0);
    TEST_ASSERT_EQUAL(STANJE_FAULT, fsm.stanje);
    TEST_ASSERT_EQUAL(3, fsm.brojac_gresaka);
    fsm = prelaz_stanja(STANJE_RUNNING);
    machine_stepSteps(&fsm, DOGADJAJ_RESET, 0);
    TEST_ASSERT_EQUAL(STANJE_IDLE, fsm.stanje);
    TEST_ASSERT_EQUAL(0, fsm.brojac_gresaka);
}
void test_warning(void)
{   
    // stanje_WARNING
    fsm_t fsm;
    //Dogadjaj start
    fsm = prelaz_stanja(STANJE_WARNING);
    machine_stepSteps(&fsm, DOGADJAJ_START, 30);
    TEST_ASSERT_EQUAL(STANJE_WARNING, fsm.stanje);
    TEST_ASSERT_EQUAL(0, fsm.brojac_gresaka);
    // Dogadjaj_merenje
    fsm = prelaz_stanja(STANJE_WARNING);
    machine_stepSteps(&fsm, DOGADJAJ_MERENJE, 30);
    TEST_ASSERT_EQUAL(STANJE_WARNING, fsm.stanje);
    TEST_ASSERT_EQUAL(0, fsm.brojac_gresaka);
    fsm = prelaz_stanja(STANJE_WARNING);
    machine_stepSteps(&fsm, DOGADJAJ_MERENJE, 29);
    TEST_ASSERT_EQUAL(STANJE_RUNNING, fsm.stanje);
    TEST_ASSERT_EQUAL(0, fsm.brojac_gresaka);
    // Dogadjaj_greska senzora
    fsm = prelaz_stanja(STANJE_WARNING);
    machine_stepSteps(&fsm, DOGADJAJ_GRESKA_SENZORA, 0);
    TEST_ASSERT_EQUAL(STANJE_WARNING, fsm.stanje);
    TEST_ASSERT_EQUAL(1, fsm.brojac_gresaka);
    machine_stepSteps(&fsm, DOGADJAJ_GRESKA_SENZORA, 0);
    TEST_ASSERT_EQUAL(STANJE_WARNING, fsm.stanje);
    TEST_ASSERT_EQUAL(2, fsm.brojac_gresaka);
    machine_stepSteps(&fsm, DOGADJAJ_GRESKA_SENZORA, 0);
    TEST_ASSERT_EQUAL(STANJE_FAULT, fsm.stanje);
    TEST_ASSERT_EQUAL(3, fsm.brojac_gresaka);
    //Dogadjaj_reset
    fsm = prelaz_stanja(STANJE_WARNING);
    machine_stepSteps(&fsm, DOGADJAJ_RESET, 0);
    TEST_ASSERT_EQUAL(STANJE_IDLE, fsm.stanje);
    TEST_ASSERT_EQUAL(0, fsm.brojac_gresaka);
}

void test_fault(void)
{   
   //Stanje fault
    fsm_t fsm;
    
    //Dogadjaj Start
    fsm = prelaz_stanja(STANJE_FAULT);
    fsm.brojac_gresaka = 3;
    machine_stepSteps(&fsm,DOGADJAJ_START,0);
    TEST_ASSERT_EQUAL(STANJE_FAULT,fsm.stanje);
    TEST_ASSERT_EQUAL(3,fsm.brojac_gresaka);
    //Dogadjaj greska senzora
    machine_stepSteps(&fsm,DOGADJAJ_GRESKA_SENZORA,0);
    TEST_ASSERT_EQUAL(STANJE_FAULT,fsm.stanje);
    TEST_ASSERT_EQUAL(3,fsm.brojac_gresaka);
    //Dogadjaj merenje
    machine_stepSteps(&fsm,DOGADJAJ_MERENJE,35);
    TEST_ASSERT_EQUAL(STANJE_FAULT,fsm.stanje);
    TEST_ASSERT_EQUAL(3,fsm.brojac_gresaka);
    //Dogadaj Reset
    fsm = prelaz_stanja(STANJE_FAULT);
    machine_stepSteps(&fsm,DOGADJAJ_RESET,0);
    TEST_ASSERT_EQUAL(STANJE_IDLE,fsm.stanje);
    TEST_ASSERT_EQUAL(0,fsm.brojac_gresaka);
}
void test_idle(void)
{
    fsm_t fsm;
    // stanje_IDLE
    fsm = prelaz_stanja(STANJE_IDLE);
    //Dogadjaj Start
    machine_stepSteps(&fsm, DOGADJAJ_START, 25);
    TEST_ASSERT_EQUAL(STANJE_RUNNING, fsm.stanje);
    TEST_ASSERT_EQUAL(0, fsm.brojac_gresaka);
    fsm = prelaz_stanja(STANJE_IDLE);
    //Dogadjaj Reset
    machine_stepSteps(&fsm, DOGADJAJ_RESET, 25);
    TEST_ASSERT_EQUAL(STANJE_IDLE, fsm.stanje);
    TEST_ASSERT_EQUAL(0, fsm.brojac_gresaka);
    //Dogadaj Merenje
    machine_stepSteps(&fsm, DOGADJAJ_MERENJE, 35);
    TEST_ASSERT_EQUAL(STANJE_IDLE, fsm.stanje);
    TEST_ASSERT_EQUAL(0, fsm.brojac_gresaka);
    //Dogadjaj Greska senzora
    machine_stepSteps(&fsm, DOGADJAJ_GRESKA_SENZORA, 35);
    TEST_ASSERT_EQUAL(STANJE_IDLE, fsm.stanje);
    TEST_ASSERT_EQUAL(0, fsm.brojac_gresaka);
}

void test_limits(void)
{
    //Granica running
    fsm_t fsm = prelaz_stanja(STANJE_RUNNING);
    machine_stepSteps(&fsm, DOGADJAJ_MERENJE, 30.9);
    TEST_ASSERT_EQUAL(STANJE_RUNNING, fsm.stanje);
    TEST_ASSERT_EQUAL(0, fsm.brojac_gresaka);
    //Granica warning 
    fsm = prelaz_stanja(STANJE_WARNING);
    machine_stepSteps(&fsm, DOGADJAJ_MERENJE, 29.1);
    TEST_ASSERT_EQUAL(STANJE_WARNING, fsm.stanje);
    TEST_ASSERT_EQUAL(0, fsm.brojac_gresaka);

}

void test_sekvence(void)
{
    //tri vezane greske
    fsm_t fsm = prelaz_stanja(STANJE_RUNNING);
    machine_stepSteps(&fsm, DOGADJAJ_GRESKA_SENZORA, 0);
    TEST_ASSERT_EQUAL(STANJE_RUNNING, fsm.stanje);
    TEST_ASSERT_EQUAL(1, fsm.brojac_gresaka);
    machine_stepSteps(&fsm, DOGADJAJ_GRESKA_SENZORA, 0);
    TEST_ASSERT_EQUAL(STANJE_RUNNING, fsm.stanje);
    TEST_ASSERT_EQUAL(2, fsm.brojac_gresaka);
    machine_stepSteps(&fsm, DOGADJAJ_GRESKA_SENZORA, 0);
    TEST_ASSERT_EQUAL(STANJE_FAULT, fsm.stanje);
    TEST_ASSERT_EQUAL(3, fsm.brojac_gresaka);
    //2 greske, 1 uspesno merenje,2 greske
    fsm = prelaz_stanja(STANJE_RUNNING);
    machine_stepSteps(&fsm, DOGADJAJ_GRESKA_SENZORA, 0);
    TEST_ASSERT_EQUAL(STANJE_RUNNING, fsm.stanje);
    TEST_ASSERT_EQUAL(1, fsm.brojac_gresaka);
    machine_stepSteps(&fsm, DOGADJAJ_GRESKA_SENZORA, 0);
    TEST_ASSERT_EQUAL(STANJE_RUNNING, fsm.stanje);
    TEST_ASSERT_EQUAL(2, fsm.brojac_gresaka);
    machine_stepSteps(&fsm, DOGADJAJ_MERENJE, 0);
    TEST_ASSERT_EQUAL(STANJE_RUNNING, fsm.stanje);
    TEST_ASSERT_EQUAL(0, fsm.brojac_gresaka);
    machine_stepSteps(&fsm, DOGADJAJ_GRESKA_SENZORA, 0);
    TEST_ASSERT_EQUAL(STANJE_RUNNING, fsm.stanje);
    TEST_ASSERT_EQUAL(1, fsm.brojac_gresaka);
    machine_stepSteps(&fsm, DOGADJAJ_GRESKA_SENZORA, 0);
    TEST_ASSERT_EQUAL(STANJE_RUNNING, fsm.stanje);
    TEST_ASSERT_EQUAL(3, fsm.brojac_gresaka);

}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_idle);
    RUN_TEST(test_running);
    RUN_TEST(test_warning);
    RUN_TEST(test_fault);
    RUN_TEST(test_limits); 
    RUN_TEST(test_sekvence);   
    return UNITY_END(); //ako testovi prodju vraca nulu, dok ako padnu vraca vrednost razlicitu od nule
}