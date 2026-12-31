// main.cpp
// COMP 205 - Project_3 (Recursion Lab)
// recursive ve iterative çözümleri karşılaştıran menülü test programı

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include "recursion.h"
#include "iterative.h"

#define MAX_STR 128

/*
 * clearInputBuffer
 * ne yapar: scanf sonrası satırda kalan karakterleri temizler
 * parametre: yok
 * return   : yok
 */
static void clearInputBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        // karakteri at
    }
}

/*
 * readInt
 * ne yapar: güvenli tam sayı okur, harf girilirse çökmeden tekrar sorar
 * parametre: prompt - ekrana basılacak mesaj
 * return   : okunan tam sayı
 */
static int readInt(const char *prompt)
{
    int val = 0;
    int res;

    do {
        printf("%s", prompt);
        res = scanf("%d", &val);
        if (res == EOF) {
            printf("\nEnd of input. Exiting.\n");
            exit(0);
        }
        clearInputBuffer();
        if (res != 1) {
            printf("Invalid input! Please enter an integer.\n");
        }
    } while (res != 1);

    return val;
}

/*
 * readLine
 * ne yapar: fgets ile boyut kontrollü satır okur, sondaki '\n' karakterini siler
 * parametre: prompt - mesaj, buf - hedef char dizisi, size - dizi boyutu
 * return   : yok
 */
static void readLine(const char *prompt, char buf[], int size)
{
    char *nl;

    printf("%s", prompt);
    if (fgets(buf, size, stdin) == NULL) {
        printf("\nEnd of input. Exiting.\n");
        exit(0);
    }
    nl = strchr(buf, '\n');
    if (nl != NULL) {
        *nl = '\0';
    } else {
        clearInputBuffer();
    }
}

/*
 * twice
 * ne yapar: dersteki pass-by-value örneği. parametreyi fonksiyon içinde 2 ile
 *           çarpar; çağıran yerdeki orijinal değişkenin değişmediğini gösterir
 * parametre: x - değer olarak (by value) gelen sayı
 * return   : x in iki katı
 */
static int twice(int x)
{
    x = x * 2;
    printf("  Inside twice(): parameter x changed to %d\n", x);
    return x;
}

/*
 * demoPassByValue
 * ne yapar: twice() fonksiyonunu çağırıp orijinal değişkenin korunduğunu gösterir
 * parametre: yok
 * return   : yok
 */
static void demoPassByValue(void)
{
    int num = readInt("Enter an integer for pass-by-value test: ");
    int doubled;

    printf("  Before twice(): num = %d\n", num);
    doubled = twice(num);
    printf("  After twice() : num = %d (unchanged!), return value = %d\n",
           num, doubled);
}

/*
 * demoFactorial
 * ne yapar: girilen n için hem recursive hem iterative faktöriyel hesaplar,
 *           ayrıca unsigned long long un taştığı n değerini gösterir
 * parametre: yok
 * return   : yok
 */
static void demoFactorial(void)
{
    int overflowN = findFactorialOverflow();
    int n;

    printf("\n[Overflow info] Largest n fitting in unsigned long long: %d (%d! = %llu)\n",
           overflowN - 1, overflowN - 1, factorialIter(overflowN - 1));
    printf("[Overflow info] unsigned long long overflows at n = %d\n\n", overflowN);

    n = readInt("Enter n for factorial(n): ");
    if (n >= overflowN) {
        printf("Warning: %d! overflows unsigned long long (64-bit wrap-around).\n", n);
        return;
    }
    printf("Recursive factorial(%d) = %llu\n", n, factorialRec(n));
    printf("Iterative factorial(%d) = %llu\n", n, factorialIter(n));
}

/*
 * demoFibonacciTable
 * ne yapar: n = 10, 20, 30, 35 için recursive, memoized ve iterative Fibonacci
 *           çağrı sayılarını ve clock() sürelerini tablo halinde karşılaştırır
 * parametre: yok
 * return   : yok
 */
static void demoFibonacciTable(void)
{
    const int tests[4] = {10, 20, 30, 35};
    long long memo[MAX_FIB_N + 1];
    int i, k;

    printf("\nFibonacci comparison (n = 10, 20, 30, 35)\n");
    printf("%-4s %12s %12s %10s %10s %10s %10s %10s\n",
           "n", "fib(n)", "Rec calls", "Rec(ms)",
           "Memo calls", "Memo(ms)", "Iter calls", "Iter(ms)");
    printf("--------------------------------------------------------------------------"
           "------------------\n");

    for (i = 0; i < 4; i++) {
        int n = tests[i];
        long recCalls = 0, memoCalls = 0, iterCalls = 0;
        long long r1, r2 = 0, r3 = 0;
        clock_t t0, t1;
        double recMs, memoMs, iterMs;

        t0 = clock();
        r1 = fibRec(n, &recCalls);
        t1 = clock();
        recMs = 1000.0 * (double)(t1 - t0) / (double)CLOCKS_PER_SEC;

        for (k = 0; k <= n; k++) {
            memo[k] = -1;
        }
        t0 = clock();
        r2 = fibMemo(n, memo, &memoCalls);
        t1 = clock();
        memoMs = 1000.0 * (double)(t1 - t0) / (double)CLOCKS_PER_SEC;

        t0 = clock();
        r3 = fibIter(n, &iterCalls);
        t1 = clock();
        iterMs = 1000.0 * (double)(t1 - t0) / (double)CLOCKS_PER_SEC;

        (void)r2;
        (void)r3;
        printf("%-4d %12lld %12ld %10.4f %10ld %10.4f %10ld %10.4f\n",
               n, r1, recCalls, recMs, memoCalls, memoMs, iterCalls, iterMs);
    }
}

/*
 * demoMultiply
 * ne yapar: sadece toplama kullanan recursive ve iterative çarpma testi
 * parametre: yok
 * return   : yok
 */
static void demoMultiply(void)
{
    int a = readInt("Enter a: ");
    int b = readInt("Enter b: ");

    printf("Recursive multiply(%d, %d) = %lld\n", a, b, multiplyRec(a, b));
    printf("Iterative multiply(%d, %d) = %lld\n", a, b, multiplyIter(a, b));
}

/*
 * demoPower
 * ne yapar: hızlı üs alma (recursive vs iterative) testi
 * parametre: yok
 * return   : yok
 */
static void demoPower(void)
{
    int x = readInt("Enter base x: ");
    int n = readInt("Enter exponent n: ");

    printf("Recursive power(%d, %d) = %lld\n", x, n, powerRec(x, n));
    printf("Iterative power(%d, %d) = %lld\n", x, n, powerIter(x, n));
}

/*
 * demoGcd
 * ne yapar: Öklid algoritması ile EBOB (recursive vs iterative) testi
 * parametre: yok
 * return   : yok
 */
static void demoGcd(void)
{
    int a = readInt("Enter a: ");
    int b = readInt("Enter b: ");

    printf("Recursive gcd(%d, %d) = %d\n", a, b, gcdRec(a, b));
    printf("Iterative gcd(%d, %d) = %d\n", a, b, gcdIter(a, b));
}

/*
 * demoBinarySearch
 * ne yapar: örnek sıralı dizi üzerinde ikili aramayı iki yöntemle dener
 * parametre: yok
 * return   : yok
 */
static void demoBinarySearch(void)
{
    const int arr[10] = {3, 8, 12, 19, 25, 31, 44, 57, 68, 90};
    const int size = 10;
    int i, key, idxRec, idxIter;

    printf("Sorted array: ");
    for (i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    key = readInt("Enter key to search: ");
    idxRec = binarySearchRec(arr, 0, size - 1, key);
    idxIter = binarySearchIter(arr, 0, size - 1, key);

    if (idxRec >= 0) {
        printf("Recursive binarySearch: found %d at index %d\n", key, idxRec);
    } else {
        printf("Recursive binarySearch: %d not found (-1)\n", key);
    }
    if (idxIter >= 0) {
        printf("Iterative binarySearch: found %d at index %d\n", key, idxIter);
    } else {
        printf("Iterative binarySearch: %d not found (-1)\n", key);
    }
}

/*
 * demoReverse
 * ne yapar: girilen metni önce recursive sonra iterative olarak yerinde ters çevirir
 * parametre: yok
 * return   : yok
 */
static void demoReverse(void)
{
    char s1[MAX_STR];
    char s2[MAX_STR];
    int len;

    readLine("Enter a string to reverse: ", s1, MAX_STR);
    strcpy(s2, s1);
    len = (int)strlen(s1);

    reverseRec(s1, 0, len - 1);
    reverseIter(s2, 0, len - 1);

    printf("Recursive reverse: \"%s\"\n", s1);
    printf("Iterative reverse: \"%s\"\n", s2);
}

/*
 * demoHanoi
 * ne yapar: girilen disk sayısı için hem recursive hem iterative Hanoi hamlelerini basar
 * parametre: yok
 * return   : yok
 */
static void demoHanoi(void)
{
    int n = readInt("Enter number of disks (1-10): ");

    if (n <= 0 || n > MAX_HANOI) {
        printf("Error: please enter a disk count between 1 and %d.\n", MAX_HANOI);
        return;
    }

    printf("\n--- Recursive Hanoi (%d disks) ---\n", n);
    hanoiRec(n, 'A', 'C', 'B');

    printf("\n--- Iterative Hanoi (%d disks) ---\n", n);
    hanoiIter(n, 'A', 'C', 'B');
}

/*
 * printMenu
 * ne yapar: Proje 3 menüsünü ekrana yazar
 * parametre: yok
 * return   : yok
 */
static void printMenu(void)
{
    printf("\n============== Project 3: Recursion Lab ==============\n");
    printf(" 1. Factorial (recursive vs iterative + overflow n)\n");
    printf(" 2. Fibonacci table (recursive vs memoized vs iterative)\n");
    printf(" 3. Multiply (addition only)\n");
    printf(" 4. Fast power (x^n)\n");
    printf(" 5. GCD (Euclid's algorithm)\n");
    printf(" 6. Binary search on sorted array\n");
    printf(" 7. Reverse string in place\n");
    printf(" 8. Tower of Hanoi (recursive vs iterative)\n");
    printf(" 9. Pass-by-value test (twice example)\n");
    printf(" 0. Exit\n");
    printf("======================================================\n");
}

/*
 * main
 * ne yapar: menü döngüsünü çalıştırır, seçime göre ilgili testi başlatır
 * parametre: yok
 * return   : 0
 */
int main(void)
{
    int choice;

    do {
        printMenu();
        choice = readInt("Choice: ");

        switch (choice) {
        case 1:
            demoFactorial();
            break;
        case 2:
            demoFibonacciTable();
            break;
        case 3:
            demoMultiply();
            break;
        case 4:
            demoPower();
            break;
        case 5:
            demoGcd();
            break;
        case 6:
            demoBinarySearch();
            break;
        case 7:
            demoReverse();
            break;
        case 8:
            demoHanoi();
            break;
        case 9:
            demoPassByValue();
            break;
        case 0:
            printf("Goodbye!\n");
            break;
        default:
            printf("Invalid choice! Please select 0-9.\n");
            break;
        }
    } while (choice != 0);

    return 0;
}
