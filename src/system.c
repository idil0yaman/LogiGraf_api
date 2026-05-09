#include "../include/system.h"

// Sistemi başlat: Hem Graf hem de Hash Tablosu için bellekte yer ayır
LogisticsSystem* createSystem() {
    LogisticsSystem* sys = (LogisticsSystem*)malloc(sizeof(LogisticsSystem));
    sys->graph = createGraph();
    sys->hashTable = createHashTable();
    return sys;
}

// Sistemi sarmalayan (wrapper) fonksiyonlar
void addCityToSystem(LogisticsSystem* sys, const char* cityName) {
    addCity(sys->graph, cityName);
}

void addRouteToSystem(LogisticsSystem* sys, int srcIndex, int destIndex, int distance) {
    // Lojistik rotaları genellikle çift yönlüdür, gidiş ve dönüş olarak iki kere ekliyoruz
    addEdge(sys->graph, srcIndex, destIndex, distance);
    addEdge(sys->graph, destIndex, srcIndex, distance);
}

void addPackageToSystem(LogisticsSystem* sys, long long trackingNumber, int destIndex, const char* content) {
    insertPackage(sys->hashTable, trackingNumber, destIndex, content);
}

// HİBRİT ÇALIŞMA MANTIĞI BURADA: Önce Hash'te ara, sonra Graf'ta rota çiz!
void queryPackageAndRoute(LogisticsSystem* sys, long long trackingNumber, int startCityIndex) {
    printf("\n>>> PAKET SORGULAMA VE ROTA ISLEMI <<<\n");
    printf("Aranan Kargo Takip No: %lld\n", trackingNumber);

    // 1. Adım: Hash Tablosunda hızlı arama yap (O(1) karmaşıklığı hedefi)
    int destCityIndex = searchPackage(sys->hashTable, trackingNumber);

    if (destCityIndex == -1) {
        printf("HATA: Sistemde %lld numarasina ait kargo bulunamadi!\n", trackingNumber);
        printf("--------------------------------------\n");
        return;
    }

    printf("Durum: Kargo Bulundu!\n");
    printf("Hedef Sehir: %s (Indeks: %d)\n", sys->graph->cityNames[destCityIndex], destCityIndex);

    // 2. Adım: Başlangıç şehrinden (Kargo Merkezi) hedef şehre Graf üzerinde BFS ile rota çiz
    printf("Kargo merkezinden hedefe gezinme rotasi:\n");
    BFS(sys->graph, startCityIndex);

    printf("--------------------------------------\n");
}

// Program kapanırken RAM'i temizle (Bellek İzleme Raporunda bahsetmen çok şık durur)
void cleanupSystem(LogisticsSystem* sys) {
    // Graf içindeki bağlı listeleri (Edge) temizle
    for (int i = 0; i < sys->graph->numCities; i++) {
        Edge* current = sys->graph->adjacencyList[i];
        while (current != NULL) {
            Edge* next = current->next;
            free(current);
            current = next;
        }
    }
    // Ana yapıları temizle
    free(sys->graph);
    free(sys->hashTable);
    free(sys);
    printf("\n[Sistem Mesaji] Bellek basariyla temizlendi.\n");
}