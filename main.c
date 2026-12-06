#include <stdio.h>

int main(void)
{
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
    return 0; }
    }