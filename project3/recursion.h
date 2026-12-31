// recursion.h
// COMP 205 - Project_3 (Recursion Lab)
// recursive (özyinelemeli) fonksiyonların prototipleri

#ifndef RECURSION_H
#define RECURSION_H

#define MAX_FIB_N  92    // fib(92) long long a sığıyor
#define MAX_HANOI  10    // ekrana çok fazla satır basmasın diye makul sınır

// n! hesaplar (n! = n * (n-1)!). negatif girilirse hata mesajı basar
unsigned long long factorialRec(int n);

// klasik recursive fibonacci: fib(n) = fib(n-1) + fib(n-2)
// kaç kere çağrıldığını global değişken olmadan calls pointer ı ile sayar
long long fibRec(int n, long *calls);

// memoized fibonacci: daha önce hesaplanan değerleri memo[] dizisinde tutar
long long fibMemo(int n, long long memo[], long *calls);

// sadece toplama kullanarak çarpma: a * b = a + a * (b - 1)
long long multiplyRec(long long a, long long b);

// hızlı üs alma (fast exponentiation): x^n = (x^(n/2))^2, tekse * x
long long powerRec(long long x, int n);

// Öklid algoritması: gcd(a, b) = gcd(b, a % b)
int gcdRec(int a, int b);

// sıralı dizide ikili arama, bulursa index bulamazsa -1
int binarySearchRec(const int a[], int lo, int hi, int key);

// stringi (char dizisini) yerinde ters çevirir
void reverseRec(char s[], int lo, int hi);

// Hanoi kuleleri hamlelerini ekrana yazar
void hanoiRec(int n, char from, char to, char via);

#endif
