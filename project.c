#include <stdio.h>
#include <stdlib.h>

#define satirlar 20
#define sutunlar 3

int main(void) {

    FILE* fproject;
    double veriler[satirlar][sutunlar];
    int satir_sayisi = 0; 
    int secim, sutun;

    fproject = fopen("data.txt", "r"); 

    if (fproject == NULL) {
        puts("Hata, dosya acilamadi.");
        return 1; 
    }

    while (satir_sayisi < satirlar && 
           fscanf(fproject, "%lf %lf %lf", 
                  &veriler[satir_sayisi][0], 
                  &veriler[satir_sayisi][1], 
                  &veriler[satir_sayisi][2]) == 3) {
        satir_sayisi++;
    }
    fclose(fproject);

    do {
        printf("\nKISISEL VERI ANALIZ SISTEMI \n");
        printf("1-Tum veriyi listele\n");
        printf("2-Toplam ve ortalama degerleri goster\n");
        printf("3-En dusuk ve en yuksek degerleri goster\n");
        printf("4-Uyku suresi icin belirlenen esik degere gore analiz yap\n");
        printf("5-En yuksek 3 deger ortalamasi hesapla\n");  
        printf("0-Cikis\n");
        printf("Seciminiz: ");
        
        if (scanf("%d", &secim) != 1) {
            while(getchar() != '\n'); 
            continue;
        }

        switch (secim) {
            case 1: {
                printf("\nGun\tUyku(saat)\tSpor(saat)\n");
                printf("-------------------------------------------\n");
                for (int i = 0; i < satir_sayisi; i++) {
                    printf("%.0lf\t%.1lf\t\t%.1lf\n", veriler[i][0], veriler[i][1], veriler[i][2]);
                }
                break;
            }
            case 2: {
                double uykuSuresi = 0, sporSuresi = 0;

                for (int i = 0; i < satir_sayisi; i++) {
                    uykuSuresi += veriler[i][1]; 
                    sporSuresi += veriler[i][2]; 
                }
                printf("\nToplam Uyku: %.1lf saat ve Ortalama: %.2lf saat\n", uykuSuresi, uykuSuresi/satir_sayisi);
                printf("Toplam Spor: %.1lf saat ve Ortalama: %.2lf saat\n", sporSuresi, sporSuresi/satir_sayisi);
                break;
            }
            case 3: {
                printf("\nHangi veri icin en dusuk ve en yuksek degerler hesaplansin?\n(1: Uyku, 2: Spor): ");
                scanf("%d", &sutun); 
                
                if (sutun < 1 || sutun > 2) { 
                    printf("Gecersiz secim! Sadece 1 veya 2 girilebilir.\n"); 
                    break; 
                }
                int min_gun, max_gun;
                double en_dusuk_deger, en_yuksek_deger;
                en_dusuk_deger = en_yuksek_deger = veriler[0][sutun];
                min_gun = max_gun = (int)veriler[0][0];

                for (int i = 1; i < satir_sayisi; i++) {
                    if (veriler[i][sutun] < en_dusuk_deger) { 
                        en_dusuk_deger = veriler[i][sutun]; 
                        min_gun = (int)veriler[i][0]; 
                    }
                    if (veriler[i][sutun] > en_yuksek_deger) { 
                        en_yuksek_deger = veriler[i][sutun]; 
                        max_gun = (int)veriler[i][0]; 
                    }
                }
                printf("\nEn Dusuk: %.1lf (Gun %d)\nEn Yuksek: %.1lf (Gun %d)\n", en_dusuk_deger, min_gun, en_yuksek_deger, max_gun);
                break;
            }
            case 4: {
                printf("\nUyku saati icin esik degeri girin : ");
                double esik;
                scanf("%lf", &esik);
                int sayac = 0;
                for (int i = 0; i < satir_sayisi; i++) {
                    if (veriler[i][1] > esik) sayac++;
                }
                printf("\n%.1lf saatten fazla uyudugunuz gun sayisi: %d\n", esik, sayac);
                break;
            }
            case 5: {
                printf("Veri tipi sec (1: Uyku, 2: Spor): ");
                scanf("%d", &sutun);
    
                if (sutun < 1 || sutun > 2) {
                    printf("Gecersiz secim\n");
                    break;
                }
                
                double degerler[20];  
                
                for (int i = 0; i < satir_sayisi; i++) {
                    degerler[i] = veriler[i][sutun];
                }
                
                for (int i = 0; i < satir_sayisi - 1; i++) {
                    for (int j = i + 1; j < satir_sayisi; j++) {
                        if (degerler[i] < degerler[j]) {
                            double temp = degerler[i];
                            degerler[i] = degerler[j];
                            degerler[j] = temp;
                        }
                    }
                }
                
                double toplam = 0;
                
                printf("\nEn yuksek 3 deger:\n");
                for (int i = 0; i < 3; i++) {
                    printf("%d. %.1lf saat\n", i + 1, degerler[i]);
                    toplam += degerler[i];
                }
                
                printf("\nOrtalama: %.2lf saat\n", toplam / 3);
                break;
            }
            case 0: {
            break;
            }
            default: {
                printf("Lutfen 0-5 arasi bir rakam girin.\n");
            }
        }
    } while (secim != 0);

    return 0;
}
