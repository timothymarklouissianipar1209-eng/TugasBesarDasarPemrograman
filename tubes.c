#include <stdio.h>
#include <string.h>

#define MAX 50

// ==================================================
// BAGIAN 1 - STRUKTUR DATA DAN PROGRAM UTAMA (Timothy)
// ==================================================

// Struct digunakan untuk menyimpan data laundry
struct Laundry {
    char nama[30];
    int layanan;
    float berat;
    int total;
    int status;
};

// Deklarasi fungsi yang digunakan dalam program
void tambahData(struct Laundry data[], int *jumlah);
void tampilData(struct Laundry data[], int jumlah);
void ubahStatus(struct Laundry data[], int jumlah);
void hitungPendapatan(struct Laundry data[], int jumlah);
void simpanFile(struct Laundry data[], int jumlah);
int bacaFile(struct Laundry data[]); 

int main() {
    struct Laundry data[MAX];

    // Membaca data yang sudah tersimpan dari file
    int jumlah = bacaFile(data);
    int pilihan;

    // Menampilkan menu program secara berulang
    do {
        printf("\n============================\n");
        printf("     SISTEM LAUNDRY\n");
        printf("============================\n");
        printf("1. Tambah Laundry\n");
        printf("2. Tampilkan Laundry\n");
        printf("3. Ubah Status\n");
        printf("4. Hitung Pendapatan\n");
        printf("0. Keluar\n");
        printf("============================\n");

        printf("Pilih menu: ");
        scanf("%d", &pilihan);

        // Memeriksa sisa karakter input
        if (getchar() != '\n') {
            while (getchar() != '\n');
            pilihan = -1;
        }

        // Memilih fitur berdasarkan menu yang dimasukkan
        if (pilihan == 1) {
            tambahData(data, &jumlah);
        }
        else if (pilihan == 2) {
            tampilData(data, jumlah);
        }
        else if (pilihan == 3) {
            ubahStatus(data, jumlah);
        }
        else if (pilihan == 4) {
            hitungPendapatan(data, jumlah);
        }
        else if (pilihan == 0) {
            printf("\nProgram selesai.\n");
        }
        else {
            printf("\nPilihan tidak tersedia.\n");
        }

    } while (pilihan != 0);

    return 0;
}


// ==================================================
// BAGIAN 2 - FITUR TAMBAH DATA LAUNDRY (ORANG 2)
// ==================================================

void tambahData(struct Laundry data[], int *jumlah) {

    printf("\n=== TAMBAH LAUNDRY ===\n");

    if (*jumlah >= MAX) {
        printf("Data laundry sudah penuh!\n");
        return;
    }

    // Memasukkan nama pelanggan
    printf("Nama         : ");
    fgets(data[*jumlah].nama, 30, stdin);

    // Menghapus karakter newline pada nama
    data[*jumlah].nama[strcspn(data[*jumlah].nama, "\n")] = '\0';

    // Menampilkan pilihan jenis layanan
    printf("\nJenis layanan:\n");
    printf("1. Cuci Kering  = Rp7000/kg\n");
    printf("2. Cuci Setrika = Rp9000/kg\n");

    // Memasukkan pilihan layanan
    char inputLayanan[30];

    printf("Pilih layanan : ");
    fgets(inputLayanan, sizeof(inputLayanan), stdin);

    // Menghapus karakter newline pada pilihan layanan
    inputLayanan[strcspn(inputLayanan, "\n")] = '\0';

    // Memeriksa pilihan layanan
    if (strcmp(inputLayanan, "1") == 0) {
        data[*jumlah].layanan = 1;
    }
    else if (strcmp(inputLayanan, "2") == 0) {
        data[*jumlah].layanan = 2;
    }
    else {
        printf("Pilihan layanan tidak tersedia!\n");
        return;
    }

    // Memasukkan berat laundry
    char inputBerat[30];
    char sisa;

    printf("Berat (kg)    : ");
    fgets(inputBerat, sizeof(inputBerat), stdin);

    // Mengubah koma menjadi titik jika ada
    for (int i = 0; inputBerat[i] != '\0'; i++) {
        if (inputBerat[i] == ',') {
            inputBerat[i] = '.';
        }
    }

    // Memeriksa input berat
    if (sscanf(inputBerat, " %f %c", &data[*jumlah].berat, &sisa) != 1 ||
        data[*jumlah].berat <= 0) {
        printf("Berat tidak valid!\n");
        return;
    }

    // Menghitung total harga berdasarkan jenis layanan
    if (data[*jumlah].layanan == 1) {
        data[*jumlah].total =
            data[*jumlah].berat * 7000;
    }
    else {
        data[*jumlah].total =
            data[*jumlah].berat * 9000;
    }

    // Menentukan status awal laundry yaitu Diproses
    data[*jumlah].status = 1;

    // Menampilkan total harga dan status laundry
    printf("\nTotal harga : Rp%d\n", data[*jumlah].total);
    printf("Status      : Diproses\n");

    // Menambah jumlah data laundry
    *jumlah = *jumlah + 1;

    // Menyimpan data yang baru dimasukkan ke file
    simpanFile(data, *jumlah);

    printf("Data berhasil disimpan!\n");
}


// ==================================================
// BAGIAN 3 - FITUR TAMPIL DATA LAUNDRY (ORANG 3)
// ==================================================

void tampilData(struct Laundry data[], int jumlah) {

    // Memeriksa apakah data laundry masih kosong
    if (jumlah == 0) {
        printf("\nBelum ada data.\n");
        return;
    }

    printf("\n=== DATA LAUNDRY ===\n");

    // Perulangan untuk menampilkan seluruh data laundry
    for (int i = 0; i < jumlah; i++) {

        printf("\nData ke-%d\n", i + 1);
        printf("Nama   : %s\n", data[i].nama);
        printf("Berat  : %.1f kg\n", data[i].berat);
        printf("Total  : Rp%d\n", data[i].total);

        // Menampilkan status sesuai nilai status
        if (data[i].status == 1) {
            printf("Status : Diproses\n");
        }
        else if (data[i].status == 2) {
            printf("Status : Selesai\n");
        }
        else {
            printf("Status : Diambil\n");
        }
    }
}


// ==================================================
// BAGIAN 4 - FITUR UBAH STATUS LAUNDRY (ORANG 4)
// ==================================================

void ubahStatus(struct Laundry data[], int jumlah) {
    int nomor;
    int statusBaru;

    if (jumlah == 0) {
        printf("\nBelum ada data laundry.\n");
        return;
    }

    tampilData(data, jumlah);

    printf("\nPilih nomor laundry: ");
    scanf("%d", &nomor);

    if (nomor < 1 || nomor > jumlah) {
        printf("Nomor laundry tidak ditemukan!\n");
        return;
    }

    printf("1. Diproses\n");
    printf("2. Selesai\n");
    printf("3. Diambil\n");
    printf("Pilih status baru: ");
    scanf("%d", &statusBaru);

    if (statusBaru < 1 || statusBaru > 3) {
        printf("Pilihan status tidak tersedia!\n");
        return;
    }

    data[nomor - 1].status = statusBaru;

    simpanFile(data, jumlah);

    printf("Status berhasil diubah!\n");
}


// ==================================================
// BAGIAN 5 - FITUR HITUNG PENDAPATAN (ORANG 5)
// ==================================================

void hitungPendapatan(struct Laundry data[], int jumlah) {

    // Variabel untuk menampung total pendapatan
    int total = 0;

    // Menjumlahkan total harga dari seluruh data laundry
    for (int i = 0; i < jumlah; i++) {
        total = total + data[i].total;
    }

    // Menampilkan total pendapatan
    printf("\n=== PENDAPATAN ===\n");
    printf("Total pendapatan : Rp%d\n", total);
}


// ==================================================
// BAGIAN 6 - FILE HANDLING / PENYIMPANAN DATA (ORANG 6)
// ==================================================

// Fungsi untuk menyimpan data laundry ke dalam file
void simpanFile(struct Laundry data[], int jumlah) {

    FILE *file;

    file = fopen("laundry.txt", "w");

    if (file != NULL) {

        fprintf(file, "========================================\n");
        fprintf(file, "       SISTEM INFORMASI LAUNDRY\n");
        fprintf(file, "          LAPORAN DATA PELANGGAN\n");
        fprintf(file, "========================================\n\n");

        int pendapatan = 0;

        for (int i = 0; i < jumlah; i++) {

            fprintf(file, "DATA LAUNDRY KE-%d\n", i + 1);
            fprintf(file, "----------------------------------------\n");

            fprintf(file, "Nama       : %s\n", data[i].nama);

            fprintf(file, "Layanan    : ");
            if (data[i].layanan == 1) {
                fprintf(file, "Cuci Kering\n");
            } else {
                fprintf(file, "Cuci Setrika\n");
            }

            fprintf(file, "Berat      : %.2f kg\n", data[i].berat);
            fprintf(file, "Total      : Rp%d\n", data[i].total);

            fprintf(file, "Status     : ");
            if (data[i].status == 1) {
                fprintf(file, "Diproses\n");
            } else if (data[i].status == 2) {
                fprintf(file, "Selesai\n");
            } else {
                fprintf(file, "Diambil\n");
            }

            fprintf(file, "----------------------------------------\n\n");

            pendapatan += data[i].total;
        }

        fprintf(file, "JUMLAH PELANGGAN : %d\n", jumlah);
        fprintf(file, "TOTAL PENDAPATAN : Rp%d\n", pendapatan);
        fprintf(file, "========================================\n");

        fclose(file);
    }
}


// Fungsi untuk membaca data laundry dari file
int bacaFile(struct Laundry data[]) {

    FILE *file;

    // Membuka file teks untuk membaca data
    file = fopen("laundry.txt", "r");

    if (file == NULL) {
        return 0;
    }

    int jumlah = 0;

    // Membaca data satu per satu
    while (jumlah < MAX &&
           fscanf(file, "%29[^|]|%d|%f|%d|%d\n",
                  data[jumlah].nama,
                  &data[jumlah].layanan,
                  &data[jumlah].berat,
                  &data[jumlah].total,
                  &data[jumlah].status) == 5) {

        jumlah++;
    }

    fclose(file);

    return jumlah;
}