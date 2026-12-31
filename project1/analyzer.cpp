// analyzer.cpp
// COMP 205 - Project_1
// analyzer.h deki fonksiyonların tanımları

#include <cstdio>
#include <cerrno>
#include <cctype>
#include <cstdlib>
#include <climits>
#include <cfloat>
#include "analyzer.h"

/* ================= input ================= */

/*
 * clearInputBuffer
 * ne yapar: '\n' gelene kadar satırdaki her şeyi okuyup atar
 *           (scanf okuyamadığı şeyi bufferda bırakıyor, yoksa sonsuz döngü)
 * parametre : yok
 * return: yok
 */
void clearInputBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        // boş, sadece karakteri atıyoruz
    }
}

/*
 * readInt
 * ne yapar: prompt u yazıp int okur. scanf in return değerine bakıyoruz,
 *           1 değilse sayı girilmemiş demek -> uyarı ver tekrar sor
 * param : prompt - ekrana yazılacak yazı
 * return: girilen sayı
 */
int readInt(const char *prompt)
{
    char line[128];
    while (true) {
        printf("%s", prompt);
        int result = scanf("%127[^\n]", line);
        if (result == EOF) {
            printf("\nEnd of input. Exiting.\n");
            exit(0);
        }
        int next = getchar();
        if (next != '\n' && next != EOF) {
            clearInputBuffer();
        } else if (result == 1) {
            char *end;
            errno = 0;
            long value = strtol(line, &end, 10);
            bool valid = end != line && errno == 0 && value >= INT_MIN && value <= INT_MAX;
            while (isspace((unsigned char)*end)) end++;
            if (valid && *end == '\0') return (int)value;
        }
        printf("Invalid input! Please enter an integer.\n");
    }
}

/*
 * readIntInRange
 * ne yapar: sayı oku, min-max dışındaysa tekrar iste
 * param : prompt - yazı, min / max - kabul edilen aralık
 * return: aralıktaki sayı
 */
int readIntInRange(const char *prompt, int min, int max)
{
    int value = readInt(prompt);
    while (value < min || value > max) {
        printf("Value must be between %d and %d.\n", min, max);
        value = readInt(prompt);
    }
    return value;
}

/* ================= menu ================= */

/*
 * printMenu
 * ne yapar: menüyü ekrana basar
 * param : yok
 * return: yok
 */
void printMenu(void)
{
    printf("\n========= Number Analyzer & Bit Calculator =========\n");
    printf(" 1. Type size table\n");
    printf(" 2. Number analysis\n");
    printf(" 3. Base converter\n");
    printf(" 4. Bit operations\n");
    printf(" 5. Overflow experiment\n");
    printf(" 6. Integer division and type conversion\n");
    printf(" 0. Exit\n");
    printf("====================================================\n");
}

/* ================= bit fonksiyonları ================= */

/*
 * printBinary
 * ne yapar: sayıyı binary yazar. her bit için (value >> i) & 1 yapıyoruz,
 *           sadece >> ve & kullanılıyor (ödevde istenen)
 * param : value - sayı
 *         fullWidth - true: 32 bit hepsi, 8 li gruplar. false: baştaki 0 lar yok
 * return: yok
 */
void printBinary(unsigned int value, bool fullWidth)
{
    int i;
    bool started;

    // comma operator burda: i ve started aynı anda init ediliyor
    for (i = INT_BITS - 1, started = fullWidth; i >= 0; i--) {
        unsigned int bit = (value >> i) & 1u;   // i. bit

        if (bit == 1u) {
            started = true;                     // ilk 1 i bulduk
        }
        if (started) {
            putchar(bit == 1u ? '1' : '0');
            if (fullWidth && i % 8 == 0 && i != 0) {
                putchar(' ');                   // byte byte ayır
            }
        }
    }
    if (!started) {                             // sayı 0 sa hiç yazılmadı
        putchar('0');
    }
}

/*
 * printBitRow
 * ne yapar: bir satır yazar -> label, decimal (signed), 32 bit binary
 * param : label - "a & b" gibi, value - gösterilecek değer
 * return: yok
 */
void printBitRow(const char *label, unsigned int value)
{
    printf("%-12s = %11d  ", label, (int)value);
    printBinary(value, true);
    printf("\n");
}

/*
 * countOneBits
 * ne yapar: en sağdaki bite bak, 1 se say, sonra sağa kaydır. 0 olana kadar
 * param : value - sayı
 * return: kaç tane 1 var
 */
int countOneBits(unsigned int value)
{
    int count = 0;
    while (value != 0u) {
        if (value & 1u) {
            count++;
        }
        value >>= 1;
    }
    return count;
}

/*
 * setBit
 * ne yapar: n. biti 1 yapar (OR ile mask)
 * param : value - sayı, n - bit pozisyonu (0 = en sağ)
 * return: yeni değer
 */
unsigned int setBit(unsigned int value, int n)
{
    return value | (1u << n);
}

/*
 * clearBit
 * ne yapar: n. biti 0 yapar (AND ile ters mask)
 * param : value - sayı, n - bit pozisyonu
 * return: yeni değer
 */
unsigned int clearBit(unsigned int value, int n)
{
    return value & ~(1u << n);
}

/*
 * toggleBit
 * ne yapar: n. biti tersine çevirir (XOR)
 * param : value - sayı, n - bit pozisyonu
 * return: yeni değer
 */
unsigned int toggleBit(unsigned int value, int n)
{
    return value ^ (1u << n);
}

/* ================= sayı fonksiyonları ================= */

/*
 * isPrime
 * ne yapar: asal mı diye bakar. çiftleri baştan eliyoruz, sonra sadece
 *           tek sayılar ile sqrt(n) e kadar deniyoruz (i*i <= n)
 * param : n - sayı
 * return: asal ise true
 */
bool isPrime(long long n)
{
    bool prime = true;
    long long i;

    if (n < 2) {
        return false;
    }
    if (n % 2 == 0) {
        return n == 2;          // çiftlerden sadece 2 asal
    }
    for (i = 3; i * i <= n; i += 2) {
        if (n % i == 0) {
            prime = false;
            break;              // bölen bulundu, devam etmeye gerek yok
        }
    }
    return prime;
}

/*
 * isPerfect
 * ne yapar: bölenleri çift çift toplar (i ve n/i), toplam n e eşitse perfect
 *           örn 28 = 1+2+4+7+14
 * param : n - sayı
 * return: perfect ise true
 */
bool isPerfect(long long n)
{
    long long sum = 1;          // 1 her sayıyı böler
    long long i;

    if (n < 2) {
        return false;
    }
    for (i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            sum += i;
            if (i != n / i) {   // 6*6 gibi durumda 2 kere eklemesin
                sum += n / i;
            }
        }
    }
    return sum == n;
}

/*
 * isPalindrome
 * ne yapar: sayıyı ters çevir, orijinal ile aynı mı bak. negatifse - yi at
 * param : n - sayı
 * return: palindrome ise true
 */
bool isPalindrome(long long n)
{
    long long original;
    long long reversed = 0;

    if (n < 0) {
        n = -n;
    }
    original = n;
    while (n > 0) {
        reversed = reversed * 10 + n % 10;   // son basamağı ekle
        n /= 10;                             // son basamağı sil
    }
    return reversed == original;
}

/*
 * countDigits
 * ne yapar: basamak sayar. do-while kullandım ki 0 için de 1 dönsün
 * param : n - sayı
 * return: basamak sayısı
 */
int countDigits(long long n)
{
    int count = 0;

    if (n < 0) {
        n = -n;
    }
    do {
        count++;
        n /= 10;
    } while (n > 0);
    return count;
}

/*
 * digitSum
 * ne yapar: % 10 ile son basamağı al topla / 10 ile sil
 * param : n - sayı
 * return: basamaklar toplamı
 */
int digitSum(long long n)
{
    int sum = 0;

    if (n < 0) {
        n = -n;
    }
    while (n > 0) {
        sum += (int)(n % 10);
        n /= 10;
    }
    return sum;
}

/* ================= menu seçenekleri ================= */

/*
 * showTypeSizeTable  (menu 1)
 * ne yapar: tiplerin sizeof değerini ve min/max limitlerini tablo halinde yazar
 *           limitler <climits> ve <cfloat> tan geliyor
 * param : yok
 * return: yok
 */
void showTypeSizeTable(void)
{
    printf("\n%-10s %5s %5s %22s %22s %22s\n",
           "Type", "Bytes", "Bits", "Signed min", "Signed max", "Unsigned max");
    printf("---------------------------------------------------------------"
           "-----------------------------\n");
    printf("%-10s %5zu %5zu %22d %22d %22u\n", "char",
           sizeof(char), sizeof(char) * 8, SCHAR_MIN, SCHAR_MAX, (unsigned)UCHAR_MAX);
    printf("%-10s %5zu %5zu %22d %22d %22u\n", "short",
           sizeof(short), sizeof(short) * 8, SHRT_MIN, SHRT_MAX, (unsigned)USHRT_MAX);
    printf("%-10s %5zu %5zu %22d %22d %22u\n", "int",
           sizeof(int), sizeof(int) * 8, INT_MIN, INT_MAX, UINT_MAX);
    printf("%-10s %5zu %5zu %22ld %22ld %22lu\n", "long",
           sizeof(long), sizeof(long) * 8, LONG_MIN, LONG_MAX, ULONG_MAX);
    printf("%-10s %5zu %5zu %22lld %22lld %22llu\n", "long long",
           sizeof(long long), sizeof(long long) * 8, LLONG_MIN, LLONG_MAX, ULLONG_MAX);
    printf("%-10s %5zu %5zu %22e %22e %22s\n", "float",
           sizeof(float), sizeof(float) * 8, -FLT_MAX, FLT_MAX, "N/A");
    printf("%-10s %5zu %5zu %22e %22e %22s\n", "double",
           sizeof(double), sizeof(double) * 8, -DBL_MAX, DBL_MAX, "N/A");
    printf("\nNotes: the minimum of every unsigned type is 0.\n");
    printf("       float/double have no unsigned version; smallest positive\n");
    printf("       normalized values: FLT_MIN = %e, DBL_MIN = %e\n", FLT_MIN, DBL_MIN);
}

/*
 * analyzeNumber  (menu 2)
 * ne yapar: sayı alıp tek/çift, işaret, asal, perfect, palindrome,
 *           basamak sayısı ve toplamını yazar
 * param : yok
 * return: yok
 */
void analyzeNumber(void)
{
    int n = readInt("Number: ");
    long long v = n;            // INT_MIN de -n taşmasın diye long long

    printf("Odd/Even   : %s\n", (n % 2 == 0) ? "Even" : "Odd");
    printf("Sign       : %s\n", n > 0 ? "Positive" : (n < 0 ? "Negative" : "Zero"));
    printf("Prime      : %s\n", isPrime(v) ? "Yes" : "No");
    printf("Perfect    : %s\n", isPerfect(v) ? "Yes" : "No");
    printf("Palindrome : %s\n", isPalindrome(v) ? "Yes" : "No");
    printf("Digits     : %d\n", countDigits(v));
    printf("Digit sum  : %d\n", digitSum(v));
}

/*
 * convertBase  (menu 3)
 * ne yapar: pozitif sayıyı base 2, 8, 16 da yazar
 *           base 2 printBinary ile (>> ve &), 8 ve 16 printf %o %X
 * param : yok
 * return: yok
 */
void convertBase(void)
{
    int n = readIntInRange("Number: ", 1, INT_MAX);

    printf("Base 2 : ");
    printBinary((unsigned int)n, false);
    printf("\n");
    printf("Base 8 : %o\n", (unsigned int)n);
    printf("Base 16: %X\n", (unsigned int)n);
}

/*
 * bitOperations  (menu 4)
 * ne yapar: a ve b için & | ^ ~ << >> sonuçlarını decimal + binary yazar,
 *           a daki 1 leri sayar, n. biti set/clear/toggle yapar
 * param : yok
 * return: yok
 */
void bitOperations(void)
{
    int a = readInt("First integer  (a): ");
    int b = readInt("Second integer (b): ");
    int s = readIntInRange("Shift amount   (s, 0-31): ", 0, INT_BITS - 1);
    unsigned int ua = (unsigned int)a;
    unsigned int ub = (unsigned int)b;
    char label[32];
    int n;

    printf("\n%-12s   %11s  %s\n", "Operation", "Decimal", "Binary (32 bit)");
    printBitRow("a", ua);
    printBitRow("b", ub);
    printBitRow("a & b", ua & ub);
    printBitRow("a | b", ua | ub);
    printBitRow("a ^ b", ua ^ ub);
    printBitRow("~a", ~ua);
    // negatif int i sola kaydırmak undefined, o yüzden unsigned ile yaptım
    snprintf(label, sizeof(label), "a << %d", s);
    printBitRow(label, ua << s);
    // signed >> işaret bitini koruyor (arithmetic shift)
    snprintf(label, sizeof(label), "a >> %d", s);
    printBitRow(label, (unsigned int)(a >> s));

    printf("\nNumber of 1 bits in a: %d\n", countOneBits(ua));

    n = readIntInRange("Bit position n (0-31): ", 0, INT_BITS - 1);
    snprintf(label, sizeof(label), "set bit %d", n);
    printBitRow(label, setBit(ua, n));
    snprintf(label, sizeof(label), "clear bit %d", n);
    printBitRow(label, clearBit(ua, n));
    snprintf(label, sizeof(label), "toggle bit %d", n);
    printBitRow(label, toggleBit(ua, n));
}

/*
 * overflowExperiment  (menu 5)
 * ne yapar: INT_MAX + 1 ve unsigned 0 - 1 de ne oluyor onu gösterir
 * param : yok
 * return: yok
 */
void overflowExperiment(void)
{
    int maxInt = INT_MAX;
    unsigned int u = 0u;

    // signed overflow C++ da undefined behavior, direkt maxInt + 1 yazmadım.
    // unsigned da toplayıp int e geri çevirdim. sonuç: 0111..1 + 1 = 1000..0
    // yani sign bit 1 oluyor ve sayı INT_MIN e dönüyor (wrap around)
    int wrapped = (int)((unsigned int)maxInt + 1u);

    printf("\n--- int overflow ---\n");
    printBitRow("INT_MAX", (unsigned int)maxInt);
    printBitRow("INT_MAX + 1", (unsigned int)wrapped);
    printf("Result: %d + 1 = %d (wraps to INT_MIN = %d)\n", maxInt, wrapped, INT_MIN);

    // unsigned da bu tanımlı: mod 2^32 çalışıyor, 0 - 1 = 2^32 - 1 = UINT_MAX
    // bütün bitler 1 oluyor
    u = u - 1u;
    printf("\n--- unsigned int underflow ---\n");
    printf("0u - 1 = %u (UINT_MAX = %u)\n", u, UINT_MAX);
    printf("Binary : ");
    printBinary(u, true);
    printf("\n");
}

/*
 * divisionAndConversion  (menu 6)
 * ne yapar: 7/2, 7.0/2, (double)7/2, 7%2, -7/2, -7%2 sonuçlarını
 *           tek satır açıklama ile yazar
 * param : yok
 * return: yok
 */
void divisionAndConversion(void)
{
    printf("\n");
    printf("7 / 2         = %-5d -> both ints: integer division, fraction is discarded\n", 7 / 2);
    printf("7.0 / 2       = %-5.2f -> 7.0 is double, 2 is converted to double: real division\n", 7.0 / 2);
    printf("(double)7 / 2 = %-5.2f -> cast has higher precedence than /, so real division\n", (double)7 / 2);
    printf("7 %% 2         = %-5d -> remainder of 7 / 2 (7 = 2*3 + 1)\n", 7 % 2);
    printf("-7 / 2        = %-5d -> truncation toward zero: -3.5 becomes -3, not -4\n", -7 / 2);
    printf("-7 %% 2        = %-5d -> remainder has the sign of the dividend: -7 = 2*(-3) + (-1)\n", -7 % 2);
}
