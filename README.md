SISTEM INFORMASI LAUNDRY

Anggota Kelompok:

1. Nama: Timothy Mark Louis Sianipar 
   NIM: 261402133
2. Nama: Asyifa Yustita Yanti Br Berutu 
   NIM: 261402002
3. Nama: Jona Godang Fransisco Saragih 
   NIM: 261402050
4. Nama: ALDRINZ FEBRIAN LUMBANTOBING  
   NIM: 261402142
5. Nama: Keisa Satmeka Deva S 
   NIM: 261402038
6. Nama: Ashwini Janitra 
   NIM: 261402032

2. Deskripsi dan Skenario Program

Sistem Informasi Laundry merupakan program sederhana menggunakan bahasa C yang dibuat untuk membantu pengelola laundry dalam mencatat dan mengelola transaksi pelanggan. Dalam kegiatan laundry, pengelola biasanya perlu mencatat beberapa informasi, seperti nama pelanggan, jenis layanan, berat pakaian, biaya, dan status pengerjaan. Jika seluruh informasi tersebut dicatat secara manual, proses pengelolaan transaksi bisa menjadi kurang praktis.

Oleh karena itu, program ini dibuat agar proses pencatatan laundry dapat dilakukan dengan lebih mudah. Melalui program ini, pengelola dapat menambahkan data transaksi, melihat daftar laundry, mengubah status pengerjaan, serta menghitung total pendapatan.

Program ini digunakan oleh pengelola laundry melalui menu yang tersedia. Ketika program dijalankan, data yang sebelumnya tersimpan akan dibaca kembali dari file `laundry.txt`. Setelah itu, pengelola dapat memilih fitur yang ingin digunakan. Setiap penambahan transaksi maupun perubahan status akan disimpan ke dalam file sehingga data tetap tersedia ketika program dijalankan kembali.

3. Alur Program

Secara umum, alur kerja Sistem Informasi Laundry adalah sebagai berikut:

1. Program dijalankan oleh pengelola laundry.
2. Program membaca data transaksi yang sebelumnya tersimpan di `laundry.txt`.
3. Menu utama ditampilkan pada layar.
4. Pengelola memilih salah satu menu yang tersedia.
5. Program menjalankan fitur sesuai pilihan pengelola, yaitu:
   - Menambahkan data laundry.
   - Menampilkan seluruh data laundry.
   - Mengubah status pengerjaan laundry.
   - Menghitung total pendapatan.
6. Jika pengelola menambahkan transaksi atau mengubah status, perubahan tersebut akan disimpan ke dalam file TXT.
7. Setelah fitur selesai dijalankan, program kembali menampilkan menu utama.
8. Program berakhir ketika pengelola memilih menu keluar.

4. Struktur Data dan Variabel Utama

Dalam program ini, struktur data yang digunakan adalah `struct Laundry`. Struct tersebut berfungsi untuk mengelompokkan beberapa informasi yang berkaitan dengan satu transaksi laundry agar lebih mudah disimpan dan dikelola.

Struct Laundry memiliki beberapa atribut, yaitu:

- `nama` digunakan untuk menyimpan nama pelanggan.
- `layanan` digunakan untuk menyimpan jenis layanan yang dipilih.
- `berat` digunakan untuk menyimpan berat pakaian dalam satuan kilogram.
- `total` digunakan untuk menyimpan biaya yang harus dibayar pelanggan.
- `status` digunakan untuk menyimpan status pengerjaan laundry.

Selain struct, program juga menggunakan array bernama `data` dengan kapasitas maksimal 50 transaksi. Array ini digunakan untuk menampung beberapa data laundry yang memiliki struktur yang sama.

Deklarasi array yang digunakan:

struct Laundry data[MAX];

Untuk menentukan batas jumlah data, program menggunakan konstanta `MAX` dengan nilai 50.

#define MAX 50

Program juga menggunakan variabel `jumlah` yang berfungsi untuk menghitung banyaknya transaksi yang tersimpan di dalam array. Variabel ini membantu program mengetahui berapa banyak data yang sudah dimasukkan dan menentukan posisi penyimpanan transaksi berikutnya.

Tidak terdapat variabel global khusus dalam program ini karena variabel utama dideklarasikan di dalam fungsi `main()`.

5. Daftar Fungsi dan Prosedur

Agar setiap bagian program memiliki tugas yang jelas, program dibagi menjadi beberapa fungsi. Berikut penjelasan fungsi yang digunakan beserta parameter dan kegunaannya.

1. `main()`

Fungsi `main()` merupakan bagian utama yang pertama kali dijalankan ketika program dimulai. Di dalamnya terdapat proses pembacaan data awal, penampilan menu, penerimaan pilihan pengelola, dan pemanggilan fungsi lainnya.

2. `tambahData(struct Laundry data[], int *jumlah)`

Fungsi ini digunakan untuk menambahkan transaksi laundry baru. Parameter `data[]` merupakan array yang digunakan untuk menyimpan informasi transaksi, sedangkan `int *jumlah` merupakan pointer yang digunakan agar jumlah transaksi dapat diperbarui langsung dari dalam fungsi.

3. `tampilData(struct Laundry data[], int jumlah)`

Fungsi ini digunakan untuk menampilkan seluruh transaksi laundry yang sudah dimasukkan. Parameter `data[]` berisi data transaksi, sedangkan `jumlah` menunjukkan banyaknya transaksi yang akan ditampilkan.

4. `ubahStatus(struct Laundry data[], int jumlah)`

Fungsi ini digunakan untuk mengubah status pengerjaan laundry berdasarkan nomor transaksi yang dipilih. Parameter `data[]` digunakan untuk mengakses data laundry, sedangkan `jumlah` digunakan untuk mengetahui banyaknya transaksi yang tersedia.

5. `hitungPendapatan(struct Laundry data[], int jumlah)`

Fungsi ini digunakan untuk menghitung total pendapatan dari seluruh transaksi yang tersimpan. Parameter `data[]` berisi informasi biaya setiap transaksi, sedangkan `jumlah` menunjukkan banyaknya data yang akan dihitung.

6. `simpanFile(struct Laundry data[], int jumlah)`

Fungsi ini digunakan untuk menyimpan seluruh data transaksi dari array ke dalam file `laundry.txt`. Parameter `data[]` berisi data yang akan disimpan, sedangkan `jumlah` menunjukkan banyaknya transaksi yang ditulis ke dalam file.

7. `bacaFile(struct Laundry data[])`

Fungsi ini digunakan untuk membaca data transaksi dari file `laundry.txt` ketika program dijalankan. Data yang berhasil dibaca akan dimasukkan kembali ke dalam array. Fungsi ini juga mengembalikan nilai jumlah transaksi yang berhasil dibaca.

Program ini menggunakan dua file header bawaan bahasa C, yaitu:

- `stdio.h` digunakan untuk kebutuhan input dan output, seperti `printf()`, `scanf()`, serta pengelolaan file menggunakan `fopen()`, `fprintf()`, `fscanf()`, dan `fclose()`.
- `string.h` digunakan untuk mengolah data berbentuk teks, seperti membandingkan string dengan `strcmp()` dan menghapus karakter newline menggunakan `strcspn()`.

Seluruh fungsi program ditulis dalam satu file sumber, yaitu `main.c`. Program ini tidak menggunakan file header buatan sendiri dengan ekstensi `.h`.

6. Implementasi Teknis Tambahan

Dalam pembuatan program ini, terdapat beberapa konsep pemrograman yang diterapkan untuk mendukung proses pengelolaan data laundry.

a. Struct dan Array

Struct diterapkan melalui `struct Laundry` yang digunakan untuk mengelompokkan informasi setiap transaksi. Sementara itu, array diterapkan melalui `struct Laundry data[MAX]` untuk menampung beberapa transaksi sekaligus dengan kapasitas maksimal 50 data.

b. Pointer

Pointer diterapkan pada parameter `int *jumlah` di dalam fungsi `tambahData()`. Penggunaan pointer memungkinkan fungsi tersebut mengakses dan memperbarui nilai variabel `jumlah` yang berada di fungsi `main()`.

Penerapannya dapat dilihat pada pemanggilan fungsi `tambahData(data, &jumlah)`, yaitu ketika alamat variabel `jumlah` dikirimkan ke dalam fungsi. Setelah transaksi berhasil ditambahkan, nilai jumlah data akan bertambah menggunakan `(*jumlah)++`.

c. File Handling

File handling diterapkan melalui fungsi `simpanFile()` dan `bacaFile()`. Fungsi `simpanFile()` digunakan untuk menyimpan data transaksi ke dalam file `laundry.txt`, sedangkan `bacaFile()` digunakan untuk membaca kembali data yang sudah tersimpan.

Beberapa fungsi file yang digunakan antara lain `fopen()`, `fprintf()`, `fscanf()`, dan `fclose()`. Dengan adanya fitur ini, data transaksi tidak hanya tersimpan selama program berjalan, tetapi juga dapat digunakan kembali ketika program dibuka pada kesempatan berikutnya.

d. Nested Loop

Program ini tidak menggunakan nested loop atau perulangan bersarang. Perulangan yang digunakan merupakan perulangan biasa untuk mengakses dan mengelola data transaksi laundry.

7. Cara Menjalankan Program

Program ini dapat dijalankan menggunakan compiler GCC melalui terminal Visual Studio Code.

Berikut langkah-langkah untuk menjalankannya:

1. Buka folder program melalui Visual Studio Code.
2. Buka terminal pada direktori tempat file `main.c` disimpan.
3. Lakukan kompilasi menggunakan perintah berikut:

gcc main.c -o laundry

4. Setelah proses kompilasi berhasil, jalankan program dengan perintah berikut.

Untuk Windows:

```bash
laundry.exe
```

Untuk macOS atau Linux:

```bash
./laundry
```

5. Setelah program berjalan, menu utama akan muncul dan pengelola dapat memilih fitur sesuai kebutuhan.

File `laundry.txt` akan digunakan sebagai tempat penyimpanan data transaksi. File tersebut dapat dibuka melalui Visual Studio Code atau aplikasi text editor lainnya untuk melihat data yang sudah disimpan.

Ketentuan Harga Layanan

Program ini menyediakan dua jenis layanan laundry dengan ketentuan harga sebagai berikut:

- Cuci Kering sebesar Rp7.000 per kilogram.
- Cuci Setrika sebesar Rp9.000 per kilogram.

Total biaya transaksi dihitung berdasarkan jenis layanan dan berat pakaian yang dimasukkan.

Teknologi yang Digunakan

Dalam pembuatan program Sistem Informasi Laundry, teknologi dan fasilitas yang digunakan meliputi:

- Bahasa pemrograman C sebagai bahasa utama.
- GCC sebagai compiler untuk menjalankan program.
- Visual Studio Code sebagai aplikasi untuk menulis dan mengedit kode.
- Library `stdio.h` dan `string.h` untuk mendukung kebutuhan input-output dan pengolahan string.
- File TXT sebagai media penyimpanan data transaksi menggunakan konsep file handling.
