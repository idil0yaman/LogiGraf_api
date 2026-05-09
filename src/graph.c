#include "../include/graph.h"

// Graf yapısını RAM'de oluşturma ve başlangıç değerlerini atama
Graph* createGraph() {
    Graph* g = (Graph*)malloc(sizeof(Graph));
    g->numCities = 0;
    for (int i = 0; i < MAX_CITY; i++) {
        g->adjacencyList[i] = NULL;
        g->visited[i] = false;
    }
    return g;
}

// Sisteme yeni bir şehir ekleme (Graf üzerindeki Düğüm/Node)
int addCity(Graph* g, const char* cityName) {
    if (g->numCities >= MAX_CITY) {
        printf("Hata: Maksimum sehir kapasitesine ulasildi!\n");
        return -1;
    }
    int index = g->numCities;
    strcpy(g->cityNames[index], cityName);
    g->numCities++;
    return index; // Eklenen şehrin indeksini yolları bağlarken kullanmak için döndürüyoruz
}

// İki şehir arasına yol (Kenar/Edge) ekleme
void addEdge(Graph* g, int srcIndex, int destIndex, int distance) {
    // Yeni bir yol için RAM'de bellek ayır (Bellek İzleme Raporu için önemli kısım)
    Edge* newEdge = (Edge*)malloc(sizeof(Edge));
    newEdge->targetCityIndex = destIndex;
    newEdge->distance = distance;

    // Başa ekleme mantığı (Bağlı listelerde en hızlı ekleme yöntemidir)
    newEdge->next = g->adjacencyList[srcIndex];
    g->adjacencyList[srcIndex] = newEdge;

    // Not: Lojistikte yollar genellikle çift yönlüdür. Ana programda bu fonksiyonu
    // addEdge(g, A, B, mesafe) ve addEdge(g, B, A, mesafe) olarak iki kez çağıracağız.
}

// Grafı ekrana yazdırma (Sistemin doğru çalışıp çalışmadığını test etmek için)
void printGraph(Graph* g) {
    printf("\n--- Lojistik Agi Baglantilari ---\n");
    for (int i = 0; i < g->numCities; i++) {
        printf("%s sehrinden cikan yollar: ", g->cityNames[i]);
        Edge* temp = g->adjacencyList[i];
        while (temp != NULL) {
            printf("-> %s (%d km) ", g->cityNames[temp->targetCityIndex], temp->distance);
            temp = temp->next;
        }
        printf("\n");
    }
    printf("---------------------------------\n");
}

// Senin numarana özel gezinme algoritması: BFS (Sığ Öncelikli Arama)
void BFS(Graph* g, int startCityIndex) {
    // BFS için standart bir Kuyruk (Queue) yapısı oluşturuyoruz
    int queue[MAX_CITY];
    int front = 0, rear = 0;

    // Aramadan önce visited (ziyaret edildi) dizisini sıfırlayalım
    for (int i = 0; i < g->numCities; i++) {
        g->visited[i] = false;
    }

    // Başlangıç şehrini kuyruğa ekle ve ziyaret edildi olarak işaretle
    queue[rear++] = startCityIndex;
    g->visited[startCityIndex] = true;

    printf("\nBFS Gezinme Rotasi (Baslangic: %s): ", g->cityNames[startCityIndex]);

    while (front < rear) {
        // Kuyruktan ilk sıradaki şehri çıkar (Dequeue)
        int currentCity = queue[front++];
        printf("%s ", g->cityNames[currentCity]);

        // Çıkarılan şehrin komşularını kontrol et
        Edge* temp = g->adjacencyList[currentCity];
        while (temp != NULL) {
            int adjCity = temp->targetCityIndex;
            // Eğer komşu şehre daha önce gidilmediyse kuyruğa ekle
            if (!g->visited[adjCity]) {
                queue[rear++] = adjCity;
                g->visited[adjCity] = true; // Tekrar eklenmesini önlemek için anında işaretle
            }
            temp = temp->next;
        }
    }
    printf("\n");
}