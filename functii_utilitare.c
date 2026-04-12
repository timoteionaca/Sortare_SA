#include "functii_utilitare.h"
#include "generare_fisier.h"

void genereazaFisierDinCale(const char* caleCompleta) {
    
    int dimensiune_lista;
    char tip_lista[50]; // poate fi random, sorted, reverse, nearlySorted, flat
    char tip_numere[30]; // poate fi integer...
    
    
    // Extragem doar numele fisierului din cale (ignoram folderele)
    const char *numeFisier = strrchr(caleCompleta, '/');
    if (numeFisier == NULL) {
        numeFisier = caleCompleta;
    } else {
        numeFisier++; // sarim peste '/'
    }

    extrageDetaliiLista(numeFisier,&dimensiune_lista, tip_lista, tip_numere);
    
    // Cream/Deschidem fisierul pentru scriere
    FILE *f = fopen(caleCompleta, "w");
    if (f == NULL) {
        printf("Eroare: Nu am putut crea fisierul la calea: %s\n", caleCompleta);
        return;
    }

    // Scriem numarul de elemente pe prima linie
    fprintf(f, "%d\n", dimensiune_lista);


    if (strcmp(tip_lista, "random") == 0) {
        if (strcmp(tip_numere,"integerMixed")==0)
            genRandomIntegerList(f,dimensiune_lista);
        else if (strcmp(tip_numere,"integerPositive")==0)
                genRandomIntegerPositiveList(f,dimensiune_lista);
        else if (strcmp(tip_numere,"integerNegative")==0)
                genRandomIntegerNegativeList(f,dimensiune_lista);
        else if (strcmp(tip_numere,"doubleMixed")==0)
                genRandomDoubleList(f,dimensiune_lista);
        else if (strcmp(tip_numere,"doublePositive")==0)
                genRandomDoublePositiveList(f,dimensiune_lista);
        else if (strcmp(tip_numere,"doubleNegative")==0)
                genRandomDoubleNegativeList(f,dimensiune_lista);
    }
    else if (strcmp(tip_lista, "reverse") == 0) {
        if (strcmp(tip_numere,"integerMixed")==0)
            genReverseIntegerList(f,dimensiune_lista);
        else if (strcmp(tip_numere,"integerPositive")==0)
            genReverseIntegerPositiveList(f,dimensiune_lista);
        else if (strcmp(tip_numere,"integerNegative")==0)
            genReverseIntegerNegativeList(f,dimensiune_lista);
        else if (strcmp(tip_numere,"doubleMixed")==0)
            genReverseDoubleList(f,dimensiune_lista);
        else if (strcmp(tip_numere,"doublePositive")==0)
            genReverseDoublePositiveList(f,dimensiune_lista);
        else if (strcmp(tip_numere,"doubleNegative")==0)
            genReverseDoubleNegativeList(f,dimensiune_lista);
    }
    else if (strcmp(tip_lista, "flat") == 0) {
        if (strcmp(tip_numere,"integerMixed")==0)
            genFlatIntegerList(f,dimensiune_lista);
        else if (strcmp(tip_numere,"integerPositive")==0)
            genFlatIntegerPositiveList(f,dimensiune_lista);
        else if (strcmp(tip_numere,"integerNegative")==0)
            genFlatIntegerNegativeList(f,dimensiune_lista);
        else if (strcmp(tip_numere,"doubleMixed")==0)
            genFlatDoubleList(f,dimensiune_lista);
        else if (strcmp(tip_numere,"doublePositive")==0)
            genFlatDoublePositiveList(f,dimensiune_lista);
        else if (strcmp(tip_numere,"doubleNegative")==0)
            genFlatDoubleNegativeList(f,dimensiune_lista);
    }
    else if (strcmp(tip_lista, "nearlySorted") == 0) {
        if (strcmp(tip_numere,"integerMixed")==0)
            genNearlySortedIntegerList(f,dimensiune_lista);
        else if (strcmp(tip_numere,"integerPositive")==0)
            genNearlySortedIntegerPositiveList(f,dimensiune_lista);
        else if (strcmp(tip_numere,"integerNegative")==0)
            genNearlySortedIntegerNegativeList(f,dimensiune_lista);
        else if (strcmp(tip_numere,"doubleMixed")==0)
            genNearlySortedDoubleList(f,dimensiune_lista);
        else if (strcmp(tip_numere,"doublePositive")==0)
            genNearlySortedDoublePositiveList(f,dimensiune_lista);
        else if (strcmp(tip_numere,"doubleNegative")==0)
            genNearlySortedDoubleNegativeList(f,dimensiune_lista);
    }
    else if (strcmp(tip_lista, "sorted") == 0) {
        if (strcmp(tip_numere,"integerMixed")==0)
            genSortedIntegerList(f,dimensiune_lista);
        else if (strcmp(tip_numere,"integerPositive")==0)
            genSortedIntegerPositiveList(f,dimensiune_lista);
        else if (strcmp(tip_numere,"integerNegative")==0)
            genSortedIntegerNegativeList(f,dimensiune_lista);
        else if (strcmp(tip_numere,"doubleMixed")==0)
            genSortedDoubleList(f,dimensiune_lista);
        else if (strcmp(tip_numere,"doublePositive")==0)
            genSortedDoublePositiveList(f,dimensiune_lista);
        else if (strcmp(tip_numere,"doubleNegative")==0)
            genSortedDoubleNegativeList(f,dimensiune_lista);
    }

    fclose(f);
    printf("Fisier generat cu succes: %s (%d elemente, tip %s)\n", numeFisier, dimensiune_lista, tip_lista);
}

void extrageDetaliiLista(char* linie, int* dimensiune, char* tip_lista, char* tip_numere) {
    // sscanf va folosi:
    // %d pentru intreg
    // %[^_] pentru a citi tot pana la urmatorul underscore
    // %[^.] pentru a citi pana la punctul extensiei .txt

    if (sscanf(linie, "%d_%[^_]_%[^.]", dimensiune, tip_lista, tip_numere) == 3) {
        // Succes
    } else {
        printf("Eroare: Formatul liniei '%s' nu este valid.\n", linie);
    }
}

int* citireDinFisier(char *cale, int *n) {
    FILE *fin = fopen(cale, "r");

    if (fin == NULL) {
        printf("Fisierul nu exista. Se genereaza acum: %s\n", cale);
        genereazaFisierDinCale(cale);
        // IMPORTANT: Trebuie sa deschidem fisierul dupa ce a fost generat!
        fin = fopen(cale, "r");
        if (fin == NULL) return NULL;
    }

    if (fscanf(fin, "%d", n) != 1) {
        printf("Eroare la citirea lui N din %s\n", cale);
        fclose(fin);
        return NULL;
    }

    int *arr = (int*)malloc((*n) * sizeof(int));
    if (arr == NULL) { fclose(fin); return NULL; }

    for (int i = 0; i < *n; i++) {
        if (fscanf(fin, "%d", &arr[i]) != 1) break;
    }

    fclose(fin);
    return arr;
}

void afisareTimp(const char* nume_fisier_timpi, char numeLista[], char numeAlgoritm[], double timpExecutie) {
    FILE *test = fopen(nume_fisier_timpi, "r");
    int exista = (test != NULL);
    if (exista) fclose(test);

    FILE *fout = fopen(nume_fisier_timpi, "a");
    if (fout == NULL) {
        printf("Eroare la deschiderea fisierului CSV!\n");
        return;
    }

    //Dacă e fișier nou, scriem capul de tabel
    if (!exista) {
        fprintf(fout, "Dimensiune_lista,Tip_lista,Algoritm,Timp (ms)\n");
    }

    int dimensiune_lista;
    char tip_lista[50];
    char tip_numere[50];

    extrageDetaliiLista(numeLista,&dimensiune_lista, tip_lista, tip_numere);

    fprintf(fout, "%d,%s,%s,%s,%.6f\n", dimensiune_lista, tip_lista,tip_numere, numeAlgoritm, timpExecutie);
    fclose(fout);
}

