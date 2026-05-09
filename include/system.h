#ifndef SYSTEM_H
#define SYSTEM_H

#include "graph.h"
#include "hash.h"

// Tüm lojistik sistemini tek bir çatı altında toplayan Ana Yapı (Hibrit Katman)
typedef struct LogisticsSystem {
    Graph* graph;
    HashTable* hashTable;
} LogisticsSystem;

// --- Sistem Entegrasyon Fonksiyonları ---
LogisticsSystem* createSystem();
void addCityToSystem(LogisticsSystem* sys, const char* cityName);
void addRouteToSystem(LogisticsSystem* sys, int srcIndex, int destIndex, int distance);
void addPackageToSystem(LogisticsSystem* sys, long long trackingNumber, int destIndex, const char* content);

// Ödevin yıldızı: Hash ve Graf'ı birleştiren hibrit sorgu fonksiyonu
void queryPackageAndRoute(LogisticsSystem* sys, long long trackingNumber, int startCityIndex);

// Bellek sızıntılarını önlemek için temizlik fonksiyonu (Ekstra puan getirir)
void cleanupSystem(LogisticsSystem* sys);

#endif // SYSTEM_H