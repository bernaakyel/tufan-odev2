#include <stdio.h>
#include "telemetry.h"

static float hiz;
static int batarya_yuzdesi;
static float motor_sicakligi;
static float batarya_sicakligi;

void sistemi_kur(float baslangic_sicaklik, int baslangic_sarj)
{
    hiz = 0.0f;
    batarya_yuzdesi = baslangic_sarj;
    motor_sicakligi = baslangic_sicaklik;
    batarya_sicakligi = baslangic_sicaklik;
}

void telemetri_ve_istatistik_yazdir(void)
{
    puts("\n--- ANLIK TELEMETRI ---");
    printf("Hiz: %.1f km/s\n", hiz);
    printf("Batarya: %d%%\n", batarya_yuzdesi);
    printf("Motor sicakligi: %.1f derece\n", motor_sicakligi);
    printf("Batarya sicakligi: %.1f derece\n", batarya_sicakligi);
}