#include <stdio.h>
#include <stdlib.h>
#include <io.h>
#include <string.h>
#include <time.h>

void extrageInformatiiFisier(const char* numeFisier, int *nrElemente, char tipLista[]);
int* citireDinFisier(char *cale, int *n);
void afisareTimp(const char* nume_fisier_timpi, char numeLista[], char numeAlgoritm[], double timpExecutie);
void genereazaFisierDinCale(const char* caleCompleta);