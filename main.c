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
    char linie[256];
    int alegereSortare;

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

    // Citim linie cu linie numele fisierelor de test
    while (fgets(linie, sizeof(linie), fConfig)) {
        linie[strcspn(linie, "\r\n")] = 0; // Elimină Enter-ul de la final
        char numeAlgoritm[30]="";

        char cale[50]="liste/";
        strcat(cale,linie);
        //genereazaFisierDinCale(cale);

        int n_din_nume = 0;
        char tip_din_nume[50];
        extrageInformatiiFisier(cale, &n_din_nume, tip_din_nume);

        // 2. VERIFICĂM condiția de SKIP înainte de orice citire
        if (n_din_nume > 10000 && (alegereSortare >= 1 && alegereSortare <= 3)) {
            printf("Sarit peste %s (n=%d e prea mare pentru O(n^2))\n", linie, n_din_nume);
            continue; // Trece direct la următoarea linie din config
        }

        int n = 0;
        int *arr = citireDinFisier(cale, &n);
        if (arr == NULL) continue;

        if (n < 100) {
            free(arr);

            int repetari = 1000; // Setează numărul de repetiții pentru liste mici
            double timpTotal = 0;

            printf("Rulăm %d repetiții pentru lista mica: %s\n", repetari, linie);

            for (int r = 0; r < repetari; r++) {
                // Suprascrie fișierul de fiecare dată pentru date noi
                genereazaFisierDinCale(cale);


                int n_local;
                int *arr_rep = citireDinFisier(cale, &n_local);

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

            // Verificare prag pentru algoritmi lenti
            if (n > 10000 && (alegereSortare >= 1 && alegereSortare <= 3)) {
                printf("Sarit peste %s (n prea mare pentru O(n^2))\n", linie);
                free(arr);
                continue;
            }

            printf("Sortez %s (%d elemente)...\n", linie, n);
            double start = get_time_ms();
            switch (alegereSortare) {
                case 1: {
                    strcpy(numeAlgoritm, "BubbleSort");
                    bubbleSort(arr, n);
                    break;
                }
                case 2: {
                    strcpy(numeAlgoritm, "InsertionSort");
                    insertionSort(arr, n);
                    break;
                }
                case 3: {
                    strcpy(numeAlgoritm, "SelectionSort");
                    selectionSort(arr, n);
                    break;
                }
                case 4: {
                    strcpy(numeAlgoritm, "QuickSort");
                    quickSort(arr, 0, n - 1);
                    break;
                }
                case 5: {
                    strcpy(numeAlgoritm, "MergeSort");
                    mergeSort(arr, 0, n-1);
                    break;
                }
                case 6: {
                    strcpy(numeAlgoritm, "HeapSort");
                    heapSort(arr,n);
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