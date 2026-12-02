#ifndef MODUL4_H
#define MODUL4_H

#include <iostream>
#include <string>
#include <limits>

using namespace std;

// kampus binalarinin toplam sayisi
const int KAMPUS_DUGUM_SAYISI = 6;
// iki bina arasinda yol yoksa kullanilan buyuk deger
const int YOL_YOK = 999999;

// kampus bina adlari ve komsuluk matrisi
string kampusBinalari[KAMPUS_DUGUM_SAYISI];
int kampusMatrisi[KAMPUS_DUGUM_SAYISI][KAMPUS_DUGUM_SAYISI];
bool modul4Yuklendi = false;

// fonksiyon tanimlari
void modul4OrnekVeriYukle();
void modul4BellegiTemizle();
void modul4HizliDemo();
void modul4Menu();

// kampus binalarini ve aralarindaki yurume mesafelerini yukleme
void modul4OrnekVeriYukle() {
    kampusBinalari[0] = "Merkez Kutuphane";
    kampusBinalari[1] = "MYO Bilgisayar Laboratuvari";
    kampusBinalari[2] = "Muhendislik Binasi";
    kampusBinalari[3] = "Ogrenci Isleri";
    kampusBinalari[4] = "Yemekhane ve Sosyal Alan";
    kampusBinalari[5] = "Konferans Salonu";

    // matris hucrelerini baslangic degerleriyle doldurma
    for (int i = 0; i < KAMPUS_DUGUM_SAYISI; i++) {
        for (int j = 0; j < KAMPUS_DUGUM_SAYISI; j++) {
            if (i == j)
                kampusMatrisi[i][j] = 0;
            else
                kampusMatrisi[i][j] = YOL_YOK;
        }
    }

    // binalar arasi baglantilari cift yonlu tanimlama
    kampusMatrisi[0][1] = kampusMatrisi[1][0] = 120;
    kampusMatrisi[0][3] = kampusMatrisi[3][0] = 180;
    kampusMatrisi[1][2] = kampusMatrisi[2][1] = 90;
    kampusMatrisi[1][4] = kampusMatrisi[4][1] = 210;
    kampusMatrisi[2][3] = kampusMatrisi[3][2] = 150;
    kampusMatrisi[2][5] = kampusMatrisi[5][2] = 240;
    kampusMatrisi[3][4] = kampusMatrisi[4][3] = 110;
    kampusMatrisi[4][5] = kampusMatrisi[5][4] = 160;

    modul4Yuklendi = true;
}

// program kapanirken modul 4 verilerini sifirlama
void modul4BellegiTemizle() {
    for (int i = 0; i < KAMPUS_DUGUM_SAYISI; i++) {
        for (int j = 0; j < KAMPUS_DUGUM_SAYISI; j++) {
            kampusMatrisi[i][j] = 0;
        }
        kampusBinalari[i] = "";
    }
    modul4Yuklendi = false;
    cout << "Modul 4 verileri temizlendi.\n";
}

// kampus binalarini numaralariyla listeleme
void binalariListele() {
    cout << "\n--- KAMPUS BIRIMLERI ---\n";
    for (int i = 0; i < KAMPUS_DUGUM_SAYISI; i++) {
        cout << i << " - " << kampusBinalari[i] << "\n";
    }
}

// bina numarasinin gecerli aralikta olup olmadigini kontrol etme
bool binaNoGecerliMi(int no) {
    if (no < 0 || no >= KAMPUS_DUGUM_SAYISI) {
        cout << "Gecersiz bina numarasi.\n";
        return false;
    }
    return true;
}

// komsuluk matrisini tablo halinde ekrana yazdirma
void komsulukMatrisiniYazdir() {
    if (!modul4Yuklendi) {
        cout << "Kampus verisi yuklu degil.\n";
        return;
    }

    binalariListele();
    cout << "\n--- KOMSULUK MATRISI (Metre) ---\n";
    cout << "       0    1    2    3    4    5\n";

    for (int i = 0; i < KAMPUS_DUGUM_SAYISI; i++) {
        cout << "[" << i << "] ";
        for (int j = 0; j < KAMPUS_DUGUM_SAYISI; j++) {
            if (kampusMatrisi[i][j] == YOL_YOK)
                cout << "   - ";
            else
                cout << " " << kampusMatrisi[i][j] << " ";
        }
        cout << " -> " << kampusBinalari[i] << "\n";
    }
}

// bfs ile yakin komsulari katman katman gezme
void bfsGezinme(int baslangic) {
    if (!binaNoGecerliMi(baslangic))
        return;

    bool ziyaretEdildi[KAMPUS_DUGUM_SAYISI] = {false};
    int kuyruk[KAMPUS_DUGUM_SAYISI];
    int bas = 0;
    int son = 0;

    // baslangic dugumunu kuyruga ekleyip isaretleme
    ziyaretEdildi[baslangic] = true;
    kuyruk[son++] = baslangic;

    cout << "\nBFS Gezinme Sirasi: ";
    bool ilk = true;

    while (bas < son) {
        int aktif = kuyruk[bas++];
        if (!ilk)
            cout << " -> ";
        cout << kampusBinalari[aktif];
        ilk = false;

        // bagli ve ziyaret edilmemis komsulari kuyruga alma
        for (int komsu = 0; komsu < KAMPUS_DUGUM_SAYISI; komsu++) {
            if (aktif != komsu && kampusMatrisi[aktif][komsu] != YOL_YOK && !ziyaretEdildi[komsu]) {
                ziyaretEdildi[komsu] = true;
                kuyruk[son++] = komsu;
            }
        }
    }
    cout << "\n";
}

// dfs yardimci fonksiyonu ile derinlige dogru ilerleme
void dfsGez(int aktif, bool ziyaretEdildi[], bool& ilk) {
    ziyaretEdildi[aktif] = true;

    if (!ilk)
        cout << " -> ";
    cout << kampusBinalari[aktif];
    ilk = false;

    for (int komsu = 0; komsu < KAMPUS_DUGUM_SAYISI; komsu++) {
        if (aktif != komsu && kampusMatrisi[aktif][komsu] != YOL_YOK && !ziyaretEdildi[komsu]) {
            dfsGez(komsu, ziyaretEdildi, ilk);
        }
    }
}

// dfs gezinmesini baslatma
void dfsGezinme(int baslangic) {
    if (!binaNoGecerliMi(baslangic))
        return;

    bool ziyaretEdildi[KAMPUS_DUGUM_SAYISI] = {false};
    bool ilk = true;

    cout << "\nDFS Gezinme Sirasi: ";
    dfsGez(baslangic, ziyaretEdildi, ilk);
    cout << "\n";
}

// dijkstra algoritmasi ile en kisa rota ve mesafeyi hesaplama
void dijkstraEnKisaRota(int baslangic, int hedef) {
    if (!binaNoGecerliMi(baslangic) || !binaNoGecerliMi(hedef))
        return;

    if (baslangic == hedef) {
        cout << "Ayni bina secildi. Mesafe: 0 metre\n";
        return;
    }

    int mesafe[KAMPUS_DUGUM_SAYISI];
    bool bakildi[KAMPUS_DUGUM_SAYISI];
    int onceki[KAMPUS_DUGUM_SAYISI];

    // baslangic mesafelerini ve ziyaret durumlarini ayarlama
    for (int i = 0; i < KAMPUS_DUGUM_SAYISI; i++) {
        mesafe[i] = YOL_YOK;
        bakildi[i] = false;
        onceki[i] = -1;
    }
    mesafe[baslangic] = 0;

    for (int adim = 0; adim < KAMPUS_DUGUM_SAYISI - 1; adim++) {
        int u = -1;
        int enKucuk = YOL_YOK;

        // henuz bakilmamis dugumler arasinda en kucuk mesafeliyi secme
        for (int i = 0; i < KAMPUS_DUGUM_SAYISI; i++) {
            if (!bakildi[i] && mesafe[i] < enKucuk) {
                enKucuk = mesafe[i];
                u = i;
            }
        }

        if (u == -1)
            break;

        bakildi[u] = true;

        // secilen dugum uzerinden komsulardaki mesafeleri guncelleme
        for (int v = 0; v < KAMPUS_DUGUM_SAYISI; v++) {
            if (!bakildi[v] && kampusMatrisi[u][v] != YOL_YOK && mesafe[u] != YOL_YOK) {
                int yeniMesafe = mesafe[u] + kampusMatrisi[u][v];
                if (yeniMesafe < mesafe[v]) {
                    mesafe[v] = yeniMesafe;
                    onceki[v] = u;
                }
            }
        }
    }

    if (mesafe[hedef] == YOL_YOK) {
        cout << "Bu iki bina arasinda yol bulunamadi.\n";
        return;
    }

    // onceki dizisini kullanarak rotayi geriye dogru olusturma
    int rota[KAMPUS_DUGUM_SAYISI];
    int sayac = 0;
    for (int dugum = hedef; dugum != -1; dugum = onceki[dugum]) {
        rota[sayac++] = dugum;
    }

    cout << "\nEn Kisa Mesafe: " << mesafe[hedef] << " metre\n";
    cout << "Rota: ";
    for (int i = sayac - 1; i >= 0; i--) {
        cout << kampusBinalari[rota[i]];
        if (i > 0)
            cout << " -> ";
    }
    cout << "\n";
}

// hizli demo icinde modul 4 islemlerini calistirma
void modul4HizliDemo() {
    if (!modul4Yuklendi)
        modul4OrnekVeriYukle();

    cout << "\n--- MODUL 4 HIZLI DEMO ---\n";
    komsulukMatrisiniYazdir();
    bfsGezinme(0);
    dfsGezinme(0);
    dijkstraEnKisaRota(0, 5);
}

// modul 4 alt menusu
void modul4Menu() {
    if (!modul4Yuklendi)
        modul4OrnekVeriYukle();

    int secim;

    while (true) {
        cout << "\n--- MODUL 4: KAMPUS ROTA VE GRAF ---\n";
        cout << "1. Komsuluk matrisini goster\n";
        cout << "2. BFS gezinmesi\n";
        cout << "3. DFS gezinmesi\n";
        cout << "4. En kisa rota (Dijkstra)\n";
        cout << "0. Ana menuye don\nSeciminiz: ";

        // hatali girislerde akisi temizleme
        if (!(cin >> secim)) {
            if (cin.eof()) return;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Gecersiz giris.\n";
            continue;
        }

        if (secim == 0) {
            return;
        } else if (secim == 1) {
            komsulukMatrisiniYazdir();
        } else if (secim == 2) {
            int baslangic;
            binalariListele();
            cout << "Baslangic bina no: ";
            if (!(cin >> baslangic)) {
                if (cin.eof()) return;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Gecersiz giris.\n";
                continue;
            }
            bfsGezinme(baslangic);
        } else if (secim == 3) {
            int baslangic;
            binalariListele();
            cout << "Baslangic bina no: ";
            if (!(cin >> baslangic)) {
                if (cin.eof()) return;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Gecersiz giris.\n";
                continue;
            }
            dfsGezinme(baslangic);
        } else if (secim == 4) {
            int baslangic, hedef;
            binalariListele();
            cout << "Baslangic bina no: ";
            if (!(cin >> baslangic)) {
                if (cin.eof()) return;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Gecersiz giris.\n";
                continue;
            }
            cout << "Hedef bina no: ";
            if (!(cin >> hedef)) {
                if (cin.eof()) return;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Gecersiz giris.\n";
                continue;
            }
            dijkstraEnKisaRota(baslangic, hedef);
        } else {
            cout << "Gecersiz secim.\n";
        }
    }
}

#endif