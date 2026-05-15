#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "archive.h"

#define MAX_DOSYA 32
#define MAX_BOYUT (200 * 1024 * 1024) // 200 MB

void archive(int argc, char *argv[]) {

    char *dosyalar[MAX_DOSYA];  // giriş dosyalarının listesi
    int dosya_sayisi = 0;
    char *cikti_dosya = "a.sau"; // varsayılan çıktı adı

    // --- 1. ADIM: Argümanları oku ---
    for (int i = 2; i < argc; i++) {
        if (strcmp(argv[i], "-o") == 0) {
            // -o'dan sonraki argüman çıktı dosyasının adı
            if (i + 1 < argc) {
                cikti_dosya = argv[i + 1];
                i++; // -o'nun değerini atla
            }
        } else {
            // giriş dosyası
            if (dosya_sayisi >= MAX_DOSYA) {
                printf("Hata: En fazla 32 dosya arsivlenebilir!\n");
                return;
            }
            dosyalar[dosya_sayisi++] = argv[i];
        }
    }

    if (dosya_sayisi == 0) {
        printf("Hata: Hic giris dosyasi belirtilmedi!\n");
        return;
    }

    // --- 2. ADIM: Dosyaları kontrol et ---
    long toplam_boyut = 0;
    struct stat dosya_bilgi;

    for (int i = 0; i < dosya_sayisi; i++) {
        // Dosya var mı ve metin dosyası mı?
        FILE *f = fopen(dosyalar[i], "r");
        if (f == NULL) {
            printf("%s giris dosyasinin formati uyumsuzdur!\n", dosyalar[i]);
            return;
        }
        fclose(f);

        // Dosya boyutunu al
        stat(dosyalar[i], &dosya_bilgi);
        toplam_boyut += dosya_bilgi.st_size;
    }

    if (toplam_boyut > MAX_BOYUT) {
        printf("Hata: Toplam dosya boyutu 200 MB'i geciyor!\n");
        return;
    }

    // --- 3. ADIM: İçerik bölümünü oluştur ---
    // Format: |dosyaadi,izinler,boyut|dosyaadi,izinler,boyut|...
    char icerik[1024 * 1024]; // 1 MB yeterli
    icerik[0] = '\0';

    for (int i = 0; i < dosya_sayisi; i++) {
        stat(dosyalar[i], &dosya_bilgi);
        long boyut = dosya_bilgi.st_size;
        int izinler = dosya_bilgi.st_mode & 0777; // rwx izinleri

        char kayit[512];
        sprintf(kayit, "|%s,%o,%ld", dosyalar[i], izinler, boyut);
        strcat(icerik, kayit);
    }
    strcat(icerik, "|"); // son kapanış

    // --- 4. ADIM: Arşiv dosyasını yaz ---
    FILE *cikti = fopen(cikti_dosya, "w");
    if (cikti == NULL) {
        printf("Hata: Cikti dosyasi olusturulamadi!\n");
        return;
    }

    // İlk 10 bayt: içerik bölümünün boyutu
    int icerik_boyutu = strlen(icerik);
    fprintf(cikti, "%010d", icerik_boyutu);

    // İçerik bölümünü yaz
    fprintf(cikti, "%s", icerik);

    // Dosyaların içeriklerini art arda yaz
    for (int i = 0; i < dosya_sayisi; i++) {
        FILE *giris = fopen(dosyalar[i], "r");
        char c;
        while ((c = fgetc(giris)) != EOF) {
            fputc(c, cikti);
        }
        fclose(giris);
    }

    fclose(cikti);
    printf("Dosyalar birlesitirildi.\n");
}