// dynarray.h
// COMP 205 - Project_5 (Dynamic Integer Library and Prime Sieve)
// DynArray struct tanımı ve library function prototypes

#ifndef DYNARRAY_H
#define DYNARRAY_H

#define INITIAL_CAPACITY 8

typedef struct {
    int *data;        // dynamically allocated memory (malloc / realloc)
    int size;         // şu an kullanılan eleman sayısı
    int capacity;     // ayrılmış toplam kapasite
    int reallocCalls; // kaç kere realloc çağrıldığını tutar (global değişken yok)
} DynArray;

// ---- DynArray library interface (from project spec) ----

void da_init(DynArray *a, int capacity);
void da_push(DynArray *a, int value);               // full olunca capacity 2 katına çıkar (realloc)
int  da_get(const DynArray *a, int index);          // out of bounds durumunda hata mesajı
void da_print(const int *begin, const int *end);    // sadece pointer arithmetic
void da_reverse(int *begin, int *end);              // sadece pointer arithmetic
void da_bubble_sort(int *arr, int n, int (*cmp)(int, int));
void swap(int *x, int *y);
int  da_sum(const int *arr, int n);                 // sadece pointer arithmetic
int *da_find(int *arr, int n, int key);             // bulamazsa NULL döner
void da_free(DynArray *a);

// ---- extra helpers & experiments ----

// bubble sort için ascending ve descending karşılaştırma fonksiyonları
int cmpAscending(int a, int b);
int cmpDescending(int a, int b);

// int, double ve char dizilerinde p + 1 adres artışını %p ve sizeof ile gösterir
void pointerExperiment(void);

#endif
