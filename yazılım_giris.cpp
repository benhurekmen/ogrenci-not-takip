#include <cassert>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>
#include <cmath>
using namespace std;

// Proje kurali: vize %40, final %60, gecme siniri 50.
struct Ogrenci {
    int numara;
    string ad;
    double vize;
    double finalNotu;

    double ortalama() const {
        return vize * 0.40 + finalNotu * 0.60;
    }

    bool gectiMi() const {
        return ortalama() >= 50.0;
    }
};

class NotSistemi {
private:
    vector<Ogrenci> ogrenciler;

public:
    bool ogrenciEkle(int numara, const string& ad, double vize, double finalNotu) {
        if (numara <= 0 || ad.empty() || vize < 0 || vize > 100 ||
            finalNotu < 0 || finalNotu > 100) {
            return false;
        }
        for (const Ogrenci& ogrenci : ogrenciler) {
            if (ogrenci.numara == numara) {
                return false; // Ayni numara ikinci kez eklenmez.
            }
        }
        ogrenciler.push_back({numara, ad, vize, finalNotu});
        return true;
    }

    const vector<Ogrenci>& tumOgrenciler() const {
        return ogrenciler;
    }

    int gecenSayisi() const {
        int sayac = 0;
        for (const Ogrenci& ogrenci : ogrenciler) {
            if (ogrenci.gectiMi()) {
                sayac++;
            }
        }
        return sayac;
    }

    double sinifOrtalamasi() const {
        if (ogrenciler.empty()) {
            return 0.0;
        }
        double toplam = 0.0;
        for (const Ogrenci& ogrenci : ogrenciler) {
            toplam += ogrenci.ortalama();
        }
        return toplam / ogrenciler.size();
    }

    void listeYazdir() const {
        if (ogrenciler.empty()) {
            cout << "Kayitli ogrenci bulunmamaktadir.\n";
            return;
        }

        cout << left << setw(10) << "Numara"
             << setw(15) << "Ad"
             << setw(10) << "Vize"
             << setw(10) << "Final"
             << setw(12) << "Ortalama"
             << "Durum\n";
        cout << string(65, '-') << "\n";

        cout << fixed << setprecision(2);
        for (const Ogrenci& o : ogrenciler) {
            cout << left << setw(10) << o.numara
                 << setw(15) << o.ad
                 << setw(10) << o.vize
                 << setw(10) << o.finalNotu
                 << setw(12) << o.ortalama()
                 << (o.gectiMi() ? "Gecti" : "Kaldi") << "\n";
        }
    }

    bool csvKaydet(const string& dosyaAdi) const {
        ofstream dosya(dosyaAdi);
        if (!dosya.is_open()) {
            return false;
        }

        dosya << "Numara,Ad,Vize,Final,Ortalama,Durum\n";
        dosya << fixed << setprecision(2);
        for (const Ogrenci& o : ogrenciler) {
            dosya << o.numara << ","
                  << o.ad << ","
                  << o.vize << ","
                  << o.finalNotu << ","
                  << o.ortalama() << ","
                  << (o.gectiMi() ? "Gecti" : "Kaldi") << "\n";
        }
        dosya.close();
        return true;
    }
};

void ornekVerileriYukle(NotSistemi& sistem) {
    sistem.ogrenciEkle(101, "Alperen", 70, 80);
    sistem.ogrenciEkle(102, "Aysehan", 40, 50);
    sistem.ogrenciEkle(103, "Yigit", 90, 85);
    sistem.ogrenciEkle(104, "Omer", 50, 50);
    sistem.ogrenciEkle(105, "Benhur", 40, 0);
}

void testleriCalistir() {
    NotSistemi sistem;

    // T1: Gecerli ogrenci eklenir
    assert(sistem.ogrenciEkle(101, "Alperen", 70, 80) == true);

    // T2: 70 vize + 80 final = 76 ortalama
    assert(fabs(sistem.tumOgrenciler()[0].ortalama() - 76.0) < 1e-6);

    // T3: 76 ortalama ile gecme durumu
    assert(sistem.tumOgrenciler()[0].gectiMi() == true);

    // T4: 101 gibi gecersiz not reddedilir
    assert(sistem.ogrenciEkle(102, "Test", 101, 50) == false);
    assert(sistem.ogrenciEkle(102, "Test", -5, 50) == false);

    // T5: Tekrar eden ogrenci numarasi reddedilir
    assert(sistem.ogrenciEkle(101, "Kopya", 60, 60) == false);

    // T6: Ikinci gecerli ogrenci eklenir
    assert(sistem.ogrenciEkle(102, "Aysehan", 40, 50) == true);

    // T7: Gecen sayisi dogru hesaplanir (sadece Alperen gecti -> 1)
    assert(sistem.gecenSayisi() == 1);

    // T8: Sinif ortalamasi dogru hesaplanir ((76 + 46) / 2 = 61)
    assert(fabs(sistem.sinifOrtalamasi() - 61.0) < 1e-6);

    cout << "Tum testler basarili (8 kontrol).\n";
}

void demoCalistir() {
    NotSistemi sistem;
    ornekVerileriYukle(sistem);

    cout << "=== DEMO CIKTISI ===\n";
    sistem.listeYazdir();
    cout << "\nSinif Ortalamasi: " << fixed << setprecision(2) << sistem.sinifOrtalamasi() << "\n";
    cout << "Gecen Ogrenci Sayisi: " << sistem.gecenSayisi() << "\n";

    if (sistem.csvKaydet("sonuclar.csv")) {
        cout << "Sonuclar 'sonuclar.csv' dosyasina kaydedildi.\n";
    } else {
        cout << "CSV dosyasi olusturulurken hata olustu.\n";
    }
}

void girisTamponunuTemizle() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main(int argc, char* argv[]) {
    if (argc > 1) {
        string arg = argv[1];
        if (arg == "--test") {
            testleriCalistir();
            return 0;
        } else if (arg == "--demo") {
            demoCalistir();
            return 0;
        }
    }

    NotSistemi sistem;
    ornekVerileriYukle(sistem);

    int secim = -1;
    while (secim != 0) {
        cout << "\n=== OGRENCI NOT TAKIP SISTEMI ===\n"
             << "1. Ogrenci Ekle\n"
             << "2. Notlari Listele\n"
             << "3. Sinif Istatistikleri\n"
             << "4. CSV Olarak Kaydet\n"
             << "0. Cikis\n"
             << "Seciminiz: ";

        if (!(cin >> secim)) {
            girisTamponunuTemizle();
            cout << "Gecersiz giris! Lutfen bir sayi girin.\n";
            continue;
        }

        if (secim == 1) {
            int numara;
            string ad;
            double vize, finalNotu;

            cout << "Ogrenci Numarasi: ";
            if (!(cin >> numara)) {
                girisTamponunuTemizle();
                cout << "Gecersiz numara!\n";
                continue;
            }
            girisTamponunuTemizle();

            cout << "Ogrenci Adi: ";
            getline(cin, ad);

            cout << "Vize Notu (0-100): ";
            if (!(cin >> vize)) {
                girisTamponunuTemizle();
                cout << "Gecersiz vize notu!\n";
                continue;
            }

            cout << "Final Notu (0-100): ";
            if (!(cin >> finalNotu)) {
                girisTamponunuTemizle();
                cout << "Gecersiz final notu!\n";
                continue;
            }

            if (sistem.ogrenciEkle(numara, ad, vize, finalNotu)) {
                cout << "Ogrenci basariyla eklendi.\n";
            } else {
                cout << "Hata: Gecersiz not araligi, bos ad veya tekrar eden numara!\n";
            }
        } else if (secim == 2) {
            sistem.listeYazdir();
        } else if (secim == 3) {
            cout << fixed << setprecision(2);
            cout << "Toplam Ogrenci: " << sistem.tumOgrenciler().size() << "\n";
            cout << "Gecen Ogrenci Sayisi: " << sistem.gecenSayisi() << "\n";
            cout << "Sinif Ortalamasi: " << sistem.sinifOrtalamasi() << "\n";
        } else if (secim == 4) {
            if (sistem.csvKaydet("sonuclar.csv")) {
                cout << "Sonuclar 'sonuclar.csv' dosyasina basariyla kaydedildi.\n";
            } else {
                cout << "Hata: CSV dosyasi kaydedilemedi.\n";
            }
        } else if (secim == 0) {
            cout << "Programdan cikiliyor...\n";
        } else {
            cout << "Gecersiz secim! Tekrar deneyin.\n";
        }
    }

    return 0;
}
