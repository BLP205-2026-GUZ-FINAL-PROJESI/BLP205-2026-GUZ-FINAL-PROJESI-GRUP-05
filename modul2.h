#ifndef MODUL2_H
#define MODUL2_H

#include <iostream>
#include <string>
#include <limits>

using namespace std;

// --- YIGIN (STACK) DUGUM YAPISI (LIFO - Islem Gecmisi) ---
struct StackNode {
    string islemAciklamasi;
    StackNode* next;
};

// --- KUYRUK (QUEUE) DUGUM YAPISI (FIFO - Odunc Bekleme Sirasi) ---
struct QueueNode {
    string ogrenciNo;
    string adSoyad;
    string talepEdilenKitap;
    QueueNode* next;
};

// Baslangic isaretcileri (Pointerlar)
StackNode* stackTop = nullptr;
QueueNode* queueFront = nullptr;
QueueNode* queueRear = nullptr;

// ==================== STACK (YIGIN) FONKSIYONLARI ====================

// Yigina yeni islem ekleme (Push) - O(1)
void stackPush(const string& aciklama) {
    StackNode* yeniDugum = new StackNode;
    yeniDugum->islemAciklamasi = aciklama;
    yeniDugum->next = stackTop;
    stackTop = yeniDugum;
}

// Yiginin en ustundeki islemi cikarma (Pop / Undo) - O(1)
void stackPop() {
    if (stackTop == nullptr) {
        cout << "\n[UYARI] Islem gecmisi yigini bos! Geri alinacak islem yok.\n";
        return;
    }
    StackNode* silinecek = stackTop;
    cout << "\n[OK] Son islem geri alindi (Pop): " << silinecek->islemAciklamasi << "\n";
    stackTop = stackTop->next;
    delete silinecek; // Bellek sizintisini onlemek icin delete
}

// Yiginin en ustundeki islemi gorme (Peek / Top) - O(1)
void stackPeek() {
    if (stackTop == nullptr) {
        cout << "\n[UYARI] Islem gecmisi yigini su an bos.\n";
        return;
    }
    cout << "\n[EN SON ISLEM (PEEK)]: " << stackTop->islemAciklamasi << "\n";
}

// Tum yigini ustten alta listeleme (LIFO) - O(n)
void stackListele() {
    if (stackTop == nullptr) {
        cout << "\n[BILGI] Islem gecmisi yigini bos.\n";
        return;
    }
    cout << "\n--- ISLEM GECMISI YIGINI (USTTEN ALTA / LIFO) ---\n";
    StackNode* gecici = stackTop;
    int sira = 1;
    while (gecici != nullptr) {
        cout << sira << ". " << gecici->islemAciklamasi << "\n";
        gecici = gecici->next;
        sira++;
    }
}

// ==================== QUEUE (KUYRUK) FONKSIYONLARI ====================

// Kuyrugun sonuna ogrenci ekleme (Enqueue) - O(1)
void queueEnqueue(const string& no, const string& ad, const string& kitap, bool gecmiseYaz = true) {
    QueueNode* yeniDugum = new QueueNode;
    yeniDugum->ogrenciNo = no;
    yeniDugum->adSoyad = ad;
    yeniDugum->talepEdilenKitap = kitap;
    yeniDugum->next = nullptr;

    if (queueRear == nullptr) {
        queueFront = queueRear = yeniDugum;
    } else {
        queueRear->next = yeniDugum;
        queueRear = yeniDugum;
    }

    if (gecmiseYaz) {
        stackPush("Kuyruga ogrenci eklendi (Enqueue): " + ad + " - " + kitap);
    }
}

// Kuyrugun basindaki ogrenciye kitap verip cikarma (Dequeue) - O(1)
void queueDequeue() {
    if (queueFront == nullptr) {
        cout << "\n[UYARI] Bekleyen ogrenci kuyrugu bos! Hizmet verilecek kimse yok.\n";
        return;
    }
    QueueNode* silinecek = queueFront;
    cout << "\n[OK] Siradaki ogrenciye kitap teslim edildi ve kuyruktan cikarildi (Dequeue):\n";
    cout << "     Ogrenci: " << silinecek->ogrenciNo << " - " << silinecek->adSoyad
         << " | Kitap: " << silinecek->talepEdilenKitap << "\n";

    stackPush("Ogrenciye kitap verildi (Dequeue): " + silinecek->adSoyad + " - " + silinecek->talepEdilenKitap);

    queueFront = queueFront->next;
    if (queueFront == nullptr) {
        queueRear = nullptr;
    }
    delete silinecek; // Bellek iadesi
}

// Bekleyen kuyrugu bastan sona listeleme (FIFO) - O(n)
void queueListele() {
    if (queueFront == nullptr) {
        cout << "\n[BILGI] Odunc kitap bekleyen ogrenci kuyrugu su an bos.\n";
        return;
    }
    cout << "\n--- ODUNC KITAP BEKLEME KUYRUGU (FIFO SIRASI) ---\n";
    QueueNode* gecici = queueFront;
    int sira = 1;
    while (gecici != nullptr) {
        cout << sira << ". [" << gecici->ogrenciNo << "] " << gecici->adSoyad
             << " -> Talep: " << gecici->talepEdilenKitap << "\n";
        gecici = gecici->next;
        sira++;
    }
}

// ==================== ORNEK VERI, DEMO VE BELLEK TEMIZLIGI ====================

void modul2OrnekVeriYukle() {
    queueEnqueue("202507012001", "Ahmet Yilmaz", "Don Kisot", false);
    queueEnqueue("202500701202", "Zeynep Kaya", "Suc ve Ceza", false);
    stackPush("Sistem baslatildi ve ornek veriler yuklendi.");
    stackPush("Katalog kayitlari kontrol edildi.");
}

void modul2HizliDemo() {
    cout << "\n>>> [MODUL 2 DEMO] Kuyruk (FIFO) ve Yigin (LIFO) Testi <<<\n";
    queueListele();
    queueDequeue();
    stackListele();
    stackPeek();
    stackPop();
}

void modul2BellegiTemizle() {
    while (stackTop != nullptr) {
        StackNode* silinecek = stackTop;
        stackTop = stackTop->next;
        delete silinecek;
    }
    while (queueFront != nullptr) {
        QueueNode* silinecek = queueFront;
        queueFront = queueFront->next;
        delete silinecek;
    }
    queueRear = nullptr;
}

// ==================== MODUL 2 ALT MENUSU ====================

void modul2Menu() {
    int secim = -1;

    while (secim != 0) {
        cout << "\n --- [MODUL 2: YIGIN (STACK) & KUYRUK (QUEUE)] ---\n";
        cout << " 1. Odunc Sirasina Ogrenci Ekle (Queue - Enqueue)\n";
        cout << " 2. Siradaki Ogrenciye Kitap Ver ve Cikar (Queue - Dequeue)\n";
        cout << " 3. Bekleyen Ogrenci Kuyrugunu Listele (FIFO)\n";
        cout << " 4. Islem Gecmisi Yiginini Goruntule (Stack - LIFO)\n";
        cout << " 5. En Son Yapilan Islemi Gor (Stack - Peek/Top)\n";
        cout << " 6. Son Islemi Geri Al / Yigindan Cikar (Stack - Pop/Undo)\n";
        cout << " 0. Ana Menuye Don\n";
        cout << " Alt Seciminiz: ";

        if (!(cin >> secim)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\n[HATA] Gecersiz giris! Lutfen 0 ile 6 arasinda bir rakam giriniz.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (secim == 1) {
            string no, ad, kitap;
            cout << "Ogrenci Numarasi: ";
            getline(cin, no);
            cout << "Ogrenci Ad-Soyad: ";
            getline(cin, ad);
            cout << "Talep Edilen Kitap Adi: ";
            getline(cin, kitap);

            if (no.empty() || ad.empty() || kitap.empty()) {
                cout << "\n[UYARI] Ogrenci bilgileri bos birakilamaz!\n";
            } else {
                queueEnqueue(no, ad, kitap, true);
                cout << "\n[OK] Ogrenci odunc bekleme sirasina eklendi.\n";
            }
        } else if (secim == 2) {
            queueDequeue();
        } else if (secim == 3) {
            queueListele();
        } else if (secim == 4) {
            stackListele();
        } else if (secim == 5) {
            stackPeek();
        } else if (secim == 6) {
            stackPop();
        } else if (secim == 0) {
            cout << "\nAna menuye donuluyor...\n\n";
        } else {
            cout << "\n[HATA] Gecersiz secim! Lutfen 0 ile 6 arasinda bir secenek giriniz.\n";
        }
    }
}

#endif
