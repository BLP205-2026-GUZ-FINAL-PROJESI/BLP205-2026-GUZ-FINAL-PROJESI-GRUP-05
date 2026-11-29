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

// Yiginin en ustunu tutan baslangic isaretcisi
StackNode* stackTop = nullptr;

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

// ==================== ORNEK VERI VE BELLEK TEMIZLIGI ====================

void stackOrnekVeriYukle() {
    stackPush("Sistem baslatildi ve ornek veriler yuklendi.");
    stackPush("Katalog kayitlari kontrol edildi.");
}

void stackBellegiTemizle() {
    while (stackTop != nullptr) {
        StackNode* silinecek = stackTop;
        stackTop = stackTop->next;
        delete silinecek;
    }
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

        if (secim == 1 || secim == 2 || secim == 3) {
            cout << "\n[BILGI] Queue (Kuyruk) fonksiyonlari bir sonraki adimda eklenecektir.\n";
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