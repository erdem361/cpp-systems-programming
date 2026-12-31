// recursion.cpp
// COMP 205 - Project_3 (Recursion Lab)
// recursion.h deki özyinelemeli fonksiyonların tanımları

#include <cstdio>
#include "recursion.h"

/*
 * factorialRec
 * ne yapar: n! değerini recursive hesaplar (n * (n-1)!).
 *           n negatifse dersteki gibi hata mesajı basıp 0 döner
 * parametre: n - faktöriyeli alınacak sayı
 * return   : n! (unsigned long long), hata durumunda 0
 */
unsigned long long factorialRec(int n)
{
    if (n < 0) {
        printf("Error: factorial is not defined for negative input (%d).\n", n);
        return 0ULL;
    }
    if (n == 0 || n == 1) {
        return 1ULL;                        // base case: 0! = 1, 1! = 1
    }
    return (unsigned long long)n * factorialRec(n - 1);
}

/*
 * fibRec
 * ne yapar: klasik recursive Fibonacci. her çağrıda *calls sayacını 1 arttırır,
 *           böylece global değişken kullanmadan çağrı sayısını tutuyoruz
 * parametre: n - kaçıncı Fibonacci sayısı, calls - çağrı sayacı pointer ı
 * return   : fib(n)
 */
long long fibRec(int n, long *calls)
{
    if (calls != NULL) {
        (*calls)++;
    }
    if (n < 0) {
        printf("Error: fib is not defined for negative input (%d).\n", n);
        return -1;
    }
    if (n == 0) {
        return 0;
    }
    if (n == 1) {
        return 1;
    }
    return fibRec(n - 1, calls) + fibRec(n - 2, calls);
}

/*
 * fibMemo
 * ne yapar: memoized Fibonacci. sonuçlar parametre olarak gelen memo[] dizisinde
 *           saklanır (başta -1 dolu). aynı alt problemi tekrar hesaplamaz
 * parametre: n - kaçıncı terim, memo - sonuç dizisi, calls - çağrı sayacı
 * return   : fib(n)
 */
long long fibMemo(int n, long long memo[], long *calls)
{
    if (calls != NULL) {
        (*calls)++;
    }
    if (n < 0) {
        printf("Error: fib is not defined for negative input (%d).\n", n);
        return -1;
    }
    if (memo[n] != -1) {                    // daha önce hesaplandıysa direkt dön
        return memo[n];
    }
    if (n == 0) {
        memo[0] = 0;
    } else if (n == 1) {
        memo[1] = 1;
    } else {
        memo[n] = fibMemo(n - 1, memo, calls) + fibMemo(n - 2, memo, calls);
    }
    return memo[n];
}

/*
 * multiplyRec
 * ne yapar: * operatörü kullanmadan sadece toplama ile a * b hesaplar.
 *           b negatifse işaretini çevirip çağırır
 * parametre: a, b - çarpılacak tam sayılar
 * return   : a * b sonucu
 */
long long multiplyRec(long long a, long long b)
{
    if (b == 0 || a == 0) {
        return 0;
    }
    if (b < 0) {
        return -multiplyRec(a, -b);
    }
    return a + multiplyRec(a, b - 1);
}

/*
 * powerRec
 * ne yapar: fast exponentiation ile x^n hesaplar -> (x^(n/2))^2, n tekse * x.
 *           her adımda üs yarıya indiği için O(log n)
 * parametre: x - taban, n - üs (negatif olmamalı)
 * return   : x^n, n < 0 ise hata basıp 0 döner
 */
long long powerRec(long long x, int n)
{
    long long half;

    if (n < 0) {
        printf("Error: exponent cannot be negative (%d).\n", n);
        return 0;
    }
    if (n == 0) {
        return 1;
    }
    half = powerRec(x, n / 2);
    if (n % 2 == 0) {
        return half * half;
    }
    return x * half * half;
}

/*
 * gcdRec
 * ne yapar: Öklid algoritması ile EBOB bulur: gcd(a, b) = gcd(b, a % b)
 * parametre: a, b - tam sayılar
 * return   : en büyük ortak bölen (>= 0)
 */
int gcdRec(int a, int b)
{
    if (a < 0) {
        a = -a;
    }
    if (b < 0) {
        b = -b;
    }
    if (b == 0) {
        return a;
    }
    return gcdRec(b, a % b);
}

/*
 * binarySearchRec
 * ne yapar: sıralı diziyi ortadan ikiye bölerek key i arar
 * parametre: a - sıralı dizi, lo - alt index, hi - üst index, key - aranan değer
 * return   : bulunduysa index, yoksa -1
 */
int binarySearchRec(const int a[], int lo, int hi, int key)
{
    int mid;

    if (lo > hi) {
        return -1;                          // aralık boşaldı, bulunamadı
    }
    mid = lo + (hi - lo) / 2;
    if (a[mid] == key) {
        return mid;
    }
    if (key < a[mid]) {
        return binarySearchRec(a, lo, mid - 1, key);
    }
    return binarySearchRec(a, mid + 1, hi, key);
}

/*
 * reverseRec
 * ne yapar: uçtaki iki karakteri swap edip içeri doğru daralarak stringi ters çevirir
 * parametre: s - char dizisi, lo - sol index, hi - sağ index
 * return   : yok (diziyi yerinde değiştirir)
 */
void reverseRec(char s[], int lo, int hi)
{
    char tmp;

    if (lo >= hi) {
        return;
    }
    tmp = s[lo];
    s[lo] = s[hi];
    s[hi] = tmp;

    reverseRec(s, lo + 1, hi - 1);
}

/*
 * hanoiRec
 * ne yapar: n diski from çubuğundan to çubuğuna via yardımıyla taşır,
 *           her hamleyi ekrana basar
 * parametre: n - disk sayısı, from - kaynak, to - hedef, via - yardımcı çubuk
 * return   : yok
 */
void hanoiRec(int n, char from, char to, char via)
{
    if (n <= 0) {
        printf("Error: number of disks must be positive (%d).\n", n);
        return;
    }
    if (n == 1) {
        printf("  Move disk 1 from %c to %c\n", from, to);
        return;
    }
    hanoiRec(n - 1, from, via, to);
    printf("  Move disk %d from %c to %c\n", n, from, to);
    hanoiRec(n - 1, via, to, from);
}
