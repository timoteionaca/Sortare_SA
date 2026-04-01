#include "functii_utilitare.h"

void genereazaFisierDinCale(const char* caleCompleta) {
    int nrElemente = 0;
    char tipLista[50];
    char nrLista[20]; // pentru partea cu "l1"

    // 1. Extragem doar numele fisierului din cale (ignoram folderele)
    const char *numeFisier = strrchr(caleCompleta, '/');
    if (numeFisier == NULL) {
        numeFisier = caleCompleta;
    } else {
        numeFisier++; // sarim peste '/'
    }

    // 2. Parsam numele: l1_100_random.txt
    if (sscanf(numeFisier, "%[^_]_%d_%[^.]", nrLista, &nrElemente, tipLista) < 3) {
        printf("Eroare: Numele fisierului %s nu respecta formatul lX_NR_TIP.ext\n", numeFisier);
        return;
    }

    // 3. Cream/Deschidem fisierul pentru scriere
    FILE *f = fopen(caleCompleta, "w");
    if (f == NULL) {
        printf("Eroare: Nu am putut crea fisierul la calea: %s\n", caleCompleta);
        return;
    }

    // 4. Scriem numarul de elemente pe prima linie
    fprintf(f, "%d\n", nrElemente);


    for (int i = 0; i < nrElemente; i++) {
        if (strcmp(tipLista, "random") == 0) {
            // Folosim un interval mai mare pentru a evita duplicatele excesive pe liste mari
            fprintf(f, "%d ", rand() % (nrElemente > 10000 ? nrElemente * 2 : 10000));
        }
        else if (strcmp(tipLista, "reverse") == 0) {
            fprintf(f, "%d ", nrElemente - i);
        }
        else if (strcmp(tipLista, "flat") == 0) {
            fprintf(f, "%d ", 42); // Orice numar constant
        }
        else if (strcmp(tipLista, "nearlySorted") == 0) {
            // 95% sanse sa fie corect (i), 5% sanse sa fie random
            // Pe liste gigant, 10% eroare (cat aveai tu) inseamna TOTUSI milioane de elemente amestecate
            if (rand() % 100 < 95)
                fprintf(f, "%d ", i);
            else
                fprintf(f, "%d ", rand() % nrElemente);
        }
        else if (strcmp(tipLista, "sorted") == 0) {
            fprintf(f, "%d ", i);
        }
    }

    fclose(f);
    printf("Fisier generat cu succes: %s (%d elemente, tip %s)\n", numeFisier, nrElemente, tipLista);
}

void extrageInformatiiFisier(const char* cale, int *nrElemente, char tipLista[]) {
    // Presupunem formatul: l1_100_random.in
    // %*[^_] -> ignoră tot până la primul underscore (l1)
    // _%d    -> citește numărul după underscore (100)
    // _%[^.] -> citește tot după al doilea underscore până la punct (random)
    const char *numeFisier = strrchr(cale, '/');
    // Dacă nu există '/', înseamnă că am primit doar numele fișierului
    if (numeFisier == NULL) {
        numeFisier = cale;
    } else {
        numeFisier++; // Trecem peste caracterul '/'
    }
    printf("%s",numeFisier);
    if (sscanf(numeFisier, "%*[^_]_%d_%[^.]", nrElemente, tipLista) == 2) {
        //printf("Detectat: %d elemente, Tip: %s\n", *nrElemente, tipLista);
    } else {
        printf("Eroare: Formatul numelui de fisier este invalid.\n");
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
    printf("%s",numeAlgoritm);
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
        fprintf(fout, "Numar_lista,Dimensiune_lista,Tip_lista,Algoritm,Timp (ms)\n");
    }

    char nrlista[20];
    int nrElemente;
    char tipLista[50];

    if (sscanf(numeLista, "%[^_]_%d_%[^.]",nrlista, &nrElemente, tipLista) == 3) {
        printf("Detectat: %d elemente, Tip: %s\n", nrElemente, tipLista);
    } else {
        printf("Eroare: Formatul numelui de fisier este invalid.\n");
    }

    fprintf(fout, "%s,%d,%s,%s,%.6f\n", nrlista, nrElemente, tipLista, numeAlgoritm, timpExecutie);
    fclose(fout);
}

