// dynarray.cpp
// COMP 205 - Project_5 (Dynamic Integer Library and Prime Sieve)
// dynamic memory (malloc/realloc/free) ve pointer arithmetic implementasyonu

#include <cstdio>
#include <cstdlib>
#include "dynarray.h"

/*
 * da_init
 * ne yapar : DynArray için başlangıç belleğini malloc ile ayırır.
 *            eğer malloc NULL dönerse clear error message basıp programdan çıkar
 * parametre: a - initialize edilecek DynArray pointer, capacity - initial capacity
 * return   : yok
 */
void da_init(DynArray *a, int capacity)
{
    if (capacity <= 0) {
        capacity = INITIAL_CAPACITY;
    }

    a->data = (int *)malloc((size_t)capacity * sizeof(int));
    if (a->data == NULL) {
        // malloc failed -> leak bırakmadan mesaj basıp exit yapıyoruz
        fprintf(stderr, "Error: malloc failed to allocate %d integers.\n", capacity);
        exit(1);
    }

    a->size = 0;
    a->capacity = capacity;
    a->reallocCalls = 0;
}

/*
 * da_push
 * ne yapar : dizinin sonuna yeni value ekler. eğer array full ise realloc ile
 *            capacity değerini 2 katına çıkarır ve reallocCalls sayacını arttırır
 * parametre: a - DynArray pointer, value - eklenecek integer
 * return   : yok
 */
void da_push(DynArray *a, int value)
{
    if (a->size >= a->capacity) {
        int newCap = (a->capacity > 0) ? (a->capacity * 2) : INITIAL_CAPACITY;
        int *newData = (int *)realloc(a->data, (size_t)newCap * sizeof(int));

        if (newData == NULL) {
            // realloc fail olursa eski bloğu free edip çıkıyoruz
            free(a->data);
            a->data = NULL;
            fprintf(stderr, "Error: realloc failed while growing capacity to %d.\n",
                    newCap);
            exit(1);
        }
        a->data = newData;
        a->capacity = newCap;
        a->reallocCalls++;
    }

    *(a->data + a->size) = value;
    a->size++;
}

/*
 * da_get
 * ne yapar : verilen index teki elemanı okur (read-only olduğu için const DynArray*).
 *            index sınır dışındaysa error message basıp 0 döner
 * parametre: a - const DynArray pointer, index - okunacak sıra
 * return   : bulunan integer değer (out of bounds ise 0)
 */
int da_get(const DynArray *a, int index)
{
    if (index < 0 || index >= a->size) {
        fprintf(stderr, "Error: index %d is out of bounds (valid range: 0..%d).\n",
                index, a->size - 1);
        return 0;
    }
    return *(a->data + index);
}

/*
 * da_print
 * ne yapar : begin den end e kadar elemanları ekrana basar.
 *            köşeli parantez yasak olduğu için sadece pointer arithmetic (p++) kullanılır
 * parametre: begin - başlangıç adresi (const int*), end - bitiş adresi (son elemanın bir sonrası)
 * return   : yok
 */
void da_print(const int *begin, const int *end)
{
    const int *p;

    for (p = begin; p < end; p++) {
        printf("%d", *p);
        if (p + 1 < end) {
            printf(" ");
        }
    }
    printf("\n");
}

/*
 * swap
 * ne yapar : iki integer değişkenin değerlerini pointer dereference (*x, *y) ile değiştirir
 * parametre: x, y - yer değiştirecek elemanların adresleri
 * return   : yok
 */
void swap(int *x, int *y)
{
    int temp = *x;
    *x = *y;
    *y = temp;
}

/*
 * da_reverse
 * ne yapar : begin ile end arasındaki elemanları in-place ters çevirir.
 *            hiçbir köşeli parantez kullanmadan left++ ve right-- pointerları ile yürür
 * parametre: begin - ilk eleman pointer, end - son elemanın bir sonrası (end - begin = length)
 * return   : yok
 */
void da_reverse(int *begin, int *end)
{
    int *left = begin;
    int *right = end - 1;

    // ortada buluşana kadar uçları swap et
    while (left < right) {
        swap(left, right);
        left++;
        right--;
    }
}

/*
 * da_bubble_sort
 * ne yapar : pass-by-reference bubble sort. karşılaştırma için function pointer (cmp) alır,
 *            böylece hem ascending hem descending sıralama yapabilir
 * parametre: arr - dizinin başlangıç pointer ı, n - eleman sayısı,
 *            cmp - iki int karşılaştıran function pointer (>0 ise swap yapılır)
 * return   : yok
 */
void da_bubble_sort(int *arr, int n, int (*cmp)(int, int))
{
    int i, j;
    bool swapped;

    for (i = 0; i < n - 1; i++) {
        swapped = false;
        for (j = 0; j < n - 1 - i; j++) {
            if (cmp(*(arr + j), *(arr + j + 1)) > 0) {
                swap(arr + j, arr + j + 1);
                swapped = true;
            }
        }
        if (!swapped) {
            break;                          // dizi zaten sıralıysa erken çık
        }
    }
}

/*
 * da_sum
 * ne yapar : dizideki n elemanın toplamını hesaplar.
 *            köşeli parantez kullanılmaz, sadece *(arr + i) pointer arithmetic vardır
 * parametre: arr - const int pointer (veriyi değiştirmez), n - eleman sayısı
 * return   : elemanların toplamı
 */
int da_sum(const int *arr, int n)
{
    int sum = 0;
    int i;

    for (i = 0; i < n; i++) {
        sum += *(arr + i);
    }
    return sum;
}

/*
 * da_find
 * ne yapar : dizide key değerini pointer ilerleterek (p++) arar.
 *            köşeli parantez kullanılmaz; bulursa elemanın adresini, yoksa NULL döner
 * parametre: arr - başlangıç adresi, n - eleman sayısı, key - aranan değer
 * return   : bulunan elemanın int* adresi veya NULL
 */
int *da_find(int *arr, int n, int key)
{
    int *p = arr;
    int *end = arr + n;

    while (p < end) {
        if (*p == key) {
            return p;
        }
        p++;
    }
    return NULL;
}

/*
 * da_free
 * ne yapar : ayrılan dinamik belleği free() ile serbest bırakır ve pointer ı NULL yapar
 *            (dangling pointer ve memory leak önlemek için)
 * parametre: a - temizlenecek DynArray pointer
 * return   : yok
 */
void da_free(DynArray *a)
{
    free(a->data);
    a->data = NULL;
    a->size = 0;
    a->capacity = 0;
    a->reallocCalls = 0;
}

/* ================= comparison & experiment functions ================= */

/*
 * cmpAscending
 * ne yapar : küçükten büyüğe sıralama için comparator (a > b ise pozitif döner -> swap)
 * parametre: a, b - karşılaştırılacak iki tam sayı
 * return   : a > b ise 1, a < b ise -1, eşitse 0
 */
int cmpAscending(int a, int b)
{
    return (a > b) - (a < b);
}

/*
 * cmpDescending
 * ne yapar : büyükten küçüğe sıralama için comparator (a < b ise pozitif döner -> swap)
 * parametre: a, b - karşılaştırılacak iki tam sayı
 * return   : a < b ise 1, a > b ise -1, eşitse 0
 */
int cmpDescending(int a, int b)
{
    return (a < b) - (a > b);
}

/*
 * pointerExperiment
 * ne yapar : int, double ve char dizilerinde p ve p + 1 adreslerini %p ile basar,
 *            aradaki byte farkının sizeof(type) kadar ilerlediğini gösterir
 * parametre: yok
 * return   : yok
 */
void pointerExperiment(void)
{
    int iArr[3] = {10, 20, 30};
    double dArr[3] = {1.5, 2.5, 3.5};
    char cArr[3] = {'A', 'B', 'C'};

    const int *pi = iArr;
    const double *pd = dArr;
    const char *pc = cArr;

    // byte farkını net görmek için char* a çevirip çıkarıyoruz
    long iDiff = (long)((const char *)(pi + 1) - (const char *)pi);
    long dDiff = (long)((const char *)(pd + 1) - (const char *)pd);
    long cDiff = (long)((const char *)(pc + 1) - (const char *)pc);

    printf("\n--- Pointer Arithmetic Experiment (p vs p + 1) ---\n");
    printf("int    : p = %p, p + 1 = %p -> +%ld bytes (sizeof(int)    = %zu)\n",
           (const void *)pi, (const void *)(pi + 1), iDiff, sizeof(int));
    printf("double : p = %p, p + 1 = %p -> +%ld bytes (sizeof(double) = %zu)\n",
           (const void *)pd, (const void *)(pd + 1), dDiff, sizeof(double));
    printf("char   : p = %p, p + 1 = %p -> +%ld bytes (sizeof(char)   = %zu)\n",
           (const void *)pc, (const void *)(pc + 1), cDiff, sizeof(char));
}
