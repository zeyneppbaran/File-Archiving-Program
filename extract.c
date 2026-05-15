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

    char *arsiv_dosya = argv[2];
    char *hedef_dizin = "."; // varsayılan: bulunduğun dizin

    if (argc >= 4) {
        hedef_dizin = argv[3];
    }

    // --- 2. ADIM: Arşiv dosyasını aç ---
    FILE *arsiv = fopen(arsiv_dosya, "r");
    if (arsiv == NULL) {
        printf("Arsiv dosyasi uygunsuz veya bozuk!\n");
        return;
    }

    // --- 3. ADIM: İlk 10 baytı oku (içerik bölümü boyutu) ---
    char boyut_str[11];
    if (fread(boyut_str, 1, 10, arsiv) != 10) {
        printf("Arsiv dosyasi uygunsuz veya bozuk!\n");
        fclose(arsiv);
        return;
    }
    boyut_str[10] = '\0';
    int icerik_boyutu = atoi(boyut_str);

    // --- 4. ADIM: İçerik bölümünü oku ---
    char *icerik = malloc(icerik_boyutu + 1);
    if (fread(icerik, 1, icerik_boyutu, arsiv) != icerik_boyutu) {
        printf("Arsiv dosyasi uygunsuz veya bozuk!\n");
        fclose(arsiv);
        free(icerik);
        return;
    }
    icerik[icerik_boyutu] = '\0';

    // --- 5. ADIM: Hedef dizini oluştur ---
    if (strcmp(hedef_dizin, ".") != 0) {
        mkdir(hedef_dizin, 0755);
    }

    // --- 6. ADIM: İçerik bölümünü parse et ve dosyaları çıkar ---
    // Format: |dosyaadi,izinler,boyut|dosyaadi,izinler,boyut|...
    char *ptr = icerik + 1; // ilk '|' i atla

    while (*ptr != '\0') {
        // Dosya adını oku
        char dosyaadi[256];
        int izinler;
        long boyut;

        // ',' e kadar dosya adını al
        int j = 0;
        while (*ptr != ',' && *ptr != '\0') {
            dosyaadi[j++] = *ptr++;
        }
        dosyaadi[j] = '\0';
        ptr++; // ',' atla

        // izinleri oku
        sscanf(ptr, "%o", &izinler);
        while (*ptr != ',' && *ptr != '\0') ptr++;
        ptr++; // ',' atla

        // boyutu oku
        sscanf(ptr, "%ld", &boyut);
        while (*ptr != '|' && *ptr != '\0') ptr++;
        ptr++; // '|' atla

        // Dosyayı oluştur
        char tam_yol[512];
        sprintf(tam_yol, "%s/%s", hedef_dizin, dosyaadi);

        FILE *cikti = fopen(tam_yol, "w");
        if (cikti == NULL) {
            printf("Hata: %s dosyasi olusturulamadi!\n", dosyaadi);
            continue;
        }

        // Arşivden dosya içeriğini oku ve yaz
        for (long k = 0; k < boyut; k++) {
            int c = fgetc(arsiv);
            if (c == EOF) break;
            fputc(c, cikti);
        }

        fclose(cikti);

        // İzinleri geri yükle
        chmod(tam_yol, izinler);
    }

    fclose(arsiv);
    free(icerik);
    printf("%s dizininde dosyalar acildi.\n", hedef_dizin);
}