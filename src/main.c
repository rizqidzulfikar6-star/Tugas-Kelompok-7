#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_JADWAL 100
#define MAX_TUGAS 100
#define FILE_JADWAL "jadwal.txt"
#define FILE_TUGAS "tugas.txt"

// 1. Tipe Data Enum untuk Status Tugas
typedef enum {
    BELUM_SELESAI = 0,
    SELESAI = 1
} StatusTugas;

// 2. Tipe Data Struct untuk Jadwal Kuliah
typedef struct {
    char mataKuliah[12];
    char hari[21];
    char jam[21];
    char ruang[21];
} Jadwal;

// 3. Tipe Data Struct untuk Tugas
typedef struct {
    char namaTugas;
    char mataKuliah[12];
    char deadline[3];
    StatusTugas status;
} Tugas;

// Fungsi pembantu untuk membersihkan buffer input
void bersihkanBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Fungsi pembantu pembandingan string tanpa membedakan huruf besar/kecil
int samaAbaikanKapital(const char *s1, const char *s2) {
    while (*s1 && *s2) {
        if (tolower((unsigned char)*s1) != tolower((unsigned char)*s2)) {
            return 0;
        }
        s1++;
        s2++;
    }
    return *s1 == *s2;
}

// Menyimpan data jadwal kuliah ke file teks
void simpanDataJadwal(const Jadwal listJadwal[], int jumlahJadwal) {
    FILE *fp = fopen(FILE_JADWAL, "w");
    if (fp == NULL) {
        printf("[Error] Gagal membuka file %s untuk menyimpan data!\n", FILE_JADWAL);
        return;
    }
    for (int i = 0; i < jumlahJadwal; i++) {
        fprintf(fp, "%s;%s;%s;%s\n", listJadwal[i].mataKuliah, listJadwal[i].hari, listJadwal[i].jam, listJadwal[i].ruang);
    }
    fclose(fp);
}

// Memuat data jadwal kuliah dari file teks
void muatDataJadwal(Jadwal listJadwal[], int *jumlahJadwal) {
    FILE *fp = fopen(FILE_JADWAL, "r");
    if (fp == NULL) {
        *jumlahJadwal = 0;
        return;
    }
    *jumlahJadwal = 0;
    char line[128];
    while (fgets(line, sizeof(line), fp) != NULL) {
        line[strcspn(line, "\r\n")] = 0; // Hapus karakter newline
        if (strlen(line) == 0) continue;
        
        char *token = strtok(line, ";");
        if (token) strncpy(listJadwal[*jumlahJadwal].mataKuliah, token, sizeof(listJadwal[*jumlahJadwal].mataKuliah) - 1);
        
        token = strtok(NULL, ";");
        if (token) strncpy(listJadwal[*jumlahJadwal].hari, token, sizeof(listJadwal[*jumlahJadwal].hari) - 1);
        
        token = strtok(NULL, ";");
        if (token) strncpy(listJadwal[*jumlahJadwal].jam, token, sizeof(listJadwal[*jumlahJadwal].jam) - 1);
        
        token = strtok(NULL, ";");
