# LogiGraf_api
C dili ile geliştirilmiş; şehir rotalarının Graf (BFS) yapısıyla, kargo sorgularının ise Hash Tablosu (Açık Adresleme) ile yönetildiği hibrit lojistik ağı sistemi.
# 🚚 LojiGraf - Hibrit Lojistik Ağı Yönetim Sistemi / Hybrid Logistics Network Management System

[![Language](https://img.shields.io/badge/Language-C-blue.svg)](https://en.wikipedia.org/wiki/C_(programming_language))
[![Build](https://img.shields.io/badge/Build-CMake-green.svg)](https://cmake.org/)

## 🇹🇷 Proje Hakkında (TR)
LojiGraf, şehirlerarası lojistik rotalarının **Graf (Graph)** veri yapısıyla, kargo paket bilgilerinin ise **Hash Tablosu (Hash Table)** ile yönetildiği hibrit bir sistemdir. Bu proje, veri yapıları arasındaki entegrasyonu ve dinamik bellek yönetimini optimize etmek amacıyla geliştirilmiştir.

### ⚙️ Uygulanan Teknikler (Öğrenci No: 1250505004)
Ödev yönergesi doğrultusunda öğrenci numarama özel olarak şu algoritmalar kullanılmıştır:
* **Graf Gezinme:** BFS (Sığ Öncelikli Arama). FIFO mantığıyla çalışan bir Kuyruk (Queue) yapısı entegre edilmiştir.
* **Hash Fonksiyonu:** Tip A. Formül: `h(k) = ((k * 7) + 3) % 20`
* **Çakışma (Collision) Çözümü:** Açık Adresleme - Linear Probing (Doğrusal Yoklama).

---

## 🇺🇸 About the Project (EN)
LojiGraf is a hybrid management system where intercity logistics routes are managed with a **Graph** data structure, and cargo package information is indexed via a **Hash Table**. This project was developed to optimize integration between data structures and demonstrate dynamic memory management.

### ⚙️ Implemented Techniques (Student ID: 1250505004)
According to the assignment guidelines, the following specific algorithms were implemented based on my student ID:
* **Graph Traversal:** BFS (Breadth-First Search). Supported by an integrated Queue (FIFO) structure.
* **Hash Function:** Type A. Formula: `h(k) = ((k * 7) + 3) % 20`
* **Collision Handling:** Open Addressing - Linear Probing.

---

## 📂 Proje Yapısı / Project Structure
Proje, mantıksal katmanlara ayrılmış çoklu dosya yapısındadır:
The project follows a multi-file structure separated into logical layers:

* **/include**: Header files / Başlık dosyaları (`graph.h`, `hash.h`, `system.h`)
* **/src**: Implementation files / Uygulama dosyaları (`main.c`, `graph.c`, `hash.c`, `system.c`)
* **/docs**: Documentation and reports / Rapor ve sunum dosyaları

---

## 🚀 Özellikler / Features
* **Hybrid Search / Hibrit Sorgu:** Hash tablosunda kargo numarasını $O(1)$ hedefiyle arar ve hedef şehre ait rotayı Graf üzerinden BFS ile çizer. (Searches for cargo in the Hash Table and draws the route on the Graph using BFS.)
* **Memory Management / Bellek Yönetimi:** `cleanupSystem()` fonksiyonu ile tüm dinamik düğümler temizlenerek bellek sızıntısı önlenir. (All dynamic nodes are freed to prevent memory leaks.)
* **Dynamic UI / Dinamik Menü:** Kullanıcının çalışma anında veri eklemesine veya sorgu yapmasına olanak tanıyan etkileşimli konsol. (Interactive console for real-time data entry and queries.)

---

## 🛠️ Kurulum / Installation
1. Projeyi klonlayın / Clone the repository:
   ```bash
   git clone [https://github.com/idilyaman/LojiGraf.git](https://github.com/idilyaman/LojiGraf.git)
