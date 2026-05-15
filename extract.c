#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "extract.h"

void extract(int argc, char *argv[]) {

    // --- 1. ADIM: Argümanları oku ---
    if (argc < 3) {
        printf("Hata: Arsiv dosyasi belirtilmedi!\n");
        return;
    }

    if (argc > 4) {
        printf("Hata: Fazla parametre girildi!\n");
        return;
    }

    char *arsiv_dosya = argv[2];
    char *hedef_dizin = ".";

    if (argc >= 4) {
        hedef_dizin = argv[3];
    }

    // --- 2. ADIM: .sau uzantısı kontrolü ---
    char *uzanti = strrchr(arsiv_dosya, '.');
    if (uzanti == NULL || strcmp(uzanti, ".sau") != 0) {
        printf("Arsiv dosyasi uygunsuz veya bozuk!\n");
        return;
    }

    // --- 3. ADIM: Arşiv dosyasını aç ---
    FILE *arsiv = fopen(arsiv_dosya, "r");
    if (arsiv == NULL) {
        printf("Arsiv dosyasi uygunsuz veya bozuk!\n");
        return;
    }

    // --- 4. ADIM: İlk 10 baytı oku ---
    char boyut_str[11];
    if (fread(boyut_str, 1, 10, arsiv) != 10) {
        printf("Arsiv dosyasi uygunsuz veya bozuk!\n");
        fclose(arsiv);
        return;
    }
    boyut_str[10] = '\0';
    int icerik_boyutu = atoi(boyut_str);

    if (icerik_boyutu <= 0) {
        printf("Arsiv dosyasi uygunsuz veya bozuk!\n");
        fclose(arsiv);
        return;
    }

    // --- 5. ADIM: İçerik bölümünü oku ---
    char *icerik = malloc(icerik_boyutu + 1);
    if (icerik == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        fclose(arsiv);
        return;
    }

    if ((int)fread(icerik, 1, icerik_boyutu, arsiv) != icerik_boyutu) {
        printf("Arsiv dosyasi uygunsuz veya bozuk!\n");
        fclose(arsiv);
        free(icerik);
        return;
    }
    icerik[icerik_boyutu] = '\0';

    // --- 6. ADIM: Hedef dizini oluştur ---
    if (strcmp(hedef_dizin, ".") != 0) {
        if (mkdir(hedef_dizin, 0755) != 0) {
            // Dizin zaten varsa sorun değil, devam et
        }
    }

    // --- 7. ADIM: İçerik bölümünü parse et ve dosyaları çıkar ---
    char *ptr = icerik + 1; // ilk '|' i atla
    char acilan_dosyalar[32][256];
    int acilan_sayisi = 0;

    while (*ptr != '\0') {
        char dosyaadi[256];
        int izinler;
        long boyut;

        // Dosya adını oku
        int j = 0;
        while (*ptr != ',' && *ptr != '\0') {
            dosyaadi[j++] = *ptr++;
        }
        dosyaadi[j] = '\0';
        if (*ptr == ',') ptr++;

        // İzinleri oku
        sscanf(ptr, "%o", &izinler);
        while (*ptr != ',' && *ptr != '\0') ptr++;
        if (*ptr == ',') ptr++;

        // Boyutu oku
        sscanf(ptr, "%ld", &boyut);
        while (*ptr != '|' && *ptr != '\0') ptr++;
        if (*ptr == '|') ptr++;

        if (strlen(dosyaadi) == 0) break;

        // Dosyayı oluştur
        char tam_yol[512];
        sprintf(tam_yol, "%s/%s", hedef_dizin, dosyaadi);

        FILE *cikti = fopen(tam_yol, "w");
        if (cikti == NULL) {
            printf("Hata: %s dosyasi olusturulamadi!\n", dosyaadi);
            continue;
        }

        // İçeriği arşivden oku ve yaz
        for (long k = 0; k < boyut; k++) {
            int c = fgetc(arsiv);
            if (c == EOF) break;
            fputc(c, cikti);
        }

        fclose(cikti);

        // İzinleri geri yükle
        chmod(tam_yol, izinler);

        strcpy(acilan_dosyalar[acilan_sayisi++], dosyaadi);
    }

    fclose(arsiv);
    free(icerik);

    // Açılan dosyaları listele
    printf("%s dizininde ", hedef_dizin);
    for (int i = 0; i < acilan_sayisi; i++) {
        if (i > 0) printf(", ");
        printf("%s", acilan_dosyalar[i]);
    }
    printf(" dosyalari acildi.\n");
}