SISTEM INFORMASI LAUNDRY

Deskripsi Program

Program Sistem Informasi Laundry merupakan program berbasis bahasa C yang digunakan untuk membantu pengelola laundry dalam mencatat data pelanggan, menghitung biaya layanan, mengelola status laundry, dan menghitung total pendapatan.

Program ini menggunakan konsep `struct`, array, pointer, fungsi, serta file handling untuk menyimpan dan mengelola data laundry.

Fitur Program

1. Tambah Laundry – Memasukkan nama pelanggan, jenis layanan, dan berat laundry. Program akan menghitung total biaya secara otomatis.
2. Tampilkan Laundry – Menampilkan seluruh data pelanggan beserta berat, total biaya, dan status laundry.
3. Ubah Status – Mengubah status laundry menjadi Diproses, Selesai, atau Diambil.
4. Hitung Pendapatan – Menghitung total pendapatan dari seluruh transaksi laundry.
5. Penyimpanan Data – Menyimpan dan membaca data laundry melalui file `laundry.txt`.

Cara Kerja Program

1. Saat program dijalankan, sistem akan membaca data laundry yang sebelumnya tersimpan di file.
2. Pengguna memilih fitur melalui menu utama.
3. Saat menambahkan laundry, pengguna memasukkan nama, jenis layanan, dan berat laundry.
4. Sistem menghitung total biaya berdasarkan jenis layanan yang dipilih.
5. Data laundry disimpan ke dalam file `laundry.txt`.
6. Pengguna dapat melihat data, mengubah status, dan menghitung total pendapatan.
7. Ketika program dijalankan kembali, data yang sudah tersimpan dapat dibaca kembali oleh sistem.

Ketentuan Harga Layanan

- Cuci Kering: Rp7.000/kg.
- Cuci Setrika: Rp9.000/kg.

Teknologi yang Digunakan

- Bahasa C
- GCC Compiler
- Standard Input/Output (`stdio.h`)
- String Handling (`string.h`)
- File Handling (`fopen`, `fprintf`, `fscanf`, `fclose`)
