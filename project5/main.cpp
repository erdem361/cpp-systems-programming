// main.cpp
// COMP 205 - Project_5 (Dynamic Integer Library and Prime Sieve)
// command line dan N alır, new[] ile Sieve of Eratosthenes çalıştırır ve DynArray testlerini yapar

#include <cstdio>
#include <cstdlib>
#include <climits>
#include <new>
#include "dynarray.h"

#define MAX_SIEVE_N 100000000

/*
 * printUsage
 * ne yapar : hatalı argüman girildiğinde doğru kullanım formatını stderr e basar
 * parametre: prog - program adı (argv[0])
 * return   : yok
 */
static void printUsage(const char *prog)
{
    fprintf(stderr, "Usage: %s <N>   (where N is an integer >= 2, e.g. %s 100)\n",
            prog, prog);
}

/*
 * parsePositiveLimit
 * ne yapar : argv[1] stringini strtol ile güvenli şekilde int e çevirir.
 *            harf girilirse veya N < 2 ise false döner
 * parametre: text - komut satırı argümanı, outN - okunan N değerinin yazılacağı pointer
 * return   : geçerli bir N okunduysa true, hata varsa false
 */
static bool parsePositiveLimit(const char *text, int *outN)
{
    char *endPtr = NULL;
    long val;

    if (text == NULL || *text == '\0') {
        return false;
    }

    val = strtol(text, &endPtr, 10);
    if (*endPtr != '\0') {
        fprintf(stderr, "Error: '%s' is not a valid integer.\n", text);
        return false;
    }
    if (val < 2 || val > MAX_SIEVE_N) {
        fprintf(stderr, "Error: N must be between 2 and %d (got %ld).\n",
                MAX_SIEVE_N, val);
        return false;
    }

    *outN = (int)val;
    return true;
}

/*
 * runPrimeSieve
 * ne yapar : new[] ile N + 1 elemanlı char dizisi ayırır, Sieve of Eratosthenes
 *            çalıştırır ve bulunan asalları DynArray içine push eder.
 *            sonunda hem delete[] hem da_free çağırarak memory leak bırakmaz
 * parametre: n - üst sınır (2..n arası asallar bulunur)
 * return   : yok
 */
static void runPrimeSieve(int n)
{
    // N + 1 boyutlu char array i new[] ile ayırıyoruz (ödev isteri)
    char *isPrime = new (std::nothrow) char[(size_t)n + 1];
    DynArray primes;
    int i, showCount;
    long long p, mult;

    if (isPrime == NULL) {
        fprintf(stderr, "Error: new[] failed to allocate %d bytes for sieve.\n", n + 1);
        exit(1);
    }

    isPrime[0] = 0;
    isPrime[1] = 0;
    for (i = 2; i <= n; i++) {
        isPrime[i] = 1;
    }

    // Eratosthenes kalburu: p*p den başlayarak p nin katlarını ele
    for (p = 2; p * p <= (long long)n; p++) {
        if (isPrime[p]) {
            for (mult = p * p; mult <= (long long)n; mult += p) {
                isPrime[mult] = 0;
            }
        }
    }

    da_init(&primes, INITIAL_CAPACITY);
    for (i = 2; i <= n; i++) {
        if (isPrime[i]) {
            da_push(&primes, i);
        }
    }

    showCount = (primes.size < 10) ? primes.size : 10;

    printf("Found %d primes between 2 and %d.\n", primes.size, n);
    printf("First %d: ", showCount);
    da_print(primes.data, primes.data + showCount);

    printf("Last %-2d : ", showCount);
    da_print(primes.data + (primes.size - showCount), primes.data + primes.size);

    printf("realloc calls: %d (initial capacity %d)\n",
           primes.reallocCalls, INITIAL_CAPACITY);

    // hem new[] hem malloc/realloc belleğini temizle -> zero memory leak
    delete[] isPrime;
    da_free(&primes);
}

/*
 * runLibraryDemo
 * ne yapar : DynArray kütüphanesindeki diğer fonksiyonları (da_get, da_sum,
 *            da_find, da_reverse, function pointer ile da_bubble_sort) ve
 *            pointerExperiment fonksiyonunu test eder
 * parametre: yok
 * return   : yok
 */
static void runLibraryDemo(void)
{
    const int sample[6] = {42, 7, 19, 3, 25, 12};
    DynArray arr;
    int *found;
    int i;

    da_init(&arr, 4);
    for (i = 0; i < 6; i++) {
        da_push(&arr, sample[i]);
    }

    printf("\n--- DynArray Library Demo ---\n");
    printf("Original   : ");
    da_print(arr.data, arr.data + arr.size);

    printf("da_get(2)  : %d\n", da_get(&arr, 2));
    printf("da_sum     : %d\n", da_sum(arr.data, arr.size));

    found = da_find(arr.data, arr.size, 19);
    if (found != NULL) {
        // pointer farkı (found - arr.data) elemanın index ini verir
        printf("da_find(19): found at index %ld (address %p)\n",
               (long)(found - arr.data), (const void *)found);
    }

    da_reverse(arr.data, arr.data + arr.size);
    printf("Reversed   : ");
    da_print(arr.data, arr.data + arr.size);

    da_bubble_sort(arr.data, arr.size, cmpAscending);
    printf("Sorted asc : ");
    da_print(arr.data, arr.data + arr.size);

    da_bubble_sort(arr.data, arr.size, cmpDescending);
    printf("Sorted desc: ");
    da_print(arr.data, arr.data + arr.size);

    da_free(&arr);

    pointerExperiment();
}

/*
 * main
 * ne yapar : komut satırı argümanını kontrol eder, geçerliyse Prime Sieve ve
 *            kütüphane/pointer deneylerini çalıştırır
 * parametre: argc - argüman sayısı, argv - argüman dizisi
 * return   : başarılıysa 0, hatalı girişte 1
 */
int main(int argc, char *argv[])
{
    int n = 0;

    if (argc != 2 || !parsePositiveLimit(argv[1], &n)) {
        printUsage(argv[0]);
        return 1;
    }

    runPrimeSieve(n);
    runLibraryDemo();

    return 0;
}
