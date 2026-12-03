#ifndef MODUL1_H
#define MODUL1_H

#include <iostream>
#include <string>
#include <limits>
#include <fstream>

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

// Duyuru bilgileri ve dairesel bagli liste yapisi.
struct Duyuru {
    string metin;
    Duyuru* next;
};

Duyuru* duyuruBas = nullptr;
Duyuru* duyuruSon = nullptr;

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

// Kitap katalogunun analizi.
void katalogAnalizi() {

    if (kitapBas == nullptr) {
        cout << "Kitap listesi bos.\n";
        return;
    }

    int toplamKitap = 0;
    long long toplamSayfa = 0;

    Kitap* enAz = kitapBas;
    Kitap* enCok = kitapBas;
    Kitap* gecici = kitapBas;

    // Kitaplari gezerek bilgileri hesaplama.
    while (gecici != nullptr) {
        toplamKitap++;
        toplamSayfa += gecici->sayfaSayisi;

        if (gecici->sayfaSayisi < enAz->sayfaSayisi)
            enAz = gecici;

        if (gecici->sayfaSayisi > enCok->sayfaSayisi)
            enCok = gecici;

        gecici = gecici->next;
    }

    double ortalama = (double)toplamSayfa / toplamKitap;

    cout << "\n--- KATALOG ANALIZI ---\n";
    cout << "Toplam kitap sayisi: " << toplamKitap << "\n";
    cout << "Toplam sayfa sayisi: " << toplamSayfa << "\n";
    cout << "Ortalama sayfa sayisi: " << ortalama << "\n";

    cout << "En az sayfali kitap: ";
    kitapYazdir(enAz);

    cout << "En cok sayfali kitap: ";
    kitapYazdir(enCok);

    // Sayfa esigi kontrolu.
    int esik;

    cout << "Sayfa esigi giriniz: ";

    if (!(cin >> esik)) {
        if (cin.eof()) return;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Gecersiz sayfa esigi.\n";
        return;
    }

    if (esik < 0) {
        cout << "Sayfa esigi negatif olamaz.\n";
        return;
    }

    cout << "\nSayfa esigini asan kitaplar:\n";

    gecici = kitapBas;
    bool bulundu = false;

    while (gecici != nullptr) {
        if (gecici->sayfaSayisi > esik) {
            kitapYazdir(gecici);
            bulundu = true;
        }

        gecici = gecici->next;
    }

    if (!bulundu)
        cout << "Uygun kitap bulunamadi.\n";
}

// Dairesel listeye duyuru ekleme.
void duyuruEkle(string metin) {
    if (metin.empty()) {
        cout << "Duyuru bos olamaz.\n";
        return;
    }

    Duyuru* yeni = new Duyuru;
    yeni->metin = metin;

    // Liste bossa ilk dugumu olusturma.
    if (duyuruBas == nullptr) {
        duyuruBas = yeni;
        duyuruSon = yeni;
        yeni->next = yeni;
    }
    else {
        yeni->next = duyuruBas;
        duyuruSon->next = yeni;
        duyuruSon = yeni;
    }

    cout << "Duyuru eklendi.\n";
}

// Dairesel listeyi bir tam tur listeleme.
void duyurulariListele() {
    if (duyuruBas == nullptr) {
        cout << "Duyuru listesi bos.\n";
        return;
    }

    Duyuru* gecici = duyuruBas;
    cout << "\n--- DUYURULAR ---\n";

    do {
        cout << gecici->metin << "\n";
        gecici = gecici->next;
    } while (gecici != duyuruBas);
}

// Duyurular alt menusu.
void duyuruMenu() {
    int secim;

    while (true) {
        cout << "\n--- DUYURU MENUSU ---\n";
        cout << "1. Duyuru ekle\n";
        cout << "2. Duyurulari listele\n";
        cout << "0. Geri don\n";
        cout << "Seciminiz: ";

        if (!(cin >> secim)) {
            if (cin.eof()) return;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Gecersiz giris.\n";
            continue;
        }

        if (secim == 0)
            return;
        else if (secim == 1) {
            string metin;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Duyuru metni: ";
            getline(cin, metin);
            duyuruEkle(metin);
        }
        else if (secim == 2)
            duyurulariListele();
        else
            cout << "Gecersiz secim.\n";
    }
}

// Kitaplari dosyaya yazma.
void kitaplariDosyayaYaz() {

    ofstream dosya("kitaplar.txt");

    if (!dosya.is_open()) {
        cout << "Dosya acilamadi.\n";
        return;
    }

    Kitap* gecici = kitapBas;

    while (gecici != nullptr) {
        dosya << gecici->id << "|"
              << gecici->kitapAdi << "|"
              << gecici->yazarAdi << "|"
              << gecici->sayfaSayisi << "\n";

        gecici = gecici->next;
    }

    dosya.close();

    if (dosya.fail()) {
        cout << "Dosyaya yazma hatasi.\n";
        return;
    }

    cout << "Kitaplar dosyaya kaydedildi.\n";
}

// Kitaplari dosyadan okuma.
void kitaplariDosyadanOku() {

    ifstream dosya("kitaplar.txt");

    if (!dosya.is_open()) {
        cout << "Dosya bulunamadi veya acilamadi.\n";
        return;
    }

    string satir;
    bool bulundu = false;

    cout << "\n--- DOSYADAKI KITAPLAR ---\n";

    while (getline(dosya, satir)) {
        cout << satir << "\n";
        bulundu = true;
    }

    if (dosya.bad())
        cout << "Dosya okuma hatasi.\n";
    else if (!bulundu)
        cout << "Dosya bos.\n";

    dosya.close();
}

// Dosya islemleri alt menusu.
void dosyaMenu() {
    int secim;

    while (true) {
        cout << "\n--- DOSYA ISLEMLERI ---\n";
        cout << "1. Kitaplari dosyaya yaz\n";
        cout << "2. Kitaplari dosyadan oku\n";
        cout << "0. Geri don\n";
        cout << "Seciminiz: ";

        if (!(cin >> secim)) {
            if (cin.eof()) return;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Gecersiz giris.\n";
            continue;
        }

        if (secim == 0)
            return;
        else if (secim == 1)
            kitaplariDosyayaYaz();
        else if (secim == 2)
            kitaplariDosyadanOku();
        else
            cout << "Gecersiz secim.\n";
    }
}

// Program acildiginda yuklenecek ornek kitaplar.
void modul1OrnekVeriYukle() {
    kitapSonaEkle(101, "Suc ve Ceza", "Dostoyevski", 687);
    kitapSonaEkle(102, "1984", "George Orwell", 352);
    duyuruEkle("Kutuphane saat 20.00'ye kadar aciktir.");
    duyuruEkle("Final sinavlari yaklasiyor.");
}

// Program kapanirken kitaplari bellekten silme.
void modul1BellegiTemizle() {
    while (kitapBas != nullptr) {
        Kitap* gecici = kitapBas;
        kitapBas = kitapBas->next;
        delete gecici;
    }
    kitapSon = nullptr;

    // Dairesel baglantiyi koparma.
    if (duyuruSon != nullptr)
        duyuruSon->next = nullptr;

    // Duyurulari bellekten silme.
    while (duyuruBas != nullptr) {
        Duyuru* gecici = duyuruBas;
        duyuruBas = duyuruBas->next;
        delete gecici;
    }
    duyuruSon = nullptr;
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
        cout << "7. Katalog analizi\n";
        cout << "8. Duyurular\n";
        cout << "9. Dosya islemleri\n";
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
        else if (secim == 7)
            katalogAnalizi();
        else if (secim == 8)
            duyuruMenu();
        else if (secim == 9)
            dosyaMenu();
        else
            cout << "Gecersiz secim.\n";
    }
}








#endif
