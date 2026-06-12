# 🏧 Mini ATM System (C++ OOP)

## 📌 Deskripsi Proyek
Mini ATM System merupakan aplikasi simulasi mesin ATM berbasis **C++** yang dibuat menggunakan konsep **Object-Oriented Programming (OOP)**. Program ini memungkinkan pengguna melakukan berbagai transaksi keuangan seperti registrasi akun, login, cek saldo, setor tunai, tarik tunai, melihat laporan keuangan, dan mengecek data pengguna.

Data pengguna dan riwayat transaksi disimpan menggunakan **file handling**, sehingga data tetap tersedia meskipun aplikasi ditutup.

---

## 🎯 Tujuan Proyek
Proyek ini dibuat untuk mengimplementasikan konsep dasar pemrograman berorientasi objek (OOP) dalam kasus nyata berupa sistem ATM sederhana.

Konsep yang diterapkan:
- Class & Object
- Constructor
- Encapsulation
- Abstraction
- Inheritance
- Polymorphism
- File Handling
- Dynamic Memory Allocation

---

# ✨ Fitur Utama

## 1. Registrasi Akun Baru
Pengguna dapat membuat akun baru sebelum menggunakan sistem ATM.

### Fungsi:
- Menambahkan data pengguna baru
- Menyimpan akun ke dalam sistem
- Mencegah penggunaan tanpa akun

---

## 2. Login Akun
Pengguna melakukan autentikasi sebelum masuk ke menu ATM.

### Fungsi:
- Validasi username dan password
- Menentukan user aktif
- Mengamankan akses transaksi

---

## 3. Cek Saldo
Menampilkan jumlah saldo yang dimiliki oleh pengguna saat ini.

### Fungsi:
- Melihat total saldo terkini
- Mengambil data saldo dari object rekening

---

## 4. Setor Tunai
Fitur untuk menambahkan saldo ke rekening pengguna.

### Fungsi:
- Input nominal setoran
- Menambah saldo otomatis
- Memperbarui data rekening

---

## 5. Tarik Tunai
Fitur untuk mengurangi saldo sesuai nominal yang dimasukkan pengguna.

### Fungsi:
- Validasi kecukupan saldo
- Mengurangi saldo setelah transaksi berhasil

---

## 6. Laporan Keuangan
Menampilkan riwayat aktivitas transaksi yang dilakukan pengguna.

### Fungsi:
- Menyimpan histori transaksi
- Menampilkan catatan pemasukan dan pengeluaran

---

## 7. Cek Data User
Menampilkan informasi akun yang sedang aktif.

### Fungsi:
- Menampilkan data pengguna
- Mempermudah pengecekan identitas akun

---

## 8. Penyimpanan Data Otomatis
Data pengguna akan disimpan sebelum aplikasi ditutup.

### Fungsi:
- Menyimpan saldo terakhir
- Menyimpan laporan transaksi
- Menjaga data tetap tersedia

---

# 🛠️ Teknologi yang Digunakan

- **Bahasa:** C++
- **Paradigma:** Object-Oriented Programming (OOP)
- **Penyimpanan Data:** File Handling
- **Compiler:** GCC / MinGW / Dev-C++ / VS Code

---

# 📂 Struktur Program

```bash
ATM_Project/
│
├── main.cpp
├── model.h
├── registrasi_login.h
├── cek_saldo.h
├── setor_saldo.h
├── tarik_saldo.h
├── laporan_keuangan.h
├── cek_data_user.h
├── data_user.txt
└── laporan.txt
```

---

# ▶️ Cara Menjalankan Program

### 1. Clone repository
```bash
git clone <link-repository>
```

### 2. Masuk ke folder project
```bash
cd ATM_Project
```

### 3. Compile program
```bash
g++ main.cpp -o atm
```

### 4. Jalankan program
```bash
./atm
```

---

# 🔄 Alur Penggunaan

```text
Mulai
 ↓
Registrasi / Login
 ↓
Menu ATM
 ├── Cek Saldo
 ├── Setor Tunai
 ├── Tarik Tunai
 ├── Laporan Keuangan
 ├── Cek Data User
 ↓
Simpan Data
 ↓
Keluar
```

---

# 👥 Tim Pengembang
Kelompok 7 – Mini ATM System

---

## 📄 Lisensi
Proyek ini dibuat untuk keperluan pembelajaran dan pengembangan akademik.
