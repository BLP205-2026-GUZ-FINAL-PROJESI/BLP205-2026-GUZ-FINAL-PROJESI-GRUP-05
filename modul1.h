
#ifndef MODUL1_H
#define MODUL1_H

#include <iostream>
#include <string>
#include <limits>

// !! Tum fonksiyonlar eklenmedi !!

using namespace std;

// Kitap bilgileri ve bagli liste yapisi.
struct Kitap {
    int id;
    string kitapAdi;
    string yazarAdi;
    int sayfaSayisi;
    Kitap* next; // Sonraki kitap.
    Kitap* prev; // Onceki kitap.
};

extern Kitap* kitapBas;
extern Kitap* kitapSon;

// Fonksiyon bildirimleri.
void modul1OrnekVeriYukle();
void modul1BellegiTemizle();
void modul1Menu();

// Liste baslangicta bos.
Kitap* kitapBas = nullptr;
Kitap* kitapSon = nullptr;

// ID'ye gore kitap arama.
Kitap* kitapBul(int id) {
    Kitap* gecici = kitapBas;
    while (gecici != nullptr) {
        if (gecici->id == id)
            return gecici;
        gecici = gecici->next;
    }
    return nullptr;
}

// Listenin basina kitap ekleme.
void kitapBasaEkle(int id, string ad, string yazar, int sayfa) {

    // Gecersiz bilgi ve ayni ID kontrolu.
    if (id <= 0 || sayfa <= 0 || kitapBul(id) != nullptr) {
        cout << "Gecersiz veya tekrar eden kitap bilgisi.\n";
        return;
    }

    // Yeni kitap icin bellekte yer ayirma.
    Kitap* yeni = new Kitap;
    yeni->id = id;
    yeni->kitapAdi = ad;
    yeni->yazarAdi = yazar;
    yeni->sayfaSayisi = sayfa;
    yeni->next = kitapBas;
    yeni->prev = nullptr;

    // Liste bossa yeni kitap hem ilk hem son kitap olur.
    if (kitapBas == nullptr)
        kitapSon = yeni;
    else
        kitapBas->prev = yeni;

    kitapBas = yeni;
    cout << "Kitap eklendi.\n";
}

// Listenin sonuna kitap ekleme.
void kitapSonaEkle(int id, string ad, string yazar, int sayfa) {

    // Gecersiz bilgi ve ayni ID kontrolu.
    if (id <= 0 || sayfa <= 0 || kitapBul(id) != nullptr) {
        cout << "Gecersiz veya tekrar eden kitap bilgisi.\n";
        return;
    }

    Kitap* yeni = new Kitap;
    yeni->id = id;
    yeni->kitapAdi = ad;
    yeni->yazarAdi = yazar;
    yeni->sayfaSayisi = sayfa;
    yeni->next = nullptr;
    yeni->prev = kitapSon;

    // Liste bossa yeni kitap hem ilk hem son kitap olur.
    if (kitapBas == nullptr)
        kitapBas = yeni;
    else
        kitapSon->next = yeni;

    kitapSon = yeni;
    cout << "Kitap eklendi.\n";
}

// Belirtilen ID'nin oncesine kitap ekleme.
void kitapArayaEkle(int hedefId, int id, string ad, string yazar, int sayfa) {

    // Gecersiz bilgi ve ayni ID kontrolu.
    if (id <= 0 || sayfa <= 0 || kitapBul(id) != nullptr) {
        cout << "Gecersiz veya tekrar eden kitap bilgisi.\n";
        return;
    }

    // Oncesine kitap eklenecek dugumu bulma.
    Kitap* hedef = kitapBul(hedefId);

    if (hedef == nullptr) {
        cout << "Hedef kitap bulunamadi.\n";
        return;
    }

    // Hedef ilk kitapsa basa ekleme yapilir.
    if (hedef == kitapBas) {
        kitapBasaEkle(id, ad, yazar, sayfa);
        return;
    }

    // Yeni kitap olusturma.
    Kitap* yeni = new Kitap;
    yeni->id = id;
    yeni->kitapAdi = ad;
    yeni->yazarAdi = yazar;
    yeni->sayfaSayisi = sayfa;

    // Yeni kitabin onceki ve sonraki baglantilari.
    yeni->next = hedef;
    yeni->prev = hedef->prev;

    // Komsu kitaplarin baglantilarini guncelleme.
    hedef->prev->next = yeni;
    hedef->prev = yeni;

    cout << "Kitap araya eklendi.\n";
}

// ID'ye gore kitap silme.
void kitapSil(int id) {

    // Silinecek kitabi bulma.
    Kitap* hedef = kitapBul(id);

    if (hedef == nullptr) {
        cout << "Kitap bulunamadi.\n";
        return;
    }

    // Onceki kitabin baglantisini guncelleme.
    if (hedef->prev != nullptr)
        hedef->prev->next = hedef->next;
    else
        kitapBas = hedef->next;

    // Sonraki kitabin baglantisini guncelleme.
    if (hedef->next != nullptr)
        hedef->next->prev = hedef->prev;
    else
        kitapSon = hedef->prev;

    // Kitabi bellekten silme.
    delete hedef;

    cout << "Kitap silindi.\n";
}

// Kitap bilgilerini ekrana yazdirma.
void kitapYazdir(Kitap* kitap) {
    cout << kitap->id << " | " << kitap->kitapAdi << " | "
         << kitap->yazarAdi << " | " << kitap->sayfaSayisi << " sayfa\n";
}

// next kullanarak bastan sona listeleme.
void kitaplariListele() {
    if (kitapBas == nullptr) {
        cout << "Kitap listesi bos.\n";
        return;
    }

    Kitap* gecici = kitapBas;
    while (gecici != nullptr) {
        kitapYazdir(gecici);
        gecici = gecici->next;
    }
}

// prev kullanarak sondan basa listeleme.
void kitaplariTerstenListele() {
    if (kitapSon == nullptr) {
        cout << "Kitap listesi bos.\n";
        return;
    }

    Kitap* gecici = kitapSon;
    while (gecici != nullptr) {
        kitapYazdir(gecici);
        gecici = gecici->prev;
    }
}

// Program acildiginda yuklenecek ornek kitaplar.
void modul1OrnekVeriYukle() {
    kitapSonaEkle(101, "Suc ve Ceza", "Dostoyevski", 687);
    kitapSonaEkle(102, "1984", "George Orwell", 352);
}

// Program kapanirken kitaplari bellekten silme.
void modul1BellegiTemizle() {
    while (kitapBas != nullptr) {
        Kitap* gecici = kitapBas;
        kitapBas = kitapBas->next;
        delete gecici;
    }
    kitapSon = nullptr;
}

// Modul 1 alt menusu.
void modul1Menu() {
    int secim;

    // Kullanici cikana kadar menu tekrar gosterilir.
    while (true) {
        cout << "\n--- MODUL 1: KITAP KATALOGU ---\n";
        cout << "1. Kitap basa ekle\n";
        cout << "2. Kitap sona ekle\n";
        cout << "3. Araya ekle\n";
        cout << "4. Kitap sil\n";
        cout << "5. Ileri listele\n6. Geri listele\n";
        cout << "7. Katalog analizi (hazirlaniyor)\n";
        cout << "8. Duyurular (hazirlaniyor)\n";
        cout << "9. Dosya islemleri (hazirlaniyor)\n";
        cout << "0. Ana menuye don\nSeciminiz: ";

        // Hatali menu girisini kontrol etme.
        if (!(cin >> secim)) {
            if (cin.eof()) return;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Gecersiz giris.\n";
            continue;
        }

        if (secim == 0) return;

        // Basa, sona ve araya ekleme icin ortak kitap bilgileri.
        else if (secim == 1 || secim == 2 || secim == 3) {
            int id, sayfa, hedefId;
            string ad, yazar;

            // Araya ekleme icin hedef kitap ID'sini alma.
            if (secim == 3) {
                cout << "Oncesine eklenecek kitap ID: ";
                if (!(cin >> hedefId)) {
                    if (cin.eof()) return;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Gecersiz ID.\n";
                    continue;
                }
            }

            cout << "Kitap ID: ";
            if (!(cin >> id)) {
                if (cin.eof()) return;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Gecersiz ID.\n";
                continue;
            }

            // getline oncesinde kalan Enter karakterini temizleme.
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Kitap adi: ";
            getline(cin, ad);
            cout << "Yazar adi: ";
            getline(cin, yazar);

            cout << "Sayfa sayisi: ";
            if (!(cin >> sayfa)) {
                if (cin.eof()) return;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Gecersiz sayfa sayisi.\n";
                continue;
            }

            // Bilgileri kontrol edip secime gore kitap ekleme.
            if (ad.empty() || yazar.empty())
                cout << "Kitap ve yazar adi bos olamaz.\n";
            else if (secim == 1)
                kitapBasaEkle(id, ad, yazar, sayfa);
            else if (secim == 2)
                kitapSonaEkle(id, ad, yazar, sayfa);
            else if (secim == 3)
                kitapArayaEkle(hedefId, id, ad, yazar, sayfa);
        }

        // ID'ye gore kitap silme.
        else if (secim == 4) {
            int id;

            cout << "Silinecek kitap ID: ";
            if (!(cin >> id)) {
                if (cin.eof()) return;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Gecersiz ID.\n";
                continue;
            }

            kitapSil(id);
        }
        else if (secim == 5)
            kitaplariListele();
        else if (secim == 6)
            kitaplariTerstenListele();
        else if (secim >= 1 && secim <= 9)
            cout << "Bu islev henuz eklenmedi.\n";
        else
            cout << "Gecersiz secim.\n";
    }
}








#endif
