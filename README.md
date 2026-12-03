# BLP 205 Veri Yapıları Final Projesi — Grup 05
## Kampüs Kütüphane ve Öğrenci Hizmetleri Otomasyonu (C++)

Doğuş Üniversitesi Meslek Yüksekokulu **BLP 205 Veri Yapıları** dersi final projesi kapsamında, C++ dili ve işaretçi (pointer) tabanlı dinamik bellek yönetimiyle geliştirilmiş modüler bir konsol otomasyonudur. Kampüs kütüphanesi ve öğrenci hizmetleri süreçlerini dijitalleştiren bu sistem; kitap kataloğu takibi, ödünç bekleme sıraları, işlem geri alma, sıralama/arama ve kampüs içi rota analizlerini tek çatı altında birleştirir.

---

### Grup Üyeleri ve Modül Dağılımı

| Öğrenci | Sorumlu Olduğu Modül | Kullanılan Veri Yapıları ve Algoritmalar |
| :--- | :--- | :--- |
| **Sadık Efe Dağcı** | Modül 1 (`modul1.h`) | Çift Yönlü ve Dairesel Bağlı Listeler, Dosya İşlemleri |
| **Muhammed Emin Sevindik** | Modül 2 (`modul2.h`) | Bağlı Liste Tabanlı Yığın (Stack - LIFO) ve Kuyruk (Queue - FIFO) |
| **Doğukan Öztürk** | Modül 3 (`modul3.h`) | Sıralama (Sorting) ve Arama (Searching) Algoritmaları |
| **Ahmet Cenikli** | Modül 4 (`modul4.h`) | Graf (Graph - Komşuluk Matrisi, BFS, DFS, En Kısa Yol) |

---

### Proje Dosya Yapısı

* **`main.cpp`**: Tüm modülleri birleştiren ana menü, örnek veri yükleme ve çıkışta bellek temizleme (`delete`) yöneticisi.
* **`modul1.h`**: Kitap kataloğu ve duyuru yönetimi işlemleri.
* **`modul2.h`**: Ödünç kitap bekleme sırası (`Queue`) ve işlem geçmişi geri alma (`Stack / Undo`) işlemleri.
* **`modul3.h`**: Kayıtlar üzerinde sıralama ve arama işlemleri.
* **`modul4.h`**: Kampüs/kütüphane birimleri arası rota ve graf analizleri.
* **`GOREV_DAGILIMI.md`**: Ekip içi görev ve fonksiyon dağılım tablosu.

---

### Kurulum ve Çalıştırma (Embarcadero Dev-C++)

1. Depodaki tüm `.cpp` ve `.h` dosyalarını bilgisayarınızda **aynı klasör** içerisine indirin.
2. **Embarcadero Dev-C++** programını açın ve üst menüden **Tools > Compiler Options > Settings > Code Generation** yolunu izleyerek **Language standard (`-std`)** seçeneğini **`ISO C++11`** olarak ayarlayın.
3. `main.cpp` dosyasını açın ve **`F11` (Compile & Run)** tuşuna basarak programı çalıştırın.
4. Programdan güvenli çıkış yapmak ve dinamik belleği temizlemek için ana menüde **`0`** seçeneğini kullanın.
