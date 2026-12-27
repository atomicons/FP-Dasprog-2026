# Aplikasi Manajemen Inventaris Bahan Bangunan

Program berbasis bahasa C untuk mengelola data inventaris bahan bangunan melalui antarmuka terminal interaktif. Data barang disimpan secara persisten ke dalam file teks (`data.txt`) sehingga tetap aman saat program ditutup dan dibuka kembali.

Dibuat untuk memenuhi Final Project mata kuliah Dasar Pemrograman.

## Identitas
- **Nama:** Narendra Atyaananda Feriwijaya
- **NRP:** 5025261150
- **Program Studi:** Teknik Informatika
- **Instansi:** Institut Teknologi Sepuluh Nopember (ITS)

## Fitur Utama
- **Navigasi Menu Interaktif:** Mendukung tombol panah Atas/Bawah + `Enter` maupun shortcut huruf (`T`, `U`, `H`, `L`, `K`).
- **Tambah Data (`T`):** Memilih 1 dari 5 kelompok barang (`semen`, `cat`, `keramik`, `sanitasi`, `elektronik`) menggunakan panah atau angka `1–5`, lengkap dengan opsi batal (`0`).
- **Ubah Data (`U`):** Menampilkan seluruh data per kelompok dalam satu halaman untuk memilih nomor kelompok dan nomor barang. Kolom dapat dikosongkan (`Enter`) jika tidak ingin diubah.
- **Hapus Data (`H`):** Menghapus barang langsung dari tampilan per kelompok dengan pemilihan nomor kelompok dan nomor barang.
- **Tampilkan Data (`L`):** Menampilkan daftar barang yang dikelompokkan berdasarkan kategori, dengan penomoran barang dimulai dari `1` pada setiap kelompok.
- **Penyimpanan File (`data.txt`):** Seluruh perubahan otomatis dibaca dan disimpan kembali menggunakan format pemisah pipe (`|`):
  ```text
  kelompok|nama|deskripsi|harga
  ```

## Struktur File
```text
.
├── FP.c          # Kode sumber utama (atau main.c jika sudah diganti)
├── data.txt      # File penyimpanan data inventaris
├── .gitignore    # Mengabaikan file hasil compile dan konfigurasi editor
└── README.md     # Dokumentasi proyek
```

## Noets Menjalankan
Program ini menggunakan library `conio.h` dan perintah `system("cls")`, sehingga ditujukan untuk **Windows** menggunakan compiler GCC (MinGW).


> Pastikan `data.txt` berada di folder yang sama dengan file `.exe` agar data awal terbaca dengan benar.

## Catatan Penggunaan
- Input harga dimasukkan berupa angka polos tanpa tanda titik pemisah ribuan (contoh: `58000`).
- Gunakan file `data.txt` bawaan berisi 25 data dummy (masing-masing 5 barang per kelompok) untuk langsung mencoba fitur tampil, ubah, dan hapus.