// main.cpp
// COMP 205 - Project_1
// menü do-while içinde dönüyor, seçim switch ile. 0 girilince çıkış

#include <cstdio>
#include "analyzer.h"

/*
 * main
 * ne yapar: menüyü gösterir, seçime göre ilgili fonksiyonu çağırır
 * parametre : yok
 * return: 0
 */
int main(void)
{
    int choice;

    do {
        printMenu();
        choice = readInt("Choice: ");

        switch (choice) {
        case 1:
            showTypeSizeTable();
            break;
        case 2:
            analyzeNumber();
            break;
        case 3:
            convertBase();
            break;
        case 4:
            bitOperations();
            break;
        case 5:
            overflowExperiment();
            break;
        case 6:
            divisionAndConversion();
            break;
        case 0:
            printf("Goodbye!\n");
            break;
        default:
            printf("Invalid choice! Please select 0-6.\n");
            break;
        }
    } while (choice != 0);   // 0 gelene kadar devam

    return 0;
}
