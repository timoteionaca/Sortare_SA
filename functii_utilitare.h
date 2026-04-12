#include <stdio.h>
#include <stdlib.h>
#include <io.h>
#include <string.h>
#include <time.h>

int* citireDinFisier(char *cale, int *n);
void afisareTimp(const char* nume_fisier_timpi, char numeLista[], char numeAlgoritm[], double timpExecutie);
void genereazaFisierDinCale(const char* caleCompleta);
void extrageDetaliiLista(char* linie, int* dimensiune, char* tip_lista, char* tip_numere);