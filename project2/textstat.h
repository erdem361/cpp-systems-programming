// textstat.h
// COMP 205 - Project_2 (Command-Line Text Analysis Tool)
// sabitler ve fonksiyon prototipleri, tanımlar textstat.cpp de

#ifndef TEXTSTAT_H
#define TEXTSTAT_H

#include <cstdio>

#define MAX_LINE      1024   // fgets ile okunan bir satırın max boyu
#define MAX_WORDS     1000   // en fazla 1000 farklı kelime
#define MAX_WORD_LEN  32     // kelime başına 31 karakter + '\0'
#define MAX_TOP       50     // -t için üst sınır
#define ALPHABET      26     // a-z
#define HIST_WIDTH    50     // histogramdaki en uzun çubuk

// ---- string yardımcıları ----

// harfi küçük harfe çevirir (kendi to_lower umuz)
char to_lower(char c);

// is it letter (a-z / A-Z)
bool isLetter(char c);

// is it space char.  -> -c de kelime ayırmak için
bool isSpaceChar(char c);

// src yi küçük harfe çevirip dest e kopyalar, destSize ı aşmaz
void toLowerString(char *dest, const char *src, int destSize);

// büyük/küçük harf farketmeden karşılaştırır, strcmp gibi döner
int compareIgnoreCase(const char *a, const char *b);

// src yer varsa dest in sonuna eklenir (güvenli strcat)
bool appendSafe(char *dest, int destSize, const char *src);

// ---- kelime tablosu ----

// kelime tabloda var mı, varsa index yoksa -1
int findWord(char words[][MAX_WORD_LEN], int numWords, const char *word);

// kelimeyi ekler ya da sayısını arttırır. tablo doluysa false
bool addWord(char words[][MAX_WORD_LEN], int counts[], int *numWords, const char *word);

// frekansa göre büyükten küçüğe sıralar (insertion sort)
void sortByFrequency(char words[][MAX_WORD_LEN], int counts[], int n);

// ---- seçenekler ----

void printUsage(const char *prog);                                    // kullanım mesajı
void countStats(FILE *fp);                                            // -c
void findLines(FILE *fp, const char *word);                           // -f
void topWords(FILE *fp, int n);                                       // -t
void replaceWord(FILE *fp, const char *oldWord, const char *newWord); // -r
void letterHistogram(FILE *fp);                                       // -h

#endif
