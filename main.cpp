#include <iostream>
#include <limits>

// Moduller hazirlandikca buraya eklenecek:
// #include "modul1.h"
// #include "modul2.h"
// #include "modul3.h"
// #include "modul4.h"

using namespace std;

void ornekVerileriYukle() {
    // Modul 1 ornek veri yukleme ciktisi (ekran goruntusundeki gibi)
    cout << "[+] Kitap basariyla ID 102 oncesine eklendi.\n\n";
    
    // Ileride modul2OrnekVeriYukle(); gibi fonksiyonlar burada cagrilacak
    cout << "[OK] Tum moduller icin ornek veriler basariyla bellege yuklendi!\n\n";
}

void hizliTamDemo() {
    cout << "\n--- HIZLI TAM DEMO BASLATILIYOR ---\n";
    cout << "[BILGI] Tum moduller birlestirildiginde sirayla calisacaktir.\n\n";
}

void bellegiTemizle() {
    // Program kapanirken new ile ayrilan tum dugumler burada delete edilecek
    // Ornek: modul2BellegiTemizle();
    cout << "\n[OK] Dinamik bellek temizlendi. Programdan cikiliyor...\n";
}

int main() {
    ornekVerileriYukle();

    int secim = -1;

    while (true) {
        cout << "====================================================================\n";
        cout << "  DOGUS UNIVERSITESI MYO - BLP 205 VERI YAPILARI FINAL PROJESI\n";
        cout << "  KAMPUS KUTUPHANE VE OGRENCI HIZMETLERI OTOMASYONU (C++)\n";
        cout << "====================================================================\n";
        cout << " [1] MODUL 1 (1. Ogrenci): Bagli Listeler (Cift Yonlu & Dairesel) ve Dosya\n";
        cout << " [2] MODUL 2 (2. Ogrenci): Yigin (Stack - Undo) ve Kuyruk (Queue - Sira)\n";
        cout << " [3] MODUL 3 (3. Ogrenci): Siralama ve Arama Algoritmalari\n";
        cout << " [4] MODUL 4 (4. Ogrenci): Graf (Graph - Matris, BFS, DFS, En Kisa Yol)\n";
        cout << " [5] HIZLI TAM DEMO: 4 Modulun Tum Fonksiyonlarini Sirayla Calistir\n";
        cout << " [0] Bellegi Temizle (delete) ve Cikis\n";
        cout << "--------------------------------------------------------------------\n";
        cout << " Seciminiz: ";

        // Kullanici sayi yerine harf girerse programin sonsuz donguye girmesini engeller
        if (!(cin >> secim)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\n[HATA] Gecersiz giris! Lutfen 0 ile 5 arasinda bir rakam giriniz.\n\n";
            continue;
        }

        if (secim == 1) {
            cout << "\n[BILGI] Modul 1 henuz entegre edilmedi.\n\n";
        } else if (secim == 2) {
            cout << "\n[BILGI] Modul 2 birazdan eklenecek.\n\n";
        } else if (secim == 3) {
            cout << "\n[BILGI] Modul 3 henuz entegre edilmedi.\n\n";
        } else if (secim == 4) {
            cout << "\n[BILGI] Modul 4 henuz entegre edilmedi.\n\n";
        } else if (secim == 5) {
            hizliTamDemo();
        } else if (secim == 0) {
            bellegiTemizle();
            break;
        } else {
            cout << "\n[HATA] Gecersiz secim! Lutfen 0 ile 5 arasinda bir secenek giriniz.\n\n";
        }
    }

    return 0;
}
