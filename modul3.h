#ifndef MODUL3_H
#define MODUL3_H

#include <iostream>
#include <string>
#include <limits>
#include <chrono>
#include "modul1.h"

using namespace std;

// Dizi uzerinde siralama ve arama islemleri icin kitap kayit yapisi
struct KitapDiziElemani {
    int id;
    string kitapAdi;
    string yazarAdi;
    int sayfaSayisi;
};

// ==================== YARDIMCI DIZI FONKSIYONLARI ====================

// Bagli listedeki toplam kitap sayisini dondurur
int modul3KitapSayisiniGetir() {
    int sayac = 0;
    Kitap* gecici = kitapBas;
    while (gecici != nullptr) {
        sayac++;
        gecici = gecici->next;
    }
    return sayac;
}

// Bagli listedeki verileri (veya liste bossa ornek verileri) dinamik diziye aktarir
KitapDiziElemani* modul3VeriHazirla(int& boyut, bool& ornekKullanildi) {
    boyut = modul3KitapSayisiniGetir();

    if (boyut > 0) {
        ornekKullanildi = false;
        KitapDiziElemani* dizi = new KitapDiziElemani[boyut];
        Kitap* gecici = kitapBas;
        int i = 0;

        while (gecici != nullptr && i < boyut) {
            dizi[i].id = gecici->id;
            dizi[i].kitapAdi = gecici->kitapAdi;
            dizi[i].yazarAdi = gecici->yazarAdi;
            dizi[i].sayfaSayisi = gecici->sayfaSayisi;
            gecici = gecici->next;
            i++;
        }
        return dizi;
    }

    // Modul 1 katalogu henuz bos ise algoritmalarin test edilebilmesi icin ornek veri olustur
    ornekKullanildi = true;
    boyut = 5;
    KitapDiziElemani* dizi = new KitapDiziElemani[boyut];
    dizi[0] = {104, "Kuyucakli Yusuf", "Sabahattin Ali", 221};
    dizi[1] = {101, "Suc ve Ceza", "Dostoyevski", 687};
    dizi[2] = {105, "Simyaci", "Paulo Coelho", 184};
    dizi[3] = {102, "1984", "George Orwell", 352};
    dizi[4] = {103, "Sefiller", "Victor Hugo", 1463};
    return dizi;
}

// Kaynak diziyi hedef yeni bir dinamik diziye kopyalar
KitapDiziElemani* modul3DiziyiKopyala(const KitapDiziElemani* kaynak, int boyut) {
    KitapDiziElemani* kopya = new KitapDiziElemani[boyut];
    for (int i = 0; i < boyut; i++) {
        kopya[i] = kaynak[i];
    }
    return kopya;
}

// Diziyi ekrana yazdirir
void modul3DiziyiYazdir(const KitapDiziElemani* dizi, int boyut, const string& baslik) {
    cout << "\n--- " << baslik << " ---\n";
    for (int i = 0; i < boyut; i++) {
        cout << dizi[i].id << " | " << dizi[i].kitapAdi << " | "
             << dizi[i].yazarAdi << " | " << dizi[i].sayfaSayisi << " sayfa\n";
    }
}

// ==================== SIRALAMA ALGORITMALARI ====================

// 1. Bubble Sort: Sayfa sayisina gore kucukten buyuge siralar - O(n^2)
void bubbleSortSayfa(KitapDiziElemani* dizi, int boyut, long long& karsilastirma, long long& takas) {
    karsilastirma = 0;
    takas = 0;

    for (int i = 0; i < boyut - 1; i++) {
        bool degisimOldu = false;
        for (int j = 0; j < boyut - i - 1; j++) {
            karsilastirma++;
            if (dizi[j].sayfaSayisi > dizi[j + 1].sayfaSayisi) {
                KitapDiziElemani gecici = dizi[j];
                dizi[j] = dizi[j + 1];
                dizi[j + 1] = gecici;
                takas++;
                degisimOldu = true;
            }
        }
        if (!degisimOldu) break;
    }
}

// 2. Insertion Sort: Sayfa sayisina gore kucukten buyuge siralar - O(n^2)
void insertionSortSayfa(KitapDiziElemani* dizi, int boyut, long long& karsilastirma, long long& kaydirma) {
    karsilastirma = 0;
    kaydirma = 0;

    for (int i = 1; i < boyut; i++) {
        KitapDiziElemani anahtar = dizi[i];
        int j = i - 1;

        while (j >= 0) {
            karsilastirma++;
            if (dizi[j].sayfaSayisi > anahtar.sayfaSayisi) {
                dizi[j + 1] = dizi[j];
                kaydirma++;
                j--;
            } else {
                break;
            }
        }
        dizi[j + 1] = anahtar;
    }
}

// 3. Quick Sort Yardimci (Partition) Fonksiyonu: ID'ye gore boler
int quickSortBol(KitapDiziElemani* dizi, int dusuk, int yuksek) {
    int pivot = dizi[yuksek].id;
    int i = dusuk - 1;

    for (int j = dusuk; j < yuksek; j++) {
        if (dizi[j].id < pivot) {
            i++;
            KitapDiziElemani gecici = dizi[i];
            dizi[i] = dizi[j];
            dizi[j] = gecici;
        }
    }
    KitapDiziElemani gecici = dizi[i + 1];
    dizi[i + 1] = dizi[yuksek];
    dizi[yuksek] = gecici;
    return i + 1;
}

// 3. Quick Sort Ana Fonksiyonu: ID'ye gore kucukten buyuge siralar - Ortalama O(n log n)
void quickSortID(KitapDiziElemani* dizi, int dusuk, int yuksek) {
    if (dusuk < yuksek) {
        int pi = quickSortBol(dizi, dusuk, yuksek);
        quickSortID(dizi, dusuk, pi - 1);
        quickSortID(dizi, pi + 1, yuksek);
    }
}

// ==================== ARAMA ALGORITMASI ====================

// 4. Binary Search (Ikili Arama): ID'ye gore sirali dizide arama yapar - O(log n)
int binarySearchID(const KitapDiziElemani* dizi, int boyut, int arananID, int& adimSayisi) {
    int sol = 0;
    int sag = boyut - 1;
    adimSayisi = 0;

    while (sol <= sag) {
        adimSayisi++;
        int orta = sol + (sag - sol) / 2;

        if (dizi[orta].id == arananID) {
            return orta;
        }
        if (dizi[orta].id < arananID) {
            sol = orta + 1;
        } else {
            sag = orta - 1;
        }
    }
    return -1;
}

// ==================== ALT MENU ISLEMLERI ====================

void modul3SiralamaKarsilastir() {
    int boyut = 0;
    bool ornekKullanildi = false;
    KitapDiziElemani* diziBubble = modul3VeriHazirla(boyut, ornekKullanildi);
    KitapDiziElemani* diziInsertion = modul3DiziyiKopyala(diziBubble, boyut);

    if (ornekKullanildi) {
        cout << "\n[BILGI] Katalogda kitap olmadigi icin ornek kitap verileri uzerinde calisiliyor.\n";
    }

    long long bubbleKarsilastirma = 0, bubbleTakas = 0;
    long long insertionKarsilastirma = 0, insertionKaydirma = 0;

    auto t1 = chrono::high_resolution_clock::now();
    bubbleSortSayfa(diziBubble, boyut, bubbleKarsilastirma, bubbleTakas);
    auto t2 = chrono::high_resolution_clock::now();
    auto bubbleSure = chrono::duration_cast<chrono::nanoseconds>(t2 - t1).count();

    auto t3 = chrono::high_resolution_clock::now();
    insertionSortSayfa(diziInsertion, boyut, insertionKarsilastirma, insertionKaydirma);
    auto t4 = chrono::high_resolution_clock::now();
    auto insertionSure = chrono::duration_cast<chrono::nanoseconds>(t4 - t3).count();

    modul3DiziyiYazdir(diziInsertion, boyut, "SAYFA SAYISINA GORE SIRALI KITAPLAR (KUCUKTEN BUYUGE)");

    cout << "\n--- BUBBLE SORT vs INSERTION SORT KARSILASTIRMASI ---\n";
    cout << "Eleman Sayisi (n) : " << boyut << "\n";
    cout << "1) Bubble Sort    -> Karsilastirma: " << bubbleKarsilastirma
         << " | Takas (Swap): " << bubbleTakas
         << " | Sure: " << bubbleSure << " ns\n";
    cout << "2) Insertion Sort -> Karsilastirma: " << insertionKarsilastirma
         << " | Kaydirma (Shift): " << insertionKaydirma
         << " | Sure: " << insertionSure << " ns\n";

    delete[] diziBubble;
    delete[] diziInsertion;
}

void modul3QuickSortVeBinarySearch() {
    int boyut = 0;
    bool ornekKullanildi = false;
    KitapDiziElemani* dizi = modul3VeriHazirla(boyut, ornekKullanildi);

    if (ornekKullanildi) {
        cout << "\n[BILGI] Katalogda kitap olmadigi icin ornek kitap verileri uzerinde calisiliyor.\n";
    }

    // Binary Search oncesi dizinin ID'ye gore sirali olmasi gerekir
    quickSortID(dizi, 0, boyut - 1);
    modul3DiziyiYazdir(dizi, boyut, "QUICK SORT ILE ID'YE GORE SIRALANMIS KITAPLAR");

    int arananID;
    cout << "\nAranacak Kitap ID: ";
    if (!(cin >> arananID)) {
        if (cin.eof()) {
            delete[] dizi;
            return;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\n[HATA] Gecersiz ID formati!\n";
        delete[] dizi;
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    int adimSayisi = 0;
    int indeks = binarySearchID(dizi, boyut, arananID, adimSayisi);

    if (indeks != -1) {
        cout << "\n[BULUNDU] (" << adimSayisi << " adimda bulundu, Indeks: " << indeks << ")\n";
        cout << dizi[indeks].id << " | " << dizi[indeks].kitapAdi << " | "
             << dizi[indeks].yazarAdi << " | " << dizi[indeks].sayfaSayisi << " sayfa\n";
    } else {
        cout << "\n[BILGI] " << arananID << " ID'li kitap katalogda bulunamadi ("
             << adimSayisi << " adimda tarandi).\n";
    }

    delete[] dizi;
}

// ==================== MODUL 3 ALT MENUSU ====================

void modul3Menu() {
    int secim = -1;

    while (secim != 0) {
        cout << "\n--- [MODUL 3: SIRALAMA VE ARAMA ALGORITMALARI] ---\n";
        cout << "1. Bubble Sort vs Insertion Sort (Sayfa Sayisina Gore Karsilastirma)\n";
        cout << "2. Quick Sort (ID'ye Gore) ve Binary Search (Ikili Arama)\n";
        cout << "0. Ana Menuye Don\n";
        cout << "Alt Seciminiz: ";

        if (!(cin >> secim)) {
            if (cin.eof()) return;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\n[HATA] Gecersiz giris! Lutfen 0 ile 2 arasinda bir rakam giriniz.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (secim == 0) {
            cout << "\nAna menuye donuluyor...\n\n";
            return;
        } else if (secim == 1) {
            modul3SiralamaKarsilastir();
        } else if (secim == 2) {
            modul3QuickSortVeBinarySearch();
        } else {
            cout << "\n[HATA] Gecersiz secim! Lutfen 0 ile 2 arasinda bir secenek giriniz.\n";
        }
    }
}

#endif
