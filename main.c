#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "telemetry.h"
static void surus_menusu(void)
{
    int secim;
    int karakter;

    while ((karakter = getchar()) != '\n' && karakter != EOF) {
    }
    while(1){
        puts("\n--- SURUS MENUSU ---");
        puts("1. Gaza bas");
        puts("2. Frene bas");
        puts("3. Rejeneratif frenleme");
        puts("4. Telemetri ve istatistikler");
        puts("5. Sistemi kapat");
        printf("Seciminiz: ");

        secim=getchar();
        if (secim==EOF){
            return;
        }
                if (secim != '\n') {
            while ((karakter = getchar()) != '\n' && karakter != EOF) {
                if (karakter != ' ' && karakter != '\t') {
                    secim = '?';
                }
            }
        }
        switch(secim){
            case '1':
            gaza_bas();
            break;
            case '2':
            frene_bas();
            break;
            case '3':
            rejen_fren();
            break;
                case '4':
                telemetri_ve_istatistik_yazdir();
                break;
                case '5':
                sistemi_kapat();
                return;
                default:
                puts("Lutfen 1 ile 5 arasinda secim yapiniz.");
                break;
        }
    }
}

int main(void)
{
    srand((unsigned int)time(NULL));
    float batarya_sicakligi;

    printf("Batarya sicakligi kac derece? ");

    if (scanf("%f", &batarya_sicakligi) != 1) {
        puts("Lutfen bir sayi gir.");
        return 1;
    }
    if (batarya_sicakligi < -100.0f || batarya_sicakligi > 200.0f) {
        puts("HATA: Sicaklik -100 ile 200 derece arasinda olmali.");
        return 1;
    }
    int sarj_yuzdesi;
    printf("Sarj yuzdesi kac?");
    if(scanf("%d", &sarj_yuzdesi) !=1){
        puts("Lutfen bir sayi gir.");
    return 1;   }
    if(sarj_yuzdesi<0|| sarj_yuzdesi>100){
        puts("Hatali sensor verisi: Sarj 0 ile 100 arasinda olmali.");
        return 1;
    }
    char kapi_durumu;
    printf("Kapi durumu? (A:Acik, K:Kapali)");
    if(scanf(" %c", &kapi_durumu)!=1 || (kapi_durumu !='A' && kapi_durumu !='K')){
        puts("Lutfen A veya K gir.");
        return 1;
    }
    
    
    int fren_pedali;
    printf("Fren pedali basili mi? (Basili:1, Basili degil:0)");
    if(scanf("%d", &fren_pedali)!=1 || (fren_pedali !=0 && fren_pedali !=1)){
        puts("Lutfen 0 veya 1 gir.");
        return 1;
    }
    if(batarya_sicakligi>60.0f){
        puts("KRITIK HATA: Motor asiri isindi!Surus engellendi.");
    } else if (sarj_yuzdesi < 10) {
        puts("UYARI: Batarya kritik seviyede! Surus baslatilamaz.");
    } else if (kapi_durumu == 'A'){
        puts("HATA: Kapilar Acik! Lutfen Kapatiniz.");
     } else if (fren_pedali == 0) {
        puts("BILGI: Guvenlik icin frene basarak tekrar deneyin.");
    } else {
        puts("BASARILI: SISTEM HAZIR. MOTOR BASLATILIYOR...");
        sistemi_kur(batarya_sicakligi, sarj_yuzdesi);
        surus_menusu(); 
    return 0; }
    }