// textstat.cpp
// COMP 205 - Project_2
// textstat.h deki fonksiyonların tanımları

#ifdef __APPLE__
// macOS clang sprintf icin deprecated uyarisi veriyor, linux g++ da yok
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
#endif

#include <cstdio>
#include <cstring>
#include "textstat.h"

/* ================= string yardımcıları ================= */

/*
 * to_lower
 * ne yapar: büyük harfse küçük harfe çevirir, değilse aynen döner
 *           ('A' ile 'a' arası fark 32, ASCII tablosundan)
 * parametre: c - karakter
 * return   : küçük harf hali
 */
char to_lower(char c)
{
    if (c >= 'A' && c <= 'Z') {
        return (char)(c + ('a' - 'A'));
    }
    return c;
}

/*
 * isLetter
 * ne yapar: karakter ingilizce harf mi ona bakar
 * parametre: c - karakter
 * return   : harfse true
 */
bool isLetter(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

/*
 * isSpaceChar
 * ne yapar: boşluk, tab, satır sonu gibi ayırıcı mı diye bakar
 * parametre: c - karakter
 * return   : boşluk karakteriyse true
 */
bool isSpaceChar(char c)
{
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\v' || c == '\f';
}

/*
 * toLowerString
 * ne yapar: src nin küçük harfli kopyasını dest e yazar.
 *           destSize - 1 karakterden fazla yazmıyor, sonuna hep '\0' koyuyor
 * parametre: dest - hedef dizi, src - kaynak string, destSize - dest in boyutu
 * return   : yok
 */
void toLowerString(char *dest, const char *src, int destSize)
{
    int i = 0;
    while (src[i] != '\0' && i < destSize - 1) {
        dest[i] = to_lower(src[i]);
        i++;
    }
    dest[i] = '\0';
}

/*
 * compareIgnoreCase
 * ne yapar: iki stringi harf büyüklüğüne bakmadan karşılaştırır
 * parametre: a, b - karşılaştırılacak stringler
 * return   : eşitse 0, a önce geliyorsa negatif, sonra geliyorsa pozitif
 */
int compareIgnoreCase(const char *a, const char *b)
{
    while (*a != '\0' && *b != '\0') {
        char ca = to_lower(*a);
        char cb = to_lower(*b);
        if (ca != cb) {
            return ca - cb;
        }
        a++;
        b++;
    }
    return to_lower(*a) - to_lower(*b);
}

/*
 * appendSafe
 * ne yapar: önce yer var mı kontrol ediyor, varsa strcat ile ekliyor.
 *           kontrolsüz strcat buffer overflow yapabilir, o yüzden böyle
 * parametre: dest - eklenecek dizi, destSize - dest in boyutu, src - eklenecek yazı
 * return   : eklendiyse true, yer yoksa false (dest değişmez)
 */
bool appendSafe(char *dest, int destSize, const char *src)
{
    if ((int)(strlen(dest) + strlen(src)) >= destSize) {
        return false;
    }
    strcat(dest, src);
    return true;
}

/* ================= kelime tablosu ================= */

/*
 * findWord
 * ne yapar: words tablosunda kelimeyi lineer arar (kelimeler zaten küçük harf)
 * parametre: words - kelime tablosu, numWords - tablodaki kelime sayısı,
 *            word - aranan kelime
 * return   : bulunduysa index, yoksa -1
 */
int findWord(char words[][MAX_WORD_LEN], int numWords, const char *word)
{
    int i;
    for (i = 0; i < numWords; i++) {
        if (strcmp(words[i], word) == 0) {
            return i;
        }
    }
    return -1;
}

/*
 * addWord
 * ne yapar: kelime varsa sayısını 1 arttırır, yoksa sona ekler.
 *           tablo doluysa (MAX_WORDS) eklemez, false döner -> program çökmüyor
 * parametre: words - kelime tablosu, counts - paralel sayaç dizisi,
 *            numWords - kelime sayısı (pointer, burda güncelleniyor),
 *            word - eklenecek kelime (MAX_WORD_LEN den kısa olmalı)
 * return   : başarılıysa true, tablo doluysa false
 */
bool addWord(char words[][MAX_WORD_LEN], int counts[], int *numWords, const char *word)
{
    int idx = findWord(words, *numWords, word);

    if (idx >= 0) {
        counts[idx]++;
        return true;
    }
    if (*numWords >= MAX_WORDS) {
        return false;                       // yer yok
    }
    strcpy(words[*numWords], word);         // word en fazla 31 karakter, sığıyor
    counts[*numWords] = 1;
    (*numWords)++;
    return true;
}

/*
 * sortByFrequency
 * ne yapar: insertion sort ile sayısı çok olan başa gelecek şekilde sıralar.
 *           sayılar eşitse alfabetik sıraya göre. words ve counts beraber taşınıyor
 * parametre: words - kelime tablosu, counts - sayaçlar, n - eleman sayısı
 * return   : yok
 */
void sortByFrequency(char words[][MAX_WORD_LEN], int counts[], int n)
{
    int i, j;
    char keyWord[MAX_WORD_LEN];
    int keyCount;

    for (i = 1; i < n; i++) {
        strcpy(keyWord, words[i]);
        keyCount = counts[i];
        j = i - 1;

        // key den küçük olanları bir sağa kaydır
        while (j >= 0 && (counts[j] < keyCount ||
                          (counts[j] == keyCount && strcmp(words[j], keyWord) > 0))) {
            strcpy(words[j + 1], words[j]);
            counts[j + 1] = counts[j];
            j--;
        }
        strcpy(words[j + 1], keyWord);
        counts[j + 1] = keyCount;
    }
}

/* ================= seçenekler ================= */

/*
 * printUsage
 * ne yapar: yanlış kullanımda kullanım mesajını stderr e yazar
 * parametre: prog - program adı (argv[0])
 * return   : yok
 */
void printUsage(const char *prog)
{
    fprintf(stderr, "Usage:\n");
    fprintf(stderr, "  %s <file> -c                # character, word and line counts\n", prog);
    fprintf(stderr, "  %s <file> -f <word>         # lines containing the word\n", prog);
    fprintf(stderr, "  %s <file> -t <N>            # the N most frequent words (1-%d)\n", prog, MAX_TOP);
    fprintf(stderr, "  %s <file> -r <old> <new>    # replace a word and print\n", prog);
    fprintf(stderr, "  %s <file> -h                # letter frequency histogram\n", prog);
}

/*
 * countStats  (-c)
 * ne yapar: satır, kelime ve karakter sayar (wc gibi).
 *           kelime = boşluklarla ayrılmış her parça. inWord satırlar arasında
 *           korunuyor, çok uzun satır parça parça gelse de doğru sayıyor
 * parametre: fp - açık dosya
 * return   : yok
 */
void countStats(FILE *fp)
{
    char line[MAX_LINE];
    long lines = 0, words = 0, chars = 0;
    bool inWord = false;
    char last = '\n';
    int i;

    while (fgets(line, MAX_LINE, fp) != NULL) {
        for (i = 0; line[i] != '\0'; i++) {
            chars++;
            if (line[i] == '\n') {
                lines++;
            }
            if (isSpaceChar(line[i])) {
                inWord = false;
            } else if (!inWord) {           // yeni kelime başladı
                words++;
                inWord = true;
            }
            last = line[i];
        }
    }
    if (chars > 0 && last != '\n') {        // son satırda '\n' yoksa onu da say
        lines++;
    }
    printf("Lines: %ld  Words: %ld  Characters: %ld\n", lines, words, chars);
}

/*
 * findLines  (-f)
 * ne yapar: kelimenin geçtiği satırları satır numarası ve konumuyla yazar.
 *           strstr ile arıyoruz, pozisyon = strstr nin döndürdüğü pointer - satır başı.
 *           büyük/küçük harf farketmesin diye satırın küçük harfli kopyasında arıyorum
 * parametre: fp - açık dosya, word - aranan kelime
 * return   : yok
 */
void findLines(FILE *fp, const char *word)
{
    char line[MAX_LINE];
    char lower[MAX_LINE];
    char key[MAX_WORD_LEN];
    int lineNo = 0;
    int found = 0;
    bool newLine = true;

    toLowerString(key, word, MAX_WORD_LEN);

    while (fgets(line, MAX_LINE, fp) != NULL) {
        char *nl;
        char *p;

        if (newLine) {                      // satır uzunsa fgets parça parça okur,
            lineNo++;                       // numarayı sadece yeni satırda arttır
        }
        nl = strchr(line, '\n');
        newLine = (nl != NULL);
        if (nl != NULL) {
            *nl = '\0';                     // '\n' yi sil
        }

        toLowerString(lower, line, MAX_LINE);
        p = strstr(lower, key);
        if (p != NULL) {
            int pos = (int)(p - lower);     // pointer farkı = satır başından index
            printf("Line %d (pos %d): %s\n", lineNo, pos, line);
            found++;
        }
    }

    if (found == 0) {
        printf("\"%s\" was not found.\n", word);
    } else {
        printf("\n%d line(s) contain \"%s\".\n", found, word);
    }
}

/*
 * topWords  (-t)
 * ne yapar: dosyadaki kelimeleri sayar, sıralar ve en sık geçen n tanesini yazar.
 *           kelime = arka arkaya gelen harfler, hepsi küçük harfe çevriliyor.
 *           31 karakterden uzun kelimeler kesiliyor
 * parametre: fp - açık dosya, n - kaç kelime gösterilecek (1-50)
 * return   : yok
 */
void topWords(FILE *fp, int n)
{
    char words[MAX_WORDS][MAX_WORD_LEN];    // 2D dizi, kelimeler
    int counts[MAX_WORDS];                  // paralel dizi, sayılar
    int numWords = 0;
    bool warned = false;
    char line[MAX_LINE];
    char word[MAX_WORD_LEN];
    int i, len;

    while (fgets(line, MAX_LINE, fp) != NULL) {
        i = 0;
        while (line[i] != '\0') {
            if (isLetter(line[i])) {
                len = 0;
                while (isLetter(line[i])) {
                    if (len < MAX_WORD_LEN - 1) {     // bounds check
                        word[len++] = to_lower(line[i]);
                    }
                    i++;
                }
                word[len] = '\0';

                if (!addWord(words, counts, &numWords, word) && !warned) {
                    printf("Warning: word table is full (%d words), "
                           "new words are ignored.\n", MAX_WORDS);
                    warned = true;
                }
            } else {
                i++;
            }
        }
    }

    if (numWords == 0) {
        printf("No words found.\n");
        return;
    }

    sortByFrequency(words, counts, numWords);

    if (n > numWords) {
        printf("(file has only %d distinct words)\n", numWords);
        n = numWords;
    }
    for (i = 0; i < n; i++) {
        printf("%2d. %-15s %5d\n", i + 1, words[i], counts[i]);
    }
}

/*
 * replaceWord  (-r)
 * ne yapar: her satırı kelime kelime gezer, oldWord a eşit olanları
 *           (büyük/küçük farketmez) newWord ile değiştirip ekrana basar.
 *           sadece tam uyan kelimeler değişiyor ("cat" -> "category" değişmez)
 * parametre: fp - açık dosya, oldWord - eski kelime, newWord - yeni kelime
 * return   : yok
 */
void replaceWord(FILE *fp, const char *oldWord, const char *newWord)
{
    char line[MAX_LINE];
    char out[MAX_LINE * 2];                 // yeni kelime uzunsa satır uzayabilir
    char token[MAX_LINE];
    char single[2] = {'\0', '\0'};
    int replaced = 0;
    bool truncated = false;
    int i, len;

    while (fgets(line, MAX_LINE, fp) != NULL) {
        out[0] = '\0';
        i = 0;
        while (line[i] != '\0') {
            if (isLetter(line[i])) {
                len = 0;
                while (isLetter(line[i])) {     // sözcügü topla
                    token[len++] = line[i++];
                }
                token[len] = '\0';

                if (compareIgnoreCase(token, oldWord) == 0) {
                    if (!appendSafe(out, (int)sizeof(out), newWord)) {
                        truncated = true;
                    }
                    replaced++;
                } else if (!appendSafe(out, (int)sizeof(out), token)) {
                    truncated = true;
                }
            } else {
                single[0] = line[i++];          // harf olmayanı aynen ekle
                if (!appendSafe(out, (int)sizeof(out), single)) {
                    truncated = true;
                }
            }
        }
        printf("%s", out);
    }

    printf("\n--- %d replacement(s) ---\n", replaced);
    if (truncated) {
        printf("Warning: some lines were too long and got truncated.\n");
    }
}

/*
 * letterHistogram  (-h)
 * ne yapar: 26 elemanlı dizide harfleri sayar (büyük/küçük aynı),
 *           her harf için yatay * çubuğu çizer. satırlar sprintf ile oluşturuluyor.
 *           en fazla geçen harf HIST_WIDTH den fazlaysa çubuklar ölçekleniyor
 * parametre: fp - açık dosya
 * return   : yok
 */
void letterHistogram(FILE *fp)
{
    int counts[ALPHABET] = {0};
    char line[MAX_LINE];
    char bar[HIST_WIDTH + 1];
    char row[HIST_WIDTH + 64];
    int maxCount = 0;
    int i, k, stars;

    while (fgets(line, MAX_LINE, fp) != NULL) {
        for (i = 0; line[i] != '\0'; i++) {
            if (isLetter(line[i])) {
                counts[to_lower(line[i]) - 'a']++;   // 'a' -> 0, 'b' -> 1 ...
            }
        }
    }

    for (i = 0; i < ALPHABET; i++) {
        if (counts[i] > maxCount) {
            maxCount = counts[i];
        }
    }
    if (maxCount == 0) {
        printf("No letters found.\n");
        return;
    }

    for (i = 0; i < ALPHABET; i++) {
        stars = counts[i];
        if (maxCount > HIST_WIDTH) {                 // çok uzunsa ölçekle
            stars = (int)((long)counts[i] * HIST_WIDTH / maxCount);
            if (counts[i] > 0 && stars == 0) {
                stars = 1;                           // az da olsa görünsün
            }
        }
        for (k = 0; k < stars; k++) {
            bar[k] = '*';
        }
        bar[stars] = '\0';

        sprintf(row, "%c %6d | %s", 'a' + i, counts[i], bar);
        printf("%s\n", row);
    }
    if (maxCount > HIST_WIDTH) {
        printf("(scaled: longest bar = %d letters)\n", maxCount);
    }
}
