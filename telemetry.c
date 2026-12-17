#include <stdio.h>
#include <stdlib.h>
#include "telemetry.h"

static float hiz;
static int batarya_yuzdesi;
static float motor_sicakligi;
static float batarya_sicakligi;
static float hizlanma_kayitlari[MAX_KAYIT];
static int hizlanma_kayit_sayisi;
static int toplam_gaza_basma;
static float yavaslama_kayitlari[MAX_KAYIT];
static int yavaslama_kayit_sayisi;
static int toplam_frene_basma;

static float rejen_kayitlari[MAX_KAYIT];
static int rejen_kayit_sayisi;
static int toplam_rejen_fren;

void sistemi_kur(float baslangic_sicaklik, int baslangic_sarj)
{
    hiz = 0.0f;
    batarya_yuzdesi = baslangic_sarj;
    motor_sicakligi = baslangic_sicaklik;
    batarya_sicakligi = baslangic_sicaklik;
    hizlanma_kayit_sayisi = 0;
    toplam_gaza_basma = 0;
    yavaslama_kayit_sayisi = 0;
    toplam_frene_basma = 0;
    rejen_kayit_sayisi = 0;
    toplam_rejen_fren = 0;
}
void gaza_bas(void){
    if(batarya_yuzdesi<2){
        batarya_yuzdesi=0;
        puts("UYARI: Batarya tukendi.");
        return;
    }
    float artis=(rand()%81+20)/10.0f;
    toplam_gaza_basma++;
    if(hizlanma_kayit_sayisi<MAX_KAYIT){
        hizlanma_kayitlari[hizlanma_kayit_sayisi]=artis;
        hizlanma_kayit_sayisi++;
    }
    hiz+=artis;
    if(hiz>70.0f){
        hiz=70.0f;
    }
    batarya_yuzdesi-=2;
    motor_sicakligi+=5.0f;
    batarya_sicakligi+=2.0f;

    if(motor_sicakligi>90.0f||batarya_sicakligi>70.0f){
        puts("KRITIK HATA: Arisi isinma!");
        exit(EXIT_FAILURE);
    }
    puts("Gaza basildi. Guncel durumu gormek icin 4'u sec.");
}
void frene_bas(void){
    if(hiz<=0.0f){
        puts("UYARI: Arac zaten duruyor.");
        return;
    }
    float azalis = (rand() % 101 + 50) / 10.0f;
        toplam_frene_basma++;

    if (yavaslama_kayit_sayisi < MAX_KAYIT) {
        yavaslama_kayitlari[yavaslama_kayit_sayisi] = azalis;
        yavaslama_kayit_sayisi++;
    }
    hiz -= azalis;

    if (hiz < 0.0f) {
        hiz = 0.0f;
    }

    motor_sicakligi -= 3.0f;
    batarya_sicakligi -= 1.0f;

    if (motor_sicakligi < 20.0f) {
        motor_sicakligi = 20.0f;
    }

    if (batarya_sicakligi < 20.0f) {
        batarya_sicakligi = 20.0f;
    }

    puts("Frene basildi. Guncel durumu gormek icin 4'u sec.");
}
void rejen_fren(void){
    if(hiz<=0.0f){
        puts("UYARI: Arac zaten duruyor.");
        return;
    }
    float azalis=(rand()%81+20)/10.0f;
        toplam_rejen_fren++;

    if (rejen_kayit_sayisi < MAX_KAYIT) {
        rejen_kayitlari[rejen_kayit_sayisi] = azalis;
        rejen_kayit_sayisi++;
    }
    hiz-=azalis;
    if(hiz<0.0f){
        hiz=0.0f;
    }
    if(batarya_yuzdesi<100){
        batarya_yuzdesi+=1;
    }
    motor_sicakligi-=2.0f;
    batarya_sicakligi+=1.0f;
    if(motor_sicakligi<20.0f){
        motor_sicakligi=20.0f;
    }
    if(motor_sicakligi>90.0f||batarya_sicakligi>70.0f){
        puts("KRITIK HATA: Asiri isinma!");
        exit(EXIT_FAILURE);
    }
    puts("Rejeneratif fren uygulandi. Guncel durumu gormek icin 4'u sec.");
}
static void istatistikleri_yazdir(void);
void telemetri_ve_istatistik_yazdir(void)
{
    puts("\n--- ANLIK TELEMETRI ---");
    printf("Hiz: %.1f km/s\n", hiz);
    printf("Batarya: %d%%\n", batarya_yuzdesi);
    printf("Motor sicakligi: %.1f derece\n", motor_sicakligi);
        printf("Batarya sicakligi: %.1f derece\n", batarya_sicakligi);
    istatistikleri_yazdir();
}

static void istatistikleri_yazdir(void)
{
    float toplam = 0.0f;
    float ortalama=0.0f;

    for(int i=0; i<hizlanma_kayit_sayisi; i++){
        toplam+=hizlanma_kayitlari[i];
    }
    if(hizlanma_kayit_sayisi>0){
        ortalama=toplam/hizlanma_kayit_sayisi;
    }
    puts("\n--- SURUS ISTATISTIKLERI ---");
    printf("Gaza basma sayisi: %d\n", toplam_gaza_basma);
    printf("Ortalama hiz artisi: %.2f km/s\n", ortalama);
        float fren_toplami = 0.0f;
    float fren_ortalamasi = 0.0f;

    for (int i = 0; i < yavaslama_kayit_sayisi; i++) {
        fren_toplami += yavaslama_kayitlari[i];
    }

    if (yavaslama_kayit_sayisi > 0) {
        fren_ortalamasi = fren_toplami / yavaslama_kayit_sayisi;
    }

    float rejen_toplami = 0.0f;
    float rejen_ortalamasi = 0.0f;

    for (int i = 0; i < rejen_kayit_sayisi; i++) {
        rejen_toplami += rejen_kayitlari[i];
    }

    if (rejen_kayit_sayisi > 0) {
        rejen_ortalamasi = rejen_toplami / rejen_kayit_sayisi;
    }

    printf("Normal fren sayisi: %d\n", toplam_frene_basma);
    printf("Normal fren ortalamasi: %.2f km/s\n", fren_ortalamasi);
    printf("Rejeneratif fren sayisi: %d\n", toplam_rejen_fren);
    printf("Rejeneratif fren ortalamasi: %.2f km/s\n", rejen_ortalamasi);
}
void sistemi_kapat(void)
{
    puts("\nSistem kapatiliyor. Son surus istatistikleri:");
    istatistikleri_yazdir();
    puts("Motor guvenli bir sekilde kapatildi.");
}