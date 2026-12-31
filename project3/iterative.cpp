// iterative.cpp
// COMP 205 - Project_3 (Recursion Lab)
// iterative.h deki döngülü fonksiyonların tanımları

#include <cstdio>
#include <climits>
#include "recursion.h"
#include "iterative.h"

/*
 * factorialIter
 * ne yapar: for döngüsü ile 1 den n e kadar çarparak n! bulur.
 *           n negatifse hata mesajı basıp 0 döner
 * parametre: n - faktöriyeli alınacak sayı
 * return   : n! (unsigned long long), n < 0 ise 0
 */
unsigned long long factorialIter(int n)
{
    unsigned long long result = 1ULL;
    int i;

    if (n < 0) {
        printf("Error: factorial is not defined for negative input (%d).\n", n);
        return 0ULL;
    }
    for (i = 2; i <= n; i++) {
        result *= (unsigned long long)i;
    }
    return result;
}

/*
 * findFactorialOverflow
 * ne yapar: çarpma yapmadan önce ULLONG_MAX / n check ile
 *           unsigned long long un taştığı ilk n value bulur
 * parametre: not exist
 * return   : taşmanın başladığı n değeri (64-bit unsigned long long için 21)
 */
int findFactorialOverflow(void)
{
    unsigned long long fact = 1ULL;
    int n = 1;

    while (true) {
        if (ULLONG_MAX / (unsigned long long)(n + 1) < fact) {
            return n + 1;                   // (n+1)! sığmıyor
        }
        n++;
        fact *= (unsigned long long)n;
    }
}

/*
 * fibIter
 * ne yapar: iki önceki terimi tutarak loop ile fib(n) hesaplar.
 *           tek sefer çağrıldığı için *calls 1 artar
 * parametre: n - kaçıncı terim, calls - çağrı sayacı pointer ı
 * return   : fib(n)
 */
long long fibIter(int n, long *calls)
{
    long long prev = 0;
    long long curr = 1;
    long long next;
    int i;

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
    for (i = 2; i <= n; i++) {
        next = prev + curr;
        prev = curr;
        curr = next;
    }
    return curr;
}

/*
 * multiplyIter
 * ne yapar: * kullanmadan döngü içinde toplama yaparak a * b hesaplar
 * parametre: a, b - çarpılacak integer numbers
 * return   : a * b
 */
long long multiplyIter(long long a, long long b)
{
    long long sum = 0;
    long long count = b;
    bool neg = false;
    long long i;

    if (a == 0 || b == 0) {
        return 0;
    }
    if (count < 0) {
        count = -count;
        neg = true;
    }
    for (i = 0; i < count; i++) {
        sum += a;
    }
    return neg ? -sum : sum;
}

/*
 * powerIter
 * ne yapar: döngülü hızlı üs alma. n odd oldukça sonucu tabanla çarpar,
 *           her adımda tabanın karesini alıp n i yarıya böler
 * parametre: x - taban, n - üs (>= 0)
 * return   : x^n, n < 0 ise hata basıp 0
 */
long long powerIter(long long x, int n)
{
    long long result = 1;
    long long base = x;

    if (n < 0) {
        printf("Error: exponent cannot be negative (%d).\n", n);
        return 0;
    }
    while (n > 0) {
        if (n % 2 == 1) {
            result *= base;
        }
        n /= 2;
        if (n > 0) base *= base;
    }
    return result;
}

/*
 * gcdIter
 * ne yapar: döngü ile Öklid algoritması (b sıfır olana kadar a % b)
 * parametre: a, b - tam sayılar
 * return   : EBOB
 */
int gcdIter(int a, int b)
{
    int r;

    if (a < 0) {
        a = -a;
    }
    if (b < 0) {
        b = -b;
    }
    while (b != 0) {
        r = a % b;
        a = b;
        b = r;
    }
    return a;
}

/*
 * binarySearchIter
 * ne yapar: lo <= hi iken ortadaki elemana bakarak aralığı daraltır
 * parametre: a - sıralı dizi, lo - alt index, hi - üst index, key - aranan
 * return   : bulunduysa index, yoksa -1
 */
int binarySearchIter(const int a[], int lo, int hi, int key)
{
    int mid;

    while (lo <= hi) {
        mid = lo + (hi - lo) / 2;
        if (a[mid] == key) {
            return mid;
        }
        if (key < a[mid]) {
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    return -1;
}

/*
 * reverseIter
 * ne yapar: baştan ve sondan ortaya doğru yürüyüp karakterleri yer değiştirir
 * parametre: s - char dizisi, lo - sol index, hi - sağ index
 * return   : yok
 */
void reverseIter(char s[], int lo, int hi)
{
    char tmp;

    while (lo < hi) {
        tmp = s[lo];
        s[lo] = s[hi];
        s[hi] = tmp;
        lo++;
        hi--;
    }
}

/*
 * moveBetweenPegs
 * ne yapar: hanoiIter için yardımcı; iki çubuk arasındaki tek geçerli hamleyi
 *           yapar (boş çubuğa veya daha büyük diskin üstüne koyar)
 * parametre: pegs - çubuklardaki diskler, top - her çubuğun eleman sayısı,
 *            names - çubuk harfleri, p1 / p2 - iki çubuğun indexi
 * return   : yok
 */
static void moveBetweenPegs(int pegs[3][MAX_HANOI], int top[3],
                            const char names[3], int p1, int p2)
{
    int disk;

    if (top[p1] == 0) {
        disk = pegs[p2][--top[p2]];
        pegs[p1][top[p1]++] = disk;
        printf("  Move disk %d from %c to %c\n", disk, names[p2], names[p1]);
    } else if (top[p2] == 0) {
        disk = pegs[p1][--top[p1]];
        pegs[p2][top[p2]++] = disk;
        printf("  Move disk %d from %c to %c\n", disk, names[p1], names[p2]);
    } else if (pegs[p1][top[p1] - 1] < pegs[p2][top[p2] - 1]) {
        disk = pegs[p1][--top[p1]];
        pegs[p2][top[p2]++] = disk;
        printf("  Move disk %d from %c to %c\n", disk, names[p1], names[p2]);
    } else {
        disk = pegs[p2][--top[p2]];
        pegs[p1][top[p1]++] = disk;
        printf("  Move disk %d from %c to %c\n", disk, names[p2], names[p1]);
    }
}

/*
 * hanoiIter
 * ne yapar: 2^n - 1 hamleyi döngü ile üretir. n çift ise hedef ve yardımcı
 *           çubuğun döngü sırası yer değiştirir, recursive ile aynı sıra çıkar
 * parametre: n - disk sayısı (1..MAX_HANOI), from - kaynak, to - hedef, via - yardımcı
 * return   : yok
 */
void hanoiIter(int n, char from, char to, char via)
{
    int pegs[3][MAX_HANOI];
    int top[3] = {0, 0, 0};
    char names[3];
    int totalMoves;
    int i, m;

    if (n <= 0 || n > MAX_HANOI) {
        printf("Error: number of disks must be between 1 and %d.\n", MAX_HANOI);
        return;
    }

    names[0] = from;
    if (n % 2 == 1) {
        names[1] = to;
        names[2] = via;
    } else {
        names[1] = via;
        names[2] = to;
    }

    // başlangıçta büyükten küçüğe tüm diskler 0. çubukta
    for (i = n; i >= 1; i--) {
        pegs[0][top[0]++] = i;
    }

    totalMoves = (1 << n) - 1;
    for (m = 1; m <= totalMoves; m++) {
        if (m % 3 == 1) {
            moveBetweenPegs(pegs, top, names, 0, 1);
        } else if (m % 3 == 2) {
            moveBetweenPegs(pegs, top, names, 0, 2);
        } else {
            moveBetweenPegs(pegs, top, names, 1, 2);
        }
    }
}
