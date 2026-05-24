# tarsau — Dosya Arşivleme Programı
> **[Tar, rar veya zip gibi çalışan ancak sıkıştırma yapmayan "tarsau" isimli bir arşivleme programı.]**

---

## Proje Hakkında

**[tarsau, birden fazla ASCII metin dosyasını tek bir .sau uzantılı arşiv dosyasına birleştiren ve bu arşivi tekrar açabilen bir komut satırı programıdır. Sistem Programlama dersi kapsamında C dilinde geliştirilmiştir.]**

- **Ders:** Sistem Programlama — Sakarya Üniversitesi
- **Öğrenci:** Zeynep Baran (B231210029)
- **Ders Grubu:** 1B

---

## Kurulum ve Derleme

```bash
# Repoyu klonla
git clone https://github.com/zeyneppbaran/File-Archiving-Program.git
cd File-Archiving-Program

# Derle
make

# Temizle
make clean
```

---

## Kullanım

### Arşivleme (`-b`)
```bash
./tarsau -b dosya1 dosya2 dosya3 -o arsiv.sau
```
**[Belirtilen metin dosyalarını okuyarak tek bir .sau arşiv dosyasına birleştirir.]**

### Çıkarma (`-a`)
```bash
./tarsau -a arsiv.sau [hedef_dizin]
```
**[Belirtilen .sau arşiv dosyasını açarak içindeki dosyaları hedef dizine çıkarır. Hedef dizin belirtilmezse mevcut dizine çıkarır.]**

---

## .sau Dosya Formatı

```
[10 bayt: içerik boyutu][|dosyaadi,izinler,boyut|...][dosya içerikleri]
```

**[Arşiv dosyası iki bölümden oluşur. İlk 10 bayt içerik bölümünün boyutunu tutar, ardından her dosyanın adı, izinleri ve boyutu pipe karakterleriyle ayrılmış şekilde gelir. Son olarak tüm dosyaların içerikleri art arda yazılır.]**

---

## Dosya Yapısı

```
File-Archiving-Program/
├── main.c        # [Komut satırı argümanlarını okur, -b veya -a komutuna yönlendirir]
├── archive.c     # [Dosyaları .sau formatında arşivleme işlemini yapar]
├── archive.h     # [ archive.c için fonksiyon bildirimleri]
├── extract.c     # [.sau arşivinden dosya çıkarma işlemini yapar]
├── extract.h     # [extract.c için fonksiyon bildirimleri]
└── Makefile      # [Projeyi derlemek için gerekli yapılandırma dosyası]
```

---

## Kısıtlamalar

- **[Maksimum 32 dosya aynı anda arşivlenebilir]**
- **[Toplam dosya boyutu 200 MB'ı geçemez.]**
- **[Yalnızca ASCII metin dosyaları desteklenir.]**

---

## 🧪 Test Örnekleri

```bash
# Test dosyaları oluştur
echo "birinci dosya" > t1.txt
echo "ikinci dosya" > t2.txt

# Arşivle
./tarsau -b t1.txt t2.txt -o arsiv.sau

# Çıkar
./tarsau -a arsiv.sau cikti_klasor

# Sonucu kontrol et
cat cikti_klasor/t1.txt
```

---

## 📄 Lisans

Bu proje Sakarya Üniversitesi Sistem Programlama dersi kapsamında geliştirilmiştir.
