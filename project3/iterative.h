// iterative.h
// COMP 205 - Project_3 (Recursion Lab)
// aynı problemlerin döngü (loop) ile çözülen iterative prototipleri

#ifndef ITERATIVE_H
#define ITERATIVE_H

// döngü ile n! hesaplar, n < 0 ise hata basar
unsigned long long factorialIter(int n);

// unsigned long long tipinin kaçıncı faktöriyelde taştığını bulur
int findFactorialOverflow(void);

// döngü ile n. Fibonacci sayısını bulur (calls sayacını 1 arttırır)
long long fibIter(int n, long *calls);

// sadece toplama ve döngü ile a * b
long long multiplyIter(long long a, long long b);

// döngü ile hızlı üs alma (binary exponentiation)
long long powerIter(long long x, int n);

// döngülü Öklid EBOB algoritması
int gcdIter(int a, int b);

// sıralı dizide döngü ile ikili arama
int binarySearchIter(const int a[], int lo, int hi, int key);

// döngü ile stringi yerinde ters çevirir
void reverseIter(char s[], int lo, int hi);

// döngü ile Hanoi kuleleri hamlelerini basar (3 çubuk dizisi kullanarak)
void hanoiIter(int n, char from, char to, char via);

#endif
