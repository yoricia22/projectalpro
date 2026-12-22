# projectalpro
file yang diakses warung.c
Sistem Keuangan Warung Bakso & Cilok

Program berbasis terminal (bahasa C) untuk mengelola menu, penjualan, pengeluaran, dan laporan keuangan sebuah warung bakso dan cilok. Program memiliki dua peran:

Penjaga booth: mencatat penjualan dan pengeluaran harian.
Owner: mengelola menu, melihat laporan keuangan, dan mengelola akun penjaga.

Seluruh data disimpan di file teks, sehingga tidak hilang saat program ditutup.

Daftar Isi

1. Fitur
2. Cara Menjalankan
3. Akun Login
4. Alur Program
5. Daftar Menu
6. Penyimpanan Data
7. Konsep Pemrograman yang Dipakai
8. Batasan

Fitur

-Penjaga booth

Melihat menu dan stok
Mencari menu (berdasarkan sebagian nama, huruf besar atau kecil tidak berpengaruh)
Mencatat penjualan, lengkap dengan perhitungan total, uang bayar, kembalian, dan struk
Mencatat pengeluaran operasional
Melihat rekap pencatatannya sendiri hari ini
Menghapus catatan yang salah (hanya catatan miliknya dan hanya yang dibuat hari ini)

-Owner
Mengelola menu: tambah, lihat, ubah, hapus
Mencari menu dan mengurutkan menu (harga termurah atau stok paling sedikit)
Laporan keuangan: semua catatan, per tanggal, atau per penjaga (pemasukan, pengeluaran, selisih)
Menghapus catatan transaksi apa pun (stok dikembalikan otomatis jika catatan itu penjualan)
Mengelola akun penjaga: lihat, tambah, ubah nama dan password, hapus

-Cara Menjalankan

1. Di menu utama pilih 2 (owner), lalu login dengan username owner dan password bakso123.
2. Pilih 2 (Tambah menu) dan isi beberapa menu beserta harga dan stoknya.
3. Pilih 10 (Tambah akun penjaga), lalu buat akun untuk penjaga booth.
4. Pilih 0 (logout) untuk kembali ke menu utama.
5. Pilih 1 (penjaga), login dengan akun yang baru dibuat, lalu coba 3 untuk mencatat penjualan.
6. Kembali ke akun owner dan buka 7 (Laporan keuangan) untuk melihat hasilnya.

Saat pertama dijalankan, file data (menu.txt, transaksi.txt, akun.txt) belum ada. Program tetap berjalan, dan file dibuat otomatis begitu ada data yang disimpan. File data dibaca dari folder tempat program dijalankan, jadi jalankan program dari folder yang sama setiap kali.

-Akun Login
Peran	Username	Password
Owner	owner	bakso123
Penjaga booth	dibuat oleh owner lewat menu Tambah akun penjaga	ditentukan owner

Langkah awal yang disarankan:

Login sebagai owner, lalu tambahkan menu (nama, harga, stok).
Tambahkan akun penjaga.
Login sebagai penjaga untuk mencatat penjualan.

Username owner dan password owner diatur lewat konstanta OWNER_USER dan OWNER_PASS di bagian atas kode.

-Alur Program

-Alur utama
Program dijalankan, lalu membaca data dari menu.txt, transaksi.txt, dan akun.txt.
Menu utama tampil dengan tiga pilihan:
1 untuk masuk sebagai penjaga booth,
2 untuk masuk sebagai owner,
0 untuk keluar dari program.
Jika memilih 1 atau 2, pengguna memasukkan username dan password.
Jika benar, pengguna masuk ke dashboard sesuai perannya.
Jika salah, program menampilkan pesan "Username atau password salah" lalu kembali ke menu utama.
Di dalam dashboard, pengguna memilih menu yang diinginkan. Setelah satu proses selesai, dashboard tampil lagi.
Memilih 0 (logout) di dashboard akan kembali ke menu utama.
Memilih 0 di menu utama menampilkan "Terima kasih!" lalu program selesai.

-Alur penjualan (penjaga, menu 3)

Program menampilkan daftar menu beserta harga dan stok.
Penjaga memasukkan ID menu yang dibeli.
Jika ID tidak ditemukan, muncul pesan "ID tidak ditemukan" dan proses dibatalkan.
Jika stok menu 0, muncul pesan "Stok habis" dan proses dibatalkan.
Penjaga memasukkan jumlah porsi (minimal 1, maksimal sebanyak stok yang tersedia).
Program menghitung total: total = jumlah x harga.
Penjaga memasukkan uang bayar. Input diulang sampai uang bayar minimal sama dengan total.
Program mengurangi stok menu, lalu menyimpan perubahan ke menu.txt dan transaksi.txt.
Program mencetak struk berisi tanggal, nama menu, jumlah, total, uang bayar, dan kembalian.
Program kembali ke dashboard penjaga.

-Alur pengeluaran (penjaga, menu 4)

Penjaga mengetik keterangan pengeluaran (misalnya "Beli daging sapi").
Penjaga memasukkan total biaya.
Program mencatat transaksi berjenis KELUAR dengan tanggal hari ini dan nama penjaga, lalu menyimpannya ke transaksi.txt.
Program kembali ke dashboard penjaga.

-Alur hapus catatan (menu 6 penjaga, menu 8 owner)

Program menampilkan daftar catatan.
Untuk penjaga: hanya catatan miliknya yang dibuat hari ini.
Untuk owner: semua catatan.
Pengguna memasukkan nomor catatan yang akan dihapus (0 untuk kembali).
Jika nomor tidak ditemukan, atau penjaga mencoba menghapus catatan yang bukan miliknya atau bukan dari hari ini, muncul pesan "Catatan tidak ditemukan" dan proses selesai.
Program meminta konfirmasi (1 = ya, 0 = batal).
Jika catatan itu penjualan, stok menu dikembalikan sebanyak jumlah yang terjual.
Catatan dihapus dan transaksi.txt diperbarui.
Program kembali ke dashboard.

-Alur laporan keuangan (owner, menu 7)
Owner memilih jenis laporan: 1 semua, 2 per tanggal, atau 3 per penjaga.
Jika memilih per tanggal, owner mengetik tanggal dengan format dd-mm-yyyy. Jika memilih per penjaga, owner mengetik username penjaga.
Program menampilkan catatan yang sesuai dalam bentuk tabel.
Di bagian bawah tabel, program menampilkan total pemasukan, total pengeluaran, dan selisih (pemasukan dikurangi pengeluaran).

-Daftar Menu
Dashboard penjaga booth
No	Menu	Fungsi
1	Lihat menu & stok	Menampilkan seluruh menu beserta harga dan stok
2	Cari menu	Mencari menu berdasarkan sebagian nama
3	Rekap penjualan	Mencatat penjualan baru, mengurangi stok, dan mencetak struk
4	Rekap pengeluaran	Mencatat pengeluaran (keterangan dan total biaya)
5	Rekap saya hari ini	Menampilkan catatan milik penjaga yang login pada hari ini, beserta pemasukan, pengeluaran, dan selisih
6	Hapus catatan yang salah	Menghapus catatan miliknya yang dibuat hari ini
0	Logout	Kembali ke menu utama

-Dashboard owner
No	Menu	Fungsi
1	Lihat menu	Menampilkan seluruh menu
2	Tambah menu	Menambah menu baru (nama, harga, stok)
3	Ubah menu	Mengubah nama, harga, dan stok
4	Hapus menu	Menghapus menu (dengan konfirmasi)
5	Cari menu	Mencari menu berdasarkan sebagian nama
6	Urutkan menu	Mengurutkan berdasarkan harga termurah atau stok paling sedikit
7	Laporan keuangan	Semua catatan, per tanggal, atau per penjaga
8	Hapus catatan	Menghapus catatan transaksi apa pun
9	Lihat akun penjaga	Menampilkan username dan nama penjaga
10	Tambah akun penjaga	Membuat akun penjaga baru
11	Ubah/hapus akun penjaga	Mengganti nama dan password, atau menghapus akun
0	Logout	Kembali ke menu utama

-Penyimpanan Data

Setiap data disimpan satu baris per record, dengan tanda | sebagai pemisah antar kolom.

File	Format satu baris
menu.txt	id|nama|harga|stok
transaksi.txt	id|tanggal|jenis|keterangan|idMenu|jumlah|total|user
akun.txt	username|password|nama

Contoh isi transaksi.txt:

1|21-12-2026|MASUK|Bakso Urat|2|3|39000|siti
2|21-12-2026|KELUAR|Beli daging sapi|0|1|120000|siti

-Keterangan kolom transaksi:

tanggal: format dd-mm-yyyy, diambil otomatis dari jam komputer.
jenis: MASUK untuk penjualan dan KELUAR untuk pengeluaran.
idMenu: ID menu yang terjual, bernilai 0 untuk pengeluaran.
user: username penjaga yang mencatat.

Jika pengguna mengetik tanda | saat input, program otomatis menggantinya dengan / supaya format file tidak rusak.

-Konsep Pemrograman yang Dipakai

Konsep	Penerapan
Struct dan array of struct	Menu, Transaksi, dan Akun disimpan dalam array
File processing	Membaca dengan fscanf dan menyimpan dengan fprintf
Searching	Linear search berdasarkan ID, username, dan sebagian nama
Sorting	Bubble sort pada salinan array (data asli tidak berubah)
Validasi input	Fungsi bacaTeks dan bacaAngka mengulang input sampai benar
Fungsi	Program dipecah menjadi fungsi kecil per tugas
Waktu	time.h untuk tanggal otomatis