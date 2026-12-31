// analyzer.h
// COMP 205 - Project_1 (Number Analyzer & Bit Calculator)
// fonksiyon prototipleri burda, tanımlar analyzer.cpp de

#ifndef ANALYZER_H
#define ANALYZER_H

// int kaç bit -> genelde 32 bit
const int INT_BITS = (int)(sizeof(int) * 8);

// ---- input fonksiyonları ----

// satırda kalan karakterleri siler (scanf sonrası lazım)
void clearInputBuffer(void);

// prompt yazar, int okur. harf girilirse tekrar sorar
// return: girilen sayı
int readInt(const char *prompt);

// readInt ile aynı ama sayı min-max arasında olmak zorunda
// return: aralıktaki sayı
int readIntInRange(const char *prompt, int min, int max);

// ---- menu ----

// ana menüyü yazdırır
void printMenu(void);

// ---- bit fonksiyonları ----

// sayıyı binary yazar, sadece >> ve & kullanıyor
// fullWidth true ise 32 bitin hepsini yazar, false ise baştaki 0 lar yok
void printBinary(unsigned int value, bool fullWidth);

// tablo satırı: label, decimal değer, binary
void printBitRow(const char *label, unsigned int value);

// kaç tane 1 biti var onu sayar
// return: 1 bit sayısı
int countOneBits(unsigned int value);

// n. biti 1 yapar / 0 yapar / tersine çevirir
// return: yeni değer
unsigned int setBit(unsigned int value, int n);
unsigned int clearBit(unsigned int value, int n);
unsigned int toggleBit(unsigned int value, int n);

// ---- sayı fonksiyonları ----

// asal mı? return true/false
bool isPrime(long long n);

// perfect number mı (6 = 1+2+3 gibi)? return true/false
bool isPerfect(long long n);

// palindrome mu (12321 gibi)? işaret önemsiz. return true/false
bool isPalindrome(long long n);

// basamak sayısı, return: basamak sayısı (0 için 1)
int countDigits(long long n);

// basamakların toplamı, return: toplam
int digitSum(long long n);

// ---- menu seçenekleri (her biri ayrı fonksiyon) ----

void showTypeSizeTable(void);      // 1 - type size table
void analyzeNumber(void);          // 2 - number analysis
void convertBase(void);            // 3 - base 2 / 8 / 16
void bitOperations(void);          // 4 - bit operations
void overflowExperiment(void);     // 5 - overflow
void divisionAndConversion(void);  // 6 - division & type conversion

#endif
