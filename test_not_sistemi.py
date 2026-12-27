%%writefile test_not_sistemi.py
import subprocess
import csv
import os

def calistir(arg=None, girdi=None):
    komut = ["./not_sistemi"] + ([arg] if arg else [])
    return subprocess.run(komut, input=girdi, text=True, capture_output=True)

# Senaryo 1: Dahili birim testlerinin (8 assert) basarili gecmesi
def test_dahili_birim_testleri():
    sonuc = calistir("--test")
    assert sonuc.returncode == 0
    assert "Tum testler basarili" in sonuc.stdout

# Senaryo 2: Demo modu sinif ortalamasi ve gecen sayisi dogrulamasi
def test_demo_istatistikleri():
    sonuc = calistir("--demo")
    assert sonuc.returncode == 0
    assert "Sinif Ortalamasi: 55.00" in sonuc.stdout
    assert "Gecen Ogrenci Sayisi: 3" in sonuc.stdout

# Senaryo 3: Agirlikli ortalama ve gecme durumu (CSV uzerinden)
def test_csv_ortalama_ve_durum():
    calistir("--demo")
    assert os.path.exists("sonuclar.csv")
    with open("sonuclar.csv", "r", encoding="utf-8") as f:
        satirlar = list(csv.DictReader(f))
    assert satirlar[0]["Ad"] == "Alperen"
    assert satirlar[0]["Ortalama"] == "76.00"
    assert satirlar[0]["Durum"] == "Gecti"
    assert satirlar[3]["Ortalama"] == "50.00"
    assert satirlar[3]["Durum"] == "Gecti"  # Sinir deger kontrolu

# Senaryo 4: Gecersiz not araliginin (101) reddedilmesi
def test_gecersiz_not_reddi():
    girdi = "1\n200\nDeneme\n101\n80\n0\n"
    sonuc = calistir(girdi=girdi)
    assert "Hata: Gecersiz not araligi" in sonuc.stdout

# Senaryo 5: Tekrar eden ogrenci numarasinin (101) reddedilmesi
def test_tekrar_eden_numara_reddi():
    girdi = "1\n101\nKopya\n70\n70\n0\n"
    sonuc = calistir(girdi=girdi)
    assert "Hata: Gecersiz not araligi" in sonuc.stdout
