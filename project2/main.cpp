// main.cpp
// COMP 205 - Project_2 (textstat)
// argc / argv kontrolü burda, işin kendisi textstat.cpp de

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "textstat.h"

/*
 * main
 * ne yapar: argümanları kontrol eder, yanlışsa usage yazıp 1 ile çıkar.
 *           dogruysa dosyayı açıp seçeneğe göre fonksiyonu çağırır
 * parametre: argc - argüman sayısı, argv - argümanlar
 *            (argv[1] = dosya, argv[2] = seçenek, argv[3..] = seçeneğin değerleri)
 * return   : başarılıysa 0, hata varsa 1
 */
int main(int argc, char *argv[])
{
    const char *opt;
    FILE *fp;
    int n = 0;
    bool valid = false;

    // en az dosya + seçenek lazım, seçenek '-' ile başlamalı
    if (argc < 3 || strncmp(argv[2], "-", 1) != 0) {
        printUsage(argv[0]);
        return 1;
    }
    opt = argv[2];

    if (strcmp(opt, "-c") == 0 && argc == 3) {
        valid = true;
    } else if (strcmp(opt, "-h") == 0 && argc == 3) {
        valid = true;
    } else if (strcmp(opt, "-t") == 0 && argc == 4) {
        // Strip leading zeros and bound the conversion before calling atoi.
        const char *digits = argv[3];
        while (*digits == '0') digits++;
        if (strlen(digits) > 2 || strspn(digits, "0123456789") != strlen(digits)) {
            printUsage(argv[0]);
            return 1;
        }
        n = atoi(digits);
        if (n < 1 || n > MAX_TOP) {
            fprintf(stderr, "Error: N must be between 1 and %d.\n", MAX_TOP);
            printUsage(argv[0]);
            return 1;
        }
        valid = true;
    } else if (strcmp(opt, "-f") == 0 && argc == 4) {
        valid = strlen(argv[3]) > 0 && strlen(argv[3]) < MAX_WORD_LEN;
        if (!valid) {
            fprintf(stderr, "Error: word must be 1-%d characters.\n", MAX_WORD_LEN - 1);
        }
    } else if (strcmp(opt, "-r") == 0 && argc == 5) {
        valid = strlen(argv[3]) > 0 && strlen(argv[3]) < MAX_WORD_LEN &&
                strlen(argv[4]) < MAX_WORD_LEN;
        if (!valid) {
            fprintf(stderr, "Error: words must be at most %d characters.\n", MAX_WORD_LEN - 1);
        }
    }

    if (!valid) {
        printUsage(argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: cannot open file '%s'.\n", argv[1]);
        return 1;
    }

    switch (opt[1]) {                       // "-c" -> 'c'
    case 'c':
        countStats(fp);
        break;
    case 'f':
        findLines(fp, argv[3]);
        break;
    case 't':
        topWords(fp, n);
        break;
    case 'r':
        replaceWord(fp, argv[3], argv[4]);
        break;
    case 'h':
        letterHistogram(fp);
        break;
    }

    fclose(fp);
    return 0;
}
