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
// BAGIAN 2 - FITUR TAMBAH DATA LAUNDRY (Ashwini)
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
// BAGIAN 3 - FITUR TAMPIL DATA LAUNDRY (Aldrinz)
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
// BAGIAN 4 - FITUR UBAH STATUS LAUNDRY (Keisa)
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
// BAGIAN 5 - FITUR HITUNG PENDAPATAN (Asyifa)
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
// BAGIAN 6 - FILE HANDLING / PENYIMPANAN DATA (Jona)
// ==================================================

// Fungsi untuk menyimpan data laundry ke dalam file
void simpanFile(struct Laundry data[], int jumlah) {

    FILE *file = fopen("laundry.txt", "w");

    if (file == NULL) {
        printf("Gagal menyimpan data!\n");
        return;
    }

    int totalPendapatan = 0;

    // Menghitung total pendapatan
    for (int i = 0; i < jumlah; i++) {
        totalPendapatan += data[i].total;
    }

    // Menampilkan judul laporan
    fprintf(file, "===============================================================\n");
    fprintf(file, "                  SISTEM INFORMASI LAUNDRY                     \n");
    fprintf(file, "                    LAPORAN DATA TRANSAKSI                     \n");
    fprintf(file, "===============================================================\n\n");

    fprintf(file, "+------+------------------------------+--------------+----------+---------------+----------------+\n");
    fprintf(file, "| No   | Nama Pelanggan               | Jenis Layanan| Berat    | Total Harga   | Status         |\n");
    fprintf(file, "+------+------------------------------+--------------+----------+---------------+----------------+\n");

    // Menampilkan seluruh data laundry
    for (int i = 0; i < jumlah; i++) {

        char *layanan;
        char *status;

        if (data[i].layanan == 1) {
            layanan = "Cuci Kering";
        }
        else {
            layanan = "Cuci Setrika";
        }

        if (data[i].status == 1) {
            status = "Diproses";
        }
        else if (data[i].status == 2) {
            status = "Selesai";
        }
        else {
            status = "Diambil";
        }

        fprintf(file,
                "| %-4d | %-28.28s | %-12s | %6.2f kg | Rp%-11d | %-14s |\n",
                i + 1,
                data[i].nama,
                layanan,
                data[i].berat,
                data[i].total,
                status);
    }

    fprintf(file, "+------+------------------------------+--------------+----------+---------------+----------------+\n");

    // Ringkasan pendapatan
    fprintf(file, "\n");
    fprintf(file, "===============================================================\n");
    fprintf(file, "                    RINGKASAN PENDAPATAN                       \n");
    fprintf(file, "===============================================================\n");
    fprintf(file, "Jumlah Transaksi : %d\n", jumlah);
    fprintf(file, "Total Pendapatan : Rp%d\n", totalPendapatan);
    fprintf(file, "===============================================================\n");

    // Penanda dan data asli untuk dibaca kembali
    fprintf(file, "\nDATA\n");

    for (int i = 0; i < jumlah; i++) {
        fprintf(file, "%s|%d|%.2f|%d|%d\n",
                data[i].nama,
                data[i].layanan,
                data[i].berat,
                data[i].total,
                data[i].status);
    }

    fclose(file);


}


// Fungsi untuk membaca data laundry dari file
int bacaFile(struct Laundry data[]) {

    FILE *file = fopen("laundry.txt", "r");

    if (file == NULL) {
        return 0;
    }

    char baris[100];

    // Mencari penanda DATA
    while (fgets(baris, sizeof(baris), file) != NULL) {

        if (strcmp(baris, "DATA\n") == 0 ||
            strcmp(baris, "DATA") == 0) {
            break;
        }
    }

    int jumlah = 0;

    // Membaca data asli setelah penanda DATA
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
