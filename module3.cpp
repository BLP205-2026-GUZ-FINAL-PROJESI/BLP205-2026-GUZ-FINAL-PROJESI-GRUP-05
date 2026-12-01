#ifndef MODUL3_H
#define MODUL3_H

#include <iostream>
#include <string>
#include <limits>
#include "modul1.h" // Kitap struct'ina ve kitapBas isaretcisine erisim icin

using namespace std;

// Dizi uzerinde islem yapmak icin kullanilacak basit kitap kayit yapisi
struct KitapDiziElemani {
    int id;
    string kitapAdi;
    string yazarAdi;
    int sayfaSayisi;
};

// ==================== YARDIMCI DIZI FONKSIYONLARI ====================

// Bagli listedeki toplam kitap sayisini bulur
int kitapSayisiniGetir() {
    int sayac = 0;
    Kitap* gecici = kitapBas;
    while (gecici != nullptr) {
        sayac++;
        gecici = gecici->next;
    }
    return sayac;
}

// Bagli listedeki verileri dinamik bir diziye aktarir
KitapDiziElemani* bagliListeyiDiziyeAktar(int& boyut) {
    boyut = kitapSayisiniGetir();
    if (boyut == 0) {
        return nullptr;
    }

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

// Diziyi ekrana yazdirma
void diziyiYazdir(KitapDiziElemani* dizi, int boyut, const string& baslik) {
    cout << "\n--- " << baslik << " ---\n";
    for (int i = 0; i < boyut; i++) {
        cout << dizi[i].id << " | " << dizi[i].kitapAdi << " | "
             << dizi[i].yazarAdi << " | " << dizi[i].sayfaSayisi << " sayfa\n";
    }
}

// ==================== SIRALAMA ALGORITMALARI ====================

// 1. Bubble Sort: Sayfa sayisina gore kucukten buyuge siralar - O(n^2)
void bubbleSortSayfa(KitapDiziElemani* dizi, int boyut) {
    for (int i = 0; i < boyut - 1; i++) {
        bool degisimOldu = false;
        for (int j = 0; j < boyut - i - 1; j++) {
            if (dizi[j].sayfaSayisi > dizi[j + 1].sayfaSayisi) {
                KitapDiziElemani gecici = dizi[j];
                dizi[j] = dizi[j + 1];
                dizi[j + 1] = gecici;
                degisimOldu = true;
            }
        }
        if (!degisimOldu) break; // Dizi zaten siraliysa erken cikis
    }
}

// 2. Insertion Sort: Kitap adina (A-Z) gore alfabetik siralar - O(n^2)
void insertionSortKitapAdi(KitapDiziElemani* dizi, int boyut) {
    for (int i = 1; i < boyut; i++) {
        KitapDiziElemani anahtar = dizi[i];
        int j = i - 1;

        while (j >= 0 && dizi[j].kitapAdi > anahtar.kitapAdi) {
            dizi[j + 1] = dizi[j];
            j--;
        }
        dizi[j + 1] = anahtar;
    }
}

// 3. Quick Sort Yardimci (Partition) Fonksiyonu: ID'ye gore siralar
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
int binarySearchID(KitapDiziElemani* dizi, int boyut, int arananID) {
    int sol = 0;
    int sag = boyut - 1;

    while (sol <= sag) {
        int orta = sol + (sag - sol) / 2;

        if (dizi[orta].id == arananID) {
            return orta; // Bulunan indeks
        }
        if (dizi[orta].id < arananID) {
            sol = orta + 1;
        } else {
            sag = orta - 1;
        }
    }
    return -1; // Bulunamadi
}

// ==================== MODUL 3 ALT MENUSU ====================

void modul3Menu() {
    int secim = -1;

    while (secim != 0) {
        cout << "\n --- [MODUL 3: SIRALAMA VE ARAMA ALGORITMALARI] ---\n";
        cout << " 1. Sayfa Sayisina Gore Sirala (Bubble Sort)\n";
        cout << " 2. Kitap Adina Gore Sirala A-Z (Insertion Sort)\n";
        cout << " 3. Kitap ID'sine Gore Sirala (Quick Sort)\n";
        cout << " 4. Kitap ID'si ile Hizli Arama Yap (Binary Search)\n";
        cout << " 0. Ana Menuye Don\n";
        cout << " Alt Seciminiz: ";

        if (!(cin >> secim)) {
            if (cin.eof()) return;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\n[HATA] Gecersiz giris! Lutfen 0 ile 4 arasinda bir rakam giriniz.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (secim == 0) {
            cout << "\nAna menuye donuluyor...\n\n";
            return;
        }

        if (secim >= 1 && secim <= 4) {
            int boyut = 0;
            KitapDiziElemani* dizi = bagliListeyiDiziyeAktar(boyut);

            if (dizi == nullptr || boyut == 0) {
                cout << "\n[UYARI] Katalogda islem yapilacak kitap bulunmuyor!\n";
                continue;
            }

            if (secim == 1) {
                bubbleSortSayfa(dizi, boyut);
                diziyiYazdir(dizi, boyut, "BUBBLE SORT (SAYFA SAYISINA GORE SIRALI)");
            } 
            else if (secim == 2) {
                insertionSortKitapAdi(dizi, boyut);
                diziyiYazdir(dizi, boyut, "INSERTION SORT (KITAP ADINA GORE A-Z SIRALI)");
            else if (secim == 3) {
                quickSortID(dizi, 0, boyut - 1);
                diziyiYazdir(dizi, boyut, "QUICK SORT (ID'YE GORE SIRALI)");
            } 
            else if (secim == 4) {
                int arananID;
                cout << "Aranacak Kitap ID: ";
                if (!(cin >> arananID)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "\n[HATA] Gecersiz ID formati!\n";
                    delete[] dizi;
                    continue;
                }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                // Binary Search oncesi dizinin ID'ye gore sirali olmasi zorunludur
                quickSortID(dizi, 0, boyut - 1);
                int indeks = binarySearchID(dizi, boyut, arananID);

                if (indeks != -1) {
                    cout << "\n[BULUNDU] Kitap Bilgileri:\n";
                    cout << dizi[indeks].id << " | " << dizi[indeks].kitapAdi << " | "
                         << dizi[indeks].yazarAdi << " | " << dizi[indeks].sayfaSayisi << " sayfa\n";
                } else {
                    cout << "\n[BILGI] " << arananID << " ID'li kitap katalogda bulunamadi.\n";
                }
            }

            // Dinamik ayrilan dizi bellegini temizle
            delete[] dizi;
        } else {
            cout << "\n[HATA] Gecersiz secim! Lutfen 0 ile 4 arasinda bir secenek giriniz.\n";
        }
    }
}

#endif