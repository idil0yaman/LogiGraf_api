#include "../include/hash.h"

// Hash tablosunu bellekte oluşturma ve başlangıç değerlerini atama
HashTable* createHashTable() {
    HashTable* ht = (HashTable*)malloc(sizeof(HashTable));
    for (int i = 0; i < TABLE_SIZE; i++) {
        ht->table[i].isOccupied = false; // Başlangıçta tüm slotlar (bölmeler) boş
    }
    return ht;
}

// Tip A Hash Fonksiyonu: h(k) = ((k * 7) + 3) % TABLE_SIZE
int hashFunctionTypeA(long long trackingNumber) {
    return ((trackingNumber * 7) + 3) % TABLE_SIZE;
}

// Hash Tablosuna Paket Ekleme (Açık Adresleme - Linear Probing ile)
void insertPackage(HashTable* ht, long long trackingNumber, int destIndex, const char* content) {
    int index = hashFunctionTypeA(trackingNumber);
    int startIndex = index;

    // Çakışma (Collision) Çözümü: Eğer hedeflenen indeks doluysa, bir sonrakine bak
    while (ht->table[index].isOccupied) {
        printf("Uyari: %d indeksinde cakisina (collision) rastlandi! Yeni yer araniyor...\n", index);
        index = (index + 1) % TABLE_SIZE; // Bir sonraki indekse geç, sona gelirsen başa dön (mod alarak)

        // Tablo tamamen dolduysa ve başa döndüysek sonsuz döngüyü engelle
        if (index == startIndex) {
            printf("Hata: Hash tablosu tamamen dolu!\n");
            return;
        }
    }

    // Boş yer bulundu, verileri yerleştir
    ht->table[index].trackingNumber = trackingNumber;
    ht->table[index].destinationCityIndex = destIndex;
    strcpy(ht->table[index].content, content);
    ht->table[index].isOccupied = true;

    printf("Basarili: %lld numarali paket %d indeksine yerlestirildi.\n", trackingNumber, index);
}

// Paket Arama (Açık Adresleme mantığına uygun arama)
int searchPackage(HashTable* ht, long long trackingNumber) {
    int index = hashFunctionTypeA(trackingNumber);
    int startIndex = index;

    // Slot dolu olduğu sürece aramaya devam et
    while (ht->table[index].isOccupied) {
        if (ht->table[index].trackingNumber == trackingNumber) {
            return ht->table[index].destinationCityIndex; // Paketin gideceği şehrin indeksini döndür
        }
        index = (index + 1) % TABLE_SIZE; // Çakışma yüzünden kaydırılmış olabilir, aramaya devam et

        if (index == startIndex) {
            break; // Tüm tabloyu gezdik ama bulamadık
        }
    }

    return -1; // Paket tabloda yok
}

// Hash tablosunun güncel durumunu ekrana yazdırma
void printHashTable(HashTable* ht) {
    printf("\n--- Hash Tablosu (Kargo Indeksi) ---\n");
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (ht->table[i].isOccupied) {
            printf("[%02d] Kargo No: %lld | Icerik: %-15s | Hedef Sehir Indeksi: %d\n",
                   i, ht->table[i].trackingNumber, ht->table[i].content, ht->table[i].destinationCityIndex);
        } else {
            printf("[%02d] BOS\n", i);
        }
    }
    printf("------------------------------------\n");
}