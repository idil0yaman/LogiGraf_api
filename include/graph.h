#ifndef GRAPH_H
#define GRAPH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_CITY 50 // Sisteme eklenebilecek maksimum şehir sayısı

// 1. Kenar (Yol/Rota) Yapısı: Bir şehirden diğerine giden bağlantıyı temsil eder
typedef struct Edge {
    int targetCityIndex;   // Gidilecek hedefin (şehrin) indeksi
    int distance;          // İki şehir arası mesafe (Lojistik ağırlığı)
    struct Edge* next;     // Aynı şehirden çıkan diğer rotalara bağlanan pointer
} Edge;

// 2. Graf Yapısı: Tüm lojistik ağını tutan ana yapı
typedef struct Graph {
    int numCities;                      // Şu an sistemde kayıtlı olan şehir sayısı
    char cityNames[MAX_CITY][50];       // Şehirlerin isimlerini tutan dizi
    Edge* adjacencyList[MAX_CITY];      // Her şehrin komşularını tutan pointer dizisi (Bağlı liste başları)
    bool visited[MAX_CITY];             // BFS algoritmasında şehrin ziyaret edilip edilmediğini kontrol eder
} Graph;

// --- Temel Graf İşlevleri ---
Graph* createGraph();
int addCity(Graph* g, const char* cityName);
void addEdge(Graph* g, int srcIndex, int destIndex, int distance);
void printGraph(Graph* g);

// --- Senin Numarana Özel Gezinme Algoritması ---
void BFS(Graph* g, int startCityIndex);

#endif // GRAPH_H