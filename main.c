#include <stdio.h>
#include <string.h>
#include "archive.h"
#include "extract.h"

int main (int argc, char *argv[]) {
    // hic arguman girilmemisse kullanımı goster
    if (argc < 2) {
        printf("Kullanim: \n");
        printf("   tarsau -b dosya1 dosya2 ... -o arsiv.sau\n");
        printf("   tarsau -a arsiv.sau [dizin]\n");
        return 1;
    }

    // -b parametresi: arşivleme
    if(strcmp(argv[1], "-b") == 0) {
        archive(argc, argv);
    }

    // -a parametresi: çıkarma
    else if(strcmp(argv[1], "-a") == 0) {
        extract(argc, argv);
    }

    //tanınmayan bir parametre gelirse
    else {
        printf("Hata: Bilineyen parametre '%s'\n", argv[1]);
        return 1;
    }

    return 0;
}