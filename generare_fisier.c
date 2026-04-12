#include "generare_fisier.h"

// Funcție pentru a genera un număr întreg pe 32 de biți (aprox. 2 miliarde)
int rand32() {
    return (rand() << 15) ^ rand();
}


long long random_in_range(long long min, long long max) {
    unsigned long long range = (unsigned long long)(max - min) + 1;
    // Folosim rand32() pentru a avea destule variante
    return min + (rand32() % range);
}

void genRandomIntegerPositiveList(FILE *f, int nrElemente) {
    for (int i=1;i<=nrElemente;i++) {

        long long nr = random_in_range(0, 2000000000LL);

        fprintf(f, "%lld ", nr);
    }
}

void genRandomIntegerNegativeList(FILE *f, int nrElemente) {
    for (int i=1;i<=nrElemente;i++) {

        long long nr = random_in_range(-2000000000LL, -1);

        fprintf(f, "%lld ", nr);
    }
}

void genRandomIntegerList(FILE *f, int nrElemente) {
    for (int i=1;i<=nrElemente;i++) {

        long long nr = random_in_range(-2000000000LL, 2000000000LL);

        fprintf(f, "%lld ", nr);
    }
}

void genRandomDoublePositiveList(FILE *f, int nrElemente) {
    double d_min = 0.0;
    double d_max = 2000000000.0; // Aliniat cu integerPositive
    for (int i=1; i<=nrElemente; i++) {
        double nr = d_min + ((double)rand() / RAND_MAX) * (d_max - d_min);
        fprintf(f, "%g ", nr);
    }
}

void genRandomDoubleNegativeList(FILE *f, int nrElemente) {
    double d_min = -2000000000.0; // Aliniat cu integerNegative
    double d_max = -1.0;
    for (int i=1; i<=nrElemente; i++) {
        double nr = d_min + ((double)rand() / RAND_MAX) * (d_max - d_min);
        fprintf(f, "%g ", nr);
    }
}

void genRandomDoubleList(FILE *f, int nrElemente) {
    double d_min = -2000000000.0; // Aliniat cu integerMixed
    double d_max = 2000000000.0;
    for (int i=1; i<=nrElemente; i++) {
        double nr = d_min + ((double)rand() / RAND_MAX) * (d_max - d_min);
        fprintf(f, "%g ", nr);
    }
}

void genSortedIntegerPositiveList(FILE *f, int nrElemente) {
    for (int i = 0; i < nrElemente; i++) fprintf(f, "%d ", i);
}

void genSortedIntegerNegativeList(FILE *f, int nrElemente) {
    for (int i = 0; i < nrElemente; i++) fprintf(f, "%d ", -nrElemente + i);
}

void genSortedIntegerList(FILE *f, int nrElemente) {
    int start = -(nrElemente / 2);
    for (int i = 0; i < nrElemente; i++) fprintf(f, "%d ", start + i);
}

void genSortedDoublePositiveList(FILE *f, int nrElemente) {
    for (int i = 0; i < nrElemente; i++) fprintf(f, "%g ", (double)i + 0.5);
}

void genSortedDoubleNegativeList(FILE *f, int nrElemente) {
    for (int i = 0; i < nrElemente; i++) fprintf(f, "%g ", (double)(-nrElemente + i) - 0.5);
}

void genSortedDoubleList(FILE *f, int nrElemente) {
    double start = -(double)nrElemente / 2.0;
    for (int i = 0; i < nrElemente; i++) fprintf(f, "%g ", start + (double)i);
}

void genReverseIntegerPositiveList(FILE *f, int nrElemente) {
    for (int i = 0; i < nrElemente; i++) fprintf(f, "%d ", nrElemente - i);
}

void genReverseIntegerNegativeList(FILE *f, int nrElemente) {
    for (int i = 0; i < nrElemente; i++) fprintf(f, "%d ", -i - 1);
}

void genReverseIntegerList(FILE *f, int nrElemente) {
    int start = nrElemente / 2;
    for (int i = 0; i < nrElemente; i++) fprintf(f, "%d ", start - i);
}

void genReverseDoublePositiveList(FILE *f, int nrElemente) {
    for (int i = 0; i < nrElemente; i++) fprintf(f, "%g ", (double)(nrElemente - i) + 0.5);
}

void genReverseDoubleNegativeList(FILE *f, int nrElemente) {
    for (int i = 0; i < nrElemente; i++) fprintf(f, "%g ", (double)(-i) - 0.1);
}

void genReverseDoubleList(FILE *f, int nrElemente) {
    double start = (double)nrElemente / 2.0;
    for (int i = 0; i < nrElemente; i++) fprintf(f, "%g ", start - (double)i);
}

void genFlatIntegerPositiveList(FILE *f, int nrElemente) {
    for (int i = 0; i < nrElemente; i++) fprintf(f, "42 ");
}

void genFlatIntegerNegativeList(FILE *f, int nrElemente) {
    for (int i = 0; i < nrElemente; i++) fprintf(f, "-42 ");
}

void genFlatIntegerList(FILE *f, int nrElemente) {
    for (int i = 0; i < nrElemente; i++) fprintf(f, "0 ");
}

void genFlatDoublePositiveList(FILE *f, int nrElemente) {
    for (int i = 0; i < nrElemente; i++) fprintf(f, "42.42 ");
}

void genFlatDoubleNegativeList(FILE *f, int nrElemente) {
    for (int i = 0; i < nrElemente; i++) fprintf(f, "-42.42 ");
}

void genFlatDoubleList(FILE *f, int nrElemente) {
    for (int i = 0; i < nrElemente; i++) fprintf(f, "0.0 ");
}

// Utilizăm random_in_range definit de tine pentru valorile "greșite"

void genNearlySortedIntegerPositiveList(FILE *f, int nrElemente) {
    for (int i = 0; i < nrElemente; i++) {
        if (rand() % 100 < 95) fprintf(f, "%d ", i);
        else fprintf(f, "%lld ", random_in_range(0, 2000000000LL));
    }
}

void genNearlySortedIntegerNegativeList(FILE *f, int nrElemente) {
    for (int i = 0; i < nrElemente; i++) {
        if (rand() % 100 < 95) fprintf(f, "%d ", -nrElemente + i);
        else fprintf(f, "%lld ", random_in_range(-2000000000LL, -1));
    }
}

void genNearlySortedIntegerList(FILE *f, int nrElemente) {
    int start = -(nrElemente / 2);
    for (int i = 0; i < nrElemente; i++) {
        if (rand() % 100 < 95) fprintf(f, "%d ", start + i);
        else fprintf(f, "%lld ", random_in_range(-2000000000LL, 2000000000LL));
    }
}

void genNearlySortedDoublePositiveList(FILE *f, int nrElemente) {
    for (int i = 0; i < nrElemente; i++) {
        if (rand() % 100 < 95) fprintf(f, "%g ", (double)i + 0.5);
        else fprintf(f, "%g ", ((double)rand() / RAND_MAX) * 100000.0);
    }
}

void genNearlySortedDoubleNegativeList(FILE *f, int nrElemente) {
    for (int i = 0; i < nrElemente; i++) {
        if (rand() % 100 < 95) fprintf(f, "%g ", (double)(-nrElemente + i) - 0.5);
        else fprintf(f, "%g ", -0.1 - ((double)rand() / RAND_MAX) * 100000.0);
    }
}

void genNearlySortedDoubleList(FILE *f, int nrElemente) {
    double start = -(double)nrElemente / 2.0;
    for (int i = 0; i < nrElemente; i++) {
        if (rand() % 100 < 95) fprintf(f, "%g ", start + (double)i);
        else fprintf(f, "%g ", -100000.0 + ((double)rand() / RAND_MAX) * 200000.0);
    }
}

