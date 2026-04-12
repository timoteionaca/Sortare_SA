#include <time.h>

#include "algoritmi_sortare.h"
#include "functii_utilitare.h"


#ifndef TIMER_H
#define TIMER_H

#if defined(_WIN32) || defined(_WIN64)
    #include <windows.h>
#else
    #include <time.h>
    #include <unistd.h>
#endif

// Returns the time in ms, adaptated to the OS
double get_time_ms()
{
#if defined(_WIN32) || defined(_WIN64)
    LARGE_INTEGER count, frequency;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&count);
    return (double)count.QuadPart * 1000.0 / frequency.QuadPart;
#else
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (t.tv_sec * 1000.0) + (t.tv_nsec / 1000000.0);
#endif
}
#endif

int main() {

    srand(time(NULL)); // Initializam seed-ul pentru random
    char numeFisierConfig[] = "liste.txt"; // Fisierul care contine numele fisierelor de test
    int alegereSortare;
    /*
    const char* tipuri[] = {"random", "sorted", "reverse", "flat", "nearlySorted"};
    const char* numere[] = {"integerPositive", "integerNegative", "integerMixed", "doublePositive", "doubleNegative", "doubleMixed"};
    int dimensiuni[] = {10, 50, 100, 500, 1000, 5000, 10000, 50000, 100000, 500000, 1000000,5000000};

    FILE *f = fopen("liste.txt", "w");
    for(int d=0; d<12; d++) {
        for(int t=0; t<5; t++) {
            for(int n=0; n<6; n++) {
                fprintf(f, "%d_%s_%s.txt\n", dimensiuni[d], tipuri[t], numere[n]);
            }
        }
    }
    fclose(f);
    */

    printf("Alege metoda de sortare (1-BubbleSort, 2-InsertionSort, 3-SelectionSort, 4-QuickSort, 5-MergeSort, 6-HeapSort): ");
    scanf("%d", &alegereSortare);

    if (alegereSortare < 1 || alegereSortare > 6) {
        printf("Optiune invalida\n");
        return 0;
    }


    FILE *fConfig = fopen(numeFisierConfig, "r");
    if (fConfig == NULL) {
        printf("Nu s-a gasit fisierul de configurare %s\n", numeFisierConfig);
        return 1;
    }

    // Citim linie cu linie numele fisierelor de test din fisierul liste.txt
    char linie[256];
    while (fgets(linie, sizeof(linie), fConfig)) {
        linie[strcspn(linie, "\r\n")] = 0; // Elimină Enter-ul de la final
        int dimensiune_lista = atoi(linie); // Ia cifrele de la inceput si se opreste la primul '_'

        char numeAlgoritm[30]="";


        char caleCompleta[100]="liste/";
        strcat(caleCompleta,linie);

        if (dimensiune_lista <= 100) {
            // Pentru liste cu dimensiune <=100 vom testa algoritmii pe 500 de liste generate si vom face media
            int repetari = 500;
            double timpTotal = 0;

            printf("Rulăm %d repetiții pentru lista mica: %s\n", repetari, linie);

            for (int r = 0; r < repetari; r++) {
                // Suprascrie fișierul de fiecare dată pentru date noi
                genereazaFisierDinCale(caleCompleta);

                int n_local;
                int *arr_rep = citireDinFisier(caleCompleta, &n_local);

                if (arr_rep != NULL) {
                    double start = get_time_ms();

                    switch (alegereSortare) {
                        case 1: {
                            strcpy(numeAlgoritm, "BubbleSort");
                            bubbleSort(arr_rep, n_local);
                            break;
                        }
                        case 2: {
                            strcpy(numeAlgoritm, "InsertionSort");
                            insertionSort(arr_rep, n_local);
                            break;
                        }
                        case 3: {
                            strcpy(numeAlgoritm, "SelectionSort");
                            selectionSort(arr_rep, n_local);
                            break;
                        }
                        case 4: {
                            strcpy(numeAlgoritm, "QuickSort");
                            quickSort(arr_rep, 0, n_local - 1);
                            break;
                        }
                        case 5: {
                            strcpy(numeAlgoritm, "MergeSort");
                            mergeSort(arr_rep, 0, n_local-1);
                            break;
                        }
                        case 6: {
                            strcpy(numeAlgoritm, "HeapSort");
                            heapSort(arr_rep,n_local);
                            break;
                        }
                        default: {
                            printf("Optiune invalida!\n");
                            break;
                        }
                    }
                    double end = get_time_ms();
                    timpTotal += (end - start);
                    free(arr_rep);
                }
            }

            double timpMediu = timpTotal / repetari;
            afisareTimp("timp.csv", linie, numeAlgoritm, timpMediu);

        } else {
            // Pentru liste cu dimensiune >100 elemente, sortam o singura data lista si notam timpul
            int n_local;
            int *arr = citireDinFisier(caleCompleta, &n_local);

            printf("Sortez %s (%d elemente)...\n", linie, n_local);
            double start = get_time_ms();
            switch (alegereSortare) {
                case 1: {
                    strcpy(numeAlgoritm, "BubbleSort");
                    bubbleSort(arr, n_local);
                    break;
                }
                case 2: {
                    strcpy(numeAlgoritm, "InsertionSort");
                    insertionSort(arr, n_local);
                    break;
                }
                case 3: {
                    strcpy(numeAlgoritm, "SelectionSort");
                    selectionSort(arr, n_local);
                    break;
                }
                case 4: {
                    strcpy(numeAlgoritm, "QuickSort");
                    quickSort(arr, 0, n_local - 1);
                    break;
                }
                case 5: {
                    strcpy(numeAlgoritm, "MergeSort");
                    mergeSort(arr, 0, n_local-1);
                    break;
                }
                case 6: {
                    strcpy(numeAlgoritm, "HeapSort");
                    heapSort(arr,n_local);
                    break;
                }
                default: {
                    printf("Optiune invalida!\n");
                    break;
                }
            }

            double stop = get_time_ms();
            double timp = stop - start;

            afisareTimp("timp.csv",linie,numeAlgoritm,timp);
            free(arr);

        }
    }

    fclose(fConfig);
    printf("\nToate testele au fost procesate!\n");

    return 0;
}