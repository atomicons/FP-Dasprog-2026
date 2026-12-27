#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <ctype.h>
#include <string.h>


#define ll long long
#if defined(_WIN32)
#define LL_FORMAT "I64d"
#else
#define LL_FORMAT "lld"
#endif
#define MAX_INVENTORY 1500
#define FILE_NAME "data.txt" 
#define MAX_KELOMPOK 20
#define MAX_NAMA 150
#define MAX_DESKRIPSI 300
#define MAX_KALIMAT (MAX_KELOMPOK + MAX_NAMA + MAX_DESKRIPSI + 64)

typedef struct {
    char kelompok[MAX_KELOMPOK];
    char nama[MAX_NAMA];
    char deskripsi[MAX_DESKRIPSI];
    ll harga;
}barang;

 barang inventory[MAX_INVENTORY];
 int jumlah_barang = 0;
 const char *daftar_kelompok[5] = {"semen", "cat", "keramik", "sanitasi", "elektronik"};

void save(){
    FILE *pFile = fopen(FILE_NAME, "w");

    if(pFile == NULL){
        printf("FILE ERROR\n");
        return ;
    }

    for(int i = 0; i < jumlah_barang; i++){
        fprintf(pFile, "%s|%s|%s|%" LL_FORMAT "\n", inventory[i].kelompok,
             inventory[i].nama, inventory[i].deskripsi, inventory[i].harga);
    }

    fclose(pFile);

}

void load() {
    FILE *pFile = fopen(FILE_NAME, "r");
    char buffer[MAX_KALIMAT] = {0};
    jumlah_barang = 0;

    if(pFile == NULL){
        return ;
    }

    while(fgets(buffer, sizeof(buffer), pFile) != NULL &&  jumlah_barang < MAX_INVENTORY) {
        buffer[strcspn(buffer, "\r\n")] = '\0';
        if (strlen(buffer) == 0) continue;
        inventory[jumlah_barang].kelompok[0] = '\0';
        inventory[jumlah_barang].nama[0] = '\0';
        inventory[jumlah_barang].deskripsi[0] = '\0';
        inventory[jumlah_barang].harga = 0;

        char *token = strtok(buffer, "|");
        if (token != NULL) strcpy(inventory[jumlah_barang].kelompok, token);

        token = strtok(NULL, "|");
        if (token != NULL) strcpy(inventory[jumlah_barang].nama, token);

        token = strtok(NULL, "|");
        if (token != NULL) strcpy(inventory[jumlah_barang].deskripsi, token);

        token = strtok(NULL, "|");
        if (token != NULL) inventory[jumlah_barang].harga = strtoll(token, NULL, 10);

        jumlah_barang++;
    }
        fclose(pFile);
    }
    
void menu_tambah(int posisi) {
    system("cls");
    printf("========================\n");
    printf("  INVENTORY MANAGEMENT  \n");
    printf("========================\n\n");
    printf("---------------\n");
    printf("  TAMBAH DATA  \n");
    printf("---------------\n");

    for (int i = 0; i < 6; i++) {
        if (i < 5) {
            if (i == posisi) {
                printf(">> %d. %s <<\n", i + 1, daftar_kelompok[i]);
            } else {
                printf("   %d. %s\n", i + 1, daftar_kelompok[i]);
            }
        } else {
            if (i == posisi) {
                printf(">> 0. Batal / Kembali <<\n");
            } else {
                printf("   0. Batal / Kembali\n");
            }
        }
    }
    printf("------------------------------\n");
    printf("Panah Atas/Bawah + Enter, atau\n");
    printf("tekan angka 1-5 (0 batal).\n");
}

void tambah() {
    if (jumlah_barang >= MAX_INVENTORY) {
        printf("INVENTORY FULL!\n");
        _getch();
        return;
    }

    int posisi = 0;
    int pilihan = -1;

    while (pilihan == -1) {
        menu_tambah(posisi);
        int ch = _getch();

        if (ch == 0 || ch == 224) {
            ch = _getch();
            if (ch == 72) {        // Arrow Atas
                posisi = (posisi - 1 + 6) % 6;
            } else if (ch == 80) { // Arrow Bawah
                posisi = (posisi + 1) % 6;
            }
        } else if (ch == 13) {     // Enter
            pilihan = posisi;
        } else if (ch >= '1' && ch <= '5') {
            pilihan = ch - '1';
        } else if (ch == '0') {    // Shortcut Batal
            pilihan = 5;
        }
    }

    if (pilihan == 5) return; // Batal tambah data

    // Simpan kelompok yang dipilih
    strcpy(inventory[jumlah_barang].kelompok, daftar_kelompok[pilihan]);

    // Lanjut input detail barang
    system("cls");
    printf("========================\n");
    printf("      TAMBAH DATA       \n");
    printf("========================\n\n");
    printf("Kelompok : %s\n", inventory[jumlah_barang].kelompok);

    printf("Nama     : ");
    fgets(inventory[jumlah_barang].nama, MAX_NAMA, stdin);
    inventory[jumlah_barang].nama[strcspn(inventory[jumlah_barang].nama, "\r\n")] = '\0';

    printf("Deskripsi: ");
    fgets(inventory[jumlah_barang].deskripsi, MAX_DESKRIPSI, stdin);
    inventory[jumlah_barang].deskripsi[strcspn(inventory[jumlah_barang].deskripsi, "\r\n")] = '\0';

    printf("Harga    : ");
    if (scanf("%" LL_FORMAT, &inventory[jumlah_barang].harga) != 1) {
        inventory[jumlah_barang].harga = 0;
        while (getchar() != '\n');
        printf("\nHarga tidak valid! Tekan tombol apa saja...");
        _getch();
        return;
    }
    while (getchar() != '\n');

    jumlah_barang++;
    save();

    printf("\nData berhasil ditambahkan! Tekan tombol apa saja...");
    _getch();
}


void tampil_daftar(){
    for (int i = 0; i < 5; i++) {
        printf("--- [%d] KELOMPOK: %s ---\n", i + 1, daftar_kelompok[i]);
        int no = 1;

        for (int j = 0; j < jumlah_barang; j++) {
            if (strcmp(inventory[j].kelompok, daftar_kelompok[i]) == 0) {
                printf("  [%d] %s | Rp %" LL_FORMAT "\n      Deskripsi: %s\n",
                       no, inventory[j].nama, inventory[j].harga, inventory[j].deskripsi);
                no++;
            }
        }

        if (no == 1) {
            printf("      (Kosong)\n");
        }
        printf("\n");
    }
}


int pilih_barang() {
    int pil_kel, pil_brg;

    printf("Pilih No kelompok (0 untuk batal): ");
    if (scanf("%d", &pil_kel) != 1) {
        while (getchar() != '\n');
        printf("Input nggak valid!\n");
        _getch();
        return -1;
    }
    while (getchar() != '\n');
    if (pil_kel <= 0 || pil_kel > 5) return -1;

    printf("Pilih No barang   (0 untuk batal): ");
    if (scanf("%d", &pil_brg) != 1) {
        while (getchar() != '\n');
        printf("Input tidak valid!\n");
        _getch();
        return -1;
    }
    while (getchar() != '\n');
    if (pil_brg <= 0) return -1;

    
    const char *nama_kel = daftar_kelompok[pil_kel - 1];
    int hitung = 0;
    for (int i = 0; i < jumlah_barang; i++) {
        if (strcmp(inventory[i].kelompok, nama_kel) == 0) {
            hitung++;
            if (hitung == pil_brg) {
                return i; 
            }
        }
    }

    printf("\nBarang nomor %d di kelompok %s nggak ditemukan!\n", pil_brg, nama_kel);
    _getch();
    return -1;
}


void tampilkan(){
    system("cls");
    printf("========================\n");
    printf("  INVENTORY MANAGEMENT  \n");
    printf("========================\n\n");
   
    if(jumlah_barang == 0){
        printf("BELUM ADA DATA");
        _getch();
        return;       
    }

    tampil_daftar();

    printf("Tekan tombol apa saja untuk kembali...");
    _getch();
}

void ubah(){
    system("cls");
    printf("========================\n");
    printf("       UBAH DATA        \n");
    printf("========================\n\n");

     if(jumlah_barang == 0){
        printf("BELUM ADA DATA");
        _getch();
        return;       
    }

tampil_daftar();

    int idx = pilih_barang();
    if (idx == -1) return;

    char buffer[MAX_DESKRIPSI];
    printf("\nKosongkan (Enter) jika tidak ada perubahan.\n");

    printf("Nama baru [%s]: ", inventory[idx].nama);
    fgets(buffer, MAX_NAMA, stdin);
    buffer[strcspn(buffer, "\r\n")] = '\0';
    if (strlen(buffer) > 0) strcpy(inventory[idx].nama, buffer);

    printf("Deskripsi baru [%s]: ", inventory[idx].deskripsi);
    fgets(buffer, MAX_DESKRIPSI, stdin);
    buffer[strcspn(buffer, "\r\n")] = '\0';
    if (strlen(buffer) > 0) strcpy(inventory[idx].deskripsi, buffer);

    printf("Harga baru [Rp %" LL_FORMAT "]: ", inventory[idx].harga);
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strcspn(buffer, "\r\n")] = '\0';
    if (strlen(buffer) > 0) inventory[idx].harga = strtoll(buffer, NULL, 10);

    save();
    printf("\nData berhasil diubah! Tekan tombol apa saja...");
    _getch();
}

void hapus(){
    system("cls");
    printf("========================\n");
    printf("       HAPUS DATA       \n");
    printf("========================\n\n");

     if(jumlah_barang == 0){
        printf("BELUM ADA DATA");
        _getch();
        return;       
    }

tampil_daftar();

    int idx = pilih_barang();
    if (idx == -1) return;

    for (int i = idx; i < jumlah_barang - 1; i++) {
        inventory[i] = inventory[i + 1];
    }

    jumlah_barang--;
    save();
    printf("\nData berhasil dihapus! Tekan tombol apa saja...");
    _getch();
}


void menu(int posisi){
const char *main_menu[5] = {
    "Tambah Data(T)",
    "Ubah Data(U)",
    "Hapus Data(H)",
    "Tampilkan Data(L)",
    "Keluar(K)",
};

system("cls");
 printf("========================\n");
    printf("  INVENTORY MANAGEMENT  \n");
    printf("========================\n");
    printf("\n");
    printf("-------------\n");
    printf("  MAIN MENU  \n");
    printf("-------------\n");

    for(int i = 0; i < 5 ; i++){
        if(i == posisi) {
            printf(">> %s << \n", main_menu[i]);
        } else {
            printf("   %s \n", main_menu[i]);
        }
    }

    printf("------------------------------\n");
    printf("   Panah Atas/Bawah + Enter\n");
    printf("Atau Huruf yang Diberi Kurung\n");
    printf("------------------------------\n");
   
}


int main (){
   

// Control
    int posisi = 0;
    int running = 1;

    load();

    while(running) {
        menu(posisi);
        int ch = _getch();
        int pilihan = -1;

        if (ch == 0 || ch == 224) {
            ch = _getch();
            if (ch == 72) {        // Arrow Atas
                posisi = (posisi - 1 + 5) % 5;
            } else if (ch == 80) { // Arrow Bawah
                posisi = (posisi + 1) % 5;
            }
        } else if (ch == 13) {     //Enter
            pilihan = posisi;
        } else {                   // Huruf Kurung
            char c = tolower(ch);
            if (c == 't') pilihan = 0;
            else if (c == 'u') pilihan = 1;
            else if (c == 'h') pilihan = 2;
            else if (c == 'l') pilihan = 3;
            else if (c == 'k') pilihan = 4;
        }

        if (pilihan != -1) {
            posisi = pilihan; 
            system("cls");

            switch (pilihan) {
                case 0:
                    tambah();
                    break;
                case 1:
                    ubah();
                    break;
                case 2:
                    hapus();
                    break;
                case 3:
                    tampilkan();
                    break;
                case 4:
                    printf("Terima kasih!\n");
                    running = 0;
                    break;
            }
        }
    }



    return 0;
}