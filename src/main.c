#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/system.h"

// C'de scanf kullanırken bellekte kalan "Enter (\n)" karakterini temizlemek için yardımcı fonksiyon
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main() {
    LogisticsSystem* sys = createSystem();
    int choice;

    printf("=========================================\n");
    printf("   LOJIGRAF - DINAMIK YONETIM PANELI\n");
    printf("=========================================\n\n");

    // --- OTOMATİK YÜKLENEN VERİLER (Zaman Tasarrufu İçin) ---
    printf(">>> SISTEM BASLATILIYOR: Varsayilan 3 veri seti yukleniyor...\n");

    printf("\n[Sistem] Sehirler ekleniyor...\n");
    addCityToSystem(sys, "Istanbul"); // Indeks: 0
    printf(" -> Istanbul eklendi (Indeks: 0)\n");
    addCityToSystem(sys, "Ankara");   // Indeks: 1
    printf(" -> Ankara eklendi (Indeks: 1)\n");
    addCityToSystem(sys, "Izmir");    // Indeks: 2
    printf(" -> Izmir eklendi (Indeks: 2)\n");

    printf("\n[Sistem] Rotalar ciziliyor...\n");
    addRouteToSystem(sys, 0, 1, 450); // Istanbul <-> Ankara
    printf(" -> Istanbul <-> Ankara arasi yol baglandi (450 km)\n");
    addRouteToSystem(sys, 1, 2, 580); // Ankara <-> Izmir
    printf(" -> Ankara <-> Izmir arasi yol baglandi (580 km)\n");

    printf("\n[Sistem] Kargolar Hash Tablosuna isleniyor...\n");
    // h(100) = 3. indekse yerleşir
    addPackageToSystem(sys, 100, 1, "Elektronik");
    // h(101) = 10. indekse yerleşir
    addPackageToSystem(sys, 101, 0, "Tekstil");
    // h(105) = 18. indekse yerleşir
    addPackageToSystem(sys, 105, 2, "Evrak");

    printf("\n>>> Basarili: 3 Sehir, Rotalar ve 3 Kargo RAM'e islendi.\n");
    printf("-----------------------------------------\n");

    // --- DİNAMİK ETKİLEŞİM MENÜSÜ ---
    do {
        printf("\n--- ISLEM MENUSU ---\n");
        printf("1. Yeni Sehir Ekle\n");
        printf("2. Iki Sehir Arasina Rota Ciz\n");
        printf("3. Sisteme Yeni Kargo Paketi Gir (Cakisma Testi Icin)\n");
        printf("4. Sistem Durumunu Goster (Graf ve Hash Tablosu)\n");
        printf("5. Kargo Sorgula ve Rota Bul (Hibrit Islem)\n");
        printf("0. Sistemi Kapat ve Bellekleri Temizle\n");
        printf("Seciminiz: ");

        if (scanf("%d", &choice) != 1) {
            printf("Hatali giris! Lutfen bir sayi girin.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch(choice) {
            case 1: {
                char cityName[50];
                printf("Eklenecek sehrin adi: ");
                scanf("%49s", cityName);
                clearInputBuffer();
                int index = sys->graph->numCities;
                addCityToSystem(sys, cityName);
                printf("[Basarili] %s eklendi. (Indeksi: %d)\n", cityName, index);
                break;
            }
            case 2: {
                int src, dest, dist;
                printf("Baslangic Sehrinin Indeksi: ");
                scanf("%d", &src);
                printf("Hedef Sehrin Indeksi: ");
                scanf("%d", &dest);
                printf("Mesafe (km): ");
                scanf("%d", &dist);
                addRouteToSystem(sys, src, dest, dist);
                printf("[Basarili] %d ve %d indeksli sehirler arasina %d km rota eklendi.\n", src, dest, dist);
                break;
            }
            case 3: {
                long long trackNo;
                int destIndex;
                char content[50];
                printf("Kargo Takip No (Sayisal): ");
                scanf("%lld", &trackNo);
                printf("Gidecegi Sehrin Indeksi: ");
                scanf("%d", &destIndex);
                printf("Kargo Icerigi (Orn: Gida): ");
                scanf("%49s", content);
                addPackageToSystem(sys, trackNo, destIndex, content);
                break;
            }
            case 4:
                printGraph(sys->graph);
                printHashTable(sys->hashTable);
                break;
            case 5: {
                long long trackNo;
                int startIndex;
                printf("Aranacak Kargo Takip No: ");
                scanf("%lld", &trackNo);
                printf("Sorgunun Baslayacagi Merkez Sehrin Indeksi: ");
                scanf("%d", &startIndex);
                queryPackageAndRoute(sys, trackNo, startIndex);
                break;
            }
            case 0:
                printf("\nSistem kapatiliyor. Bellek (RAM) temizleniyor...\n");
                break;
            default:
                printf("\nGecersiz secim! Lutfen 0-5 arasi bir rakam giriniz.\n");
        }
    } while(choice != 0);

    cleanupSystem(sys);
    printf("Iyi gunler dileriz!\n");
    return 0;
}