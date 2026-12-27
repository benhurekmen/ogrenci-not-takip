# Öğrenci Not Takip ve Ortalama Hesaplama Sistemi

Yazılım Mühendisliğine Giriş dersi final projesi kapsamında C++17 ile geliştirilmiş konsol tabanlı not takip, ortalama hesaplama ve CSV dışa aktarma uygulamasıdır.

## Özellikler
- Öğrenci ekleme (0-100 not aralığı ve tekrar eden numara kontrolü)
- Ağırlıklı ortalama hesaplama (Vize %40, Final %60)
- Geçti / Kaldı durumu belirleme (Geçme sınırı: 50)
- Sınıf ortalaması ve geçen öğrenci sayısı istatistikleri
- Sonuçları `sonuclar.csv` dosyasına dışa aktarma
- Dahili birim test (`--test`) ve örnek demo (`--demo`) kipleri

## Kullanılan Kütüphaneler (C++ Standart)
- `<iostream>`, `<iomanip>`, `<limits>` (Giriş/çıkış ve tablo biçimlendirme)
- `<vector>`, `<string>` (Veri saklama)
- `<fstream>` (CSV dosya işlemleri)
- `<cassert>`, `<cmath>` (Test doğrulamaları)

## Kurulum ve Çalıştırma
```bash
g++ -std=c++17 yazilim_giris.cpp -o not_sistemi

# Birim testleri çalıştırmak için:
./not_sistemi --test

# Örnek demo çıktısını ve CSV oluşturmayı görmek için:
./not_sistemi --demo

# Etkileşimli menüyü başlatmak için:
./not_sistemi
## Google Colab

Projenin çalıştırılabilir sürümüne, örnek çıktılarına ve Pytest
test sonuçlarına aşağıdaki bağlantıdan ulaşabilirsiniz.

[Google Colab'da Çalıştır](https://colab.research.google.com/drive/1cJG495XTa4QOX7JtLSnpZ1bPQaroDsdT)
