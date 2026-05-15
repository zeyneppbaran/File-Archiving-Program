#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "archive.h"

#define MAX_DOSYA 32
#define MAX_BOYUT (200 * 1024 * 1024) // 200 MB

// Dosyanın metin dosyası olup olmadığını kontrol eder
int metin_dosyasi_mi(const char *dosyaadi) {
    FILE *f = fopen(dosyaadi, "r");
    if (f == NULL) return 0;

    int c;
    while ((c = fgetc(f)) != EOF) {
        // ASCII aralığı dışında karakter varsa metin değil
        if (c!='\t' && c!='\n' && c!='\r' && (c < 32 || c > 126)) {
            fclose(f);
            return 0;
        }
    }
    fclose(f);
    return 1;
}

void archive(int argc, char *argv[]) {

    char *dosyalar[MAX_DOSYA];
    int dosya_sayisi = 0;
    char *cikti_dosya = "a.sau";

    // --- 1. ADIM: Argümanları oku ---
    for (int i = 2; i < argc; i++) {
        if (strcmp(argv[i], "-o") == 0) {
            if (i + 1 < argc) {
                cikti_dosya = argv[i + 1];
                i++;
            } else {
                printf("Hata: -o parametresinden sonra dosya adi belirtilmedi!\n");
                return;
            }
        } else {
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
        // Dosya var mı?
        if (stat(dosyalar[i], &dosya_bilgi) != 0) {
            printf("%s giris dosyasinin formati uyumsuzdur!\n", dosyalar[i]);
            return;
        }

        // Metin dosyası mı?
        if (!metin_dosyasi_mi(dosyalar[i])) {
            printf("%s giris dosyasinin formati uyumsuzdur!\n", dosyalar[i]);
            return;
        }

        toplam_boyut += dosya_bilgi.st_size;
    }

    // 200 MB kontrolü
    if (toplam_boyut > MAX_BOYUT) {
        printf("Hata: Toplam dosya boyutu 200 MB'i geciyor!\n");
        return;
    }

    // --- 3. ADIM: İçerik bölümünü oluştur ---
    char icerik[1024 * 1024];
    icerik[0] = '\0';

    for (int i = 0; i < dosya_sayisi; i++) {
        stat(dosyalar[i], &dosya_bilgi);
        long boyut = dosya_bilgi.st_size;
        int izinler = dosya_bilgi.st_mode & 0777;

        char kayit[512];
        sprintf(kayit, "|%s,%o,%ld", dosyalar[i], izinler, boyut);
        strcat(icerik, kayit);
    }
    strcat(icerik, "|");

    // --- 4. ADIM: Arşiv dosyasını yaz ---
    FILE *cikti = fopen(cikti_dosya, "w");
    if (cikti == NULL) {
        printf("Hata: Cikti dosyasi olusturulamadi!\n");
        return;
    }

    int icerik_boyutu = strlen(icerik);
    fprintf(cikti, "%010d", icerik_boyutu);
    fprintf(cikti, "%s", icerik);

    for (int i = 0; i < dosya_sayisi; i++) {
        FILE *giris = fopen(dosyalar[i], "r");
        char c;
        while ((c = fgetc(giris)) != EOF) {
            fputc(c, cikti);
        }
        fclose(giris);
    }

    fclose(cikti);
    printf("Dosyalar birlestirildi.\n");
}