#ifndef HASH_H
#define HASH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define TABLE_SIZE 20 // Çakışmaları (collision) gözlemleyebilmek için kapasiteyi bilerek küçük tutuyoruz

// Kargo/Paket Yapısı
typedef struct Package {
    long long trackingNumber; // Kargo takip numarası (Anahtar/Key değerimiz)
    int destinationCityIndex; // Paketin gideceği şehrin Graf'taki indeksi (Sistemlerin birleştiği yer)
    char content[50];         // Kargo içeriği (Örn: "Elektronik", "Evrak")
    bool isOccupied;          // Açık adresleme (Open Addressing) için bu slotun dolu olup olmadığını tutar
} Package;

// Hash Tablosu Yapısı
typedef struct HashTable {
    Package table[TABLE_SIZE]; // Açık adresleme kullandığımız için linked list yerine tek bir array (dizi) kullanıyoruz
} HashTable;

// --- Fonksiyon Prototipleri ---
HashTable* createHashTable();
int hashFunctionTypeA(long long trackingNumber);
void insertPackage(HashTable* ht, long long trackingNumber, int destIndex, const char* content);
int searchPackage(HashTable* ht, long long trackingNumber);
void printHashTable(HashTable* ht);

#endif // HASH_H