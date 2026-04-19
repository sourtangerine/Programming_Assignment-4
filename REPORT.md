# Laporan Programming Assignment 3: Simple STL — Triangle Type Checker

## Identitas

| Atribut | Keterangan |
|---|---|
| Nama Program | Triangle Type Checker |
| Bahasa | C++11 |
| Paradigma | Object Oriented Programming (OOP) |
| Lingkungan | WSL Ubuntu (Windows Subsystem for Linux) |
| Compiler | g++ (GCC) dengan flag `-std=c++11 -Wall` |
| Build Tool | GNU Make |

---

## Deskripsi Program

Program ini menentukan tipe sebuah segitiga berdasarkan koordinat tiga titik 2D.
Empat tipe yang dikenali adalah:

| Tipe | Kriteria |
|---|---|
| **sama sisi** | Ketiga sisi memiliki panjang yang sama |
| **sama kaki** | Tepat dua sisi memiliki panjang yang sama |
| **siku-siku** | Memenuhi teorema Pythagoras: a² + b² = c² |
| **sembarang** | Tidak ada sisi yang sama dan bukan siku-siku |

Program membaca pasangan koordinat dari `stdin` (dapat di-*pipe* dari file atau input langsung), kemudian mencetak tipe setiap segitiga ke `stdout` — satu baris per segitiga.

---

## Struktur Proyek

```
assignment3-main/
├── Makefile
├── README.md
├── REPORT.md
└── src/
    ├── main.cpp
    ├── point2d.cpp
    ├── triangles.cpp
    └── include/
        ├── point2d.hpp
        └── triangles.hpp
```

---

## Desain Class

### Class `Point2D`

Merepresentasikan sebuah titik dalam ruang dengan koordinat `x`, `y`, dan `z`.

**Atribut (private):**

| Atribut | Tipe | Keterangan |
|---|---|---|
| `_x` | `float` | Koordinat sumbu X |
| `_y` | `float` | Koordinat sumbu Y |
| `_z` | `float` | Koordinat sumbu Z (dipakai 0 untuk 2D) |

**Method:**

| Method | Keterangan |
|---|---|
| `GetX()`, `GetY()`, `GetZ()` | Getter masing-masing koordinat |
| `SetX()`, `SetY()`, `SetZ()` | Setter masing-masing koordinat |
| `operator+` | Penjumlahan dua titik per komponen |
| `operator-` | Pengurangan dua titik per komponen |
| `operator*` | Perkalian dua titik per komponen |
| `distance(a, b)` *(static)* | Jarak Euclidean antara dua titik |

> **Bug fix dari template:** `SetY` dan `SetZ` pada template asli salah mengisi `_x` alih-alih `_y` / `_z`. Keduanya diperbaiki.

**Rumus jarak Euclidean:**
```
d(A, B) = sqrt((Ax - Bx)² + (Ay - By)²)
```

---

### Class `Triangle`

Merepresentasikan segitiga dari tiga buah `Point2D`.

**Atribut (private):**

| Atribut | Tipe | Keterangan |
|---|---|---|
| `_t1` | `Point2D` | Titik pertama segitiga |
| `_t2` | `Point2D` | Titik kedua segitiga |
| `_t3` | `Point2D` | Titik ketiga segitiga |

**Method:**

| Method | Keterangan |
|---|---|
| `SetT1()`, `SetT2()`, `SetT3()` | Setter masing-masing titik |
| `GetT1()`, `GetT2()`, `GetT3()` | Getter masing-masing titik |
| `getSides(a, b, c)` *(private)* | Hitung tiga panjang sisi, diurutkan ascending |
| `getType()` | Kembalikan string tipe segitiga |
| `TriangleType()` | Cetak tipe segitiga ke `stdout` |

---

## Algoritma Penentuan Tipe Segitiga

```
1. Hitung tiga panjang sisi: AB, BC, AC
2. Urutkan sisi: a ≤ b ≤ c

3. Jika a == b == c         → "sama sisi"
4. Jika a² + b² ≈ c²        → "siku-siku"
5. Jika a == b ATAU b == c  → "sama kaki"
6. Selainnya                → "sembarang"
```

Prioritas pengecekan penting: **sama sisi** dicek lebih dulu sebelum **sama kaki**, karena segitiga sama sisi juga memenuhi kondisi sama kaki (semua sisi sama = dua sisi sama).

Perbandingan sisi menggunakan toleransi `EPS = 1e-4` untuk menghindari kesalahan akibat representasi *floating-point*.

---

## Format Input / Output

### Format Input

Setiap segitiga diinput dalam **satu baris** berisi 6 nilai float:
```
x1 y1  x2 y2  x3 y3
```

Beberapa segitiga dapat diinput sekaligus (satu segitiga per baris). Program berhenti membaca saat `EOF`.

### Format Output

Satu baris per segitiga, berisi tipe segitiga:
```
sama sisi
sama kaki
siku-siku
sembarang
```

---

## Contoh Input dan Output

### Contoh 1 — Segitiga Sama Sisi

Titik: `(0,0)`, `(1,0)`, `(0.5, 0.866)` — segitiga equilateral sisi = 1

```
Input : 0 0  1 0  0.5 0.866
Output: sama sisi
```

### Contoh 2 — Segitiga Sama Kaki

Titik: `(0,0)`, `(2,0)`, `(1,2)` — dua sisi sama panjang

```
Input : 0 0  2 0  1 2
Output: sama kaki
```

### Contoh 3 — Segitiga Siku-Siku

Titik: `(0,0)`, `(3,0)`, `(0,4)` — triplet Pythagoras 3-4-5

```
Input : 0 0  3 0  0 4
Output: siku-siku
```

### Contoh 4 — Segitiga Sembarang

Titik: `(0,0)`, `(4,0)`, `(1,3)` — tidak ada sisi sama, bukan siku-siku

```
Input : 0 0  4 0  1 3
Output: sembarang
```

### Contoh 5 — Multiple Input Sekaligus

```
Input:
0 0  1 0  0.5 0.866
0 0  2 0  1 2
0 0  3 0  0 4
0 0  4 0  1 3

Output:
sama sisi
sama kaki
siku-siku
sembarang
```

---

## Metodologi Pengerjaan di WSL Ubuntu

### Prasyarat

Buka terminal WSL Ubuntu dan pastikan *build tools* tersedia:

```bash
# Cek versi g++
g++ --version

# Cek make
make --version

# Jika belum terinstall:
sudo apt update
sudo apt install -y build-essential
```

### Langkah Kompilasi dan Eksekusi

**1. Ekstrak ZIP dan masuk ke folder project:**
```bash
unzip assignment3-main.zip
cd assignment3-main
```

**2. Buat folder `obj` jika belum ada:**
```bash
mkdir -p obj
```

**3. Build dengan Make:**
```bash
make
```

Output yang diharapkan:
```
g++ -std=c++11 -Wall -o obj/main.o      -c src/main.cpp
g++ -std=c++11 -Wall -o obj/point2d.o  -c src/point2d.cpp
g++ -std=c++11 -Wall -o obj/triangles.o -c src/triangles.cpp
g++ -std=c++11 -Wall -o myapp obj/main.o obj/point2d.o obj/triangles.o
```

**4. Jalankan program — input manual (ketik, akhiri dengan Ctrl+D):**
```bash
./myapp
```

**5. Jalankan program — input dari pipe:**
```bash
echo "0 0  3 0  0 4" | ./myapp
```

**6. Jalankan program — input dari file:**
```bash
# Buat file input
cat > input.txt << EOF
0 0  1 0  0.5 0.866
0 0  2 0  1 2
0 0  3 0  0 4
0 0  4 0  1 3
EOF

# Jalankan
./myapp < input.txt
```

**7. Membersihkan hasil build:**
```bash
make clean
```

**8. Rebuild dari awal:**
```bash
make clean && make
```

---

## Catatan Perbaikan dari Template

| File | Masalah | Perbaikan |
|---|---|---|
| `point2d.hpp` | `SetY` dan `SetZ` salah mengisi `_x` | Diperbaiki agar `SetY` → `_y` dan `SetZ` → `_z` |
| `point2d.hpp` | Tidak ada method `distance` | Ditambahkan `static float distance(const Point2D&, const Point2D&)` |
| `main.cpp` | Include `triangle.hpp` (file tidak ada) | Diubah ke `triangles.hpp` sesuai nama file yang tersedia |
| `triangles.cpp` | Seluruh isi kosong | Diimplementasikan penuh |
| `triangles.hpp` | Tidak ada `#ifndef` guard | Ditambahkan include guard |

---

## Kesimpulan

Program Triangle Type Checker berhasil mengimplementasikan:

- **Encapsulation** — atribut `Point2D` dan `Triangle` bersifat private, diakses via getter/setter
- **Operator overloading** — `+`, `-`, `*` pada `Point2D`
- **Static method** — `Point2D::distance()` sebagai utilitas perhitungan jarak
- **Algoritma geometri** — penentuan tipe segitiga berbasis teorema Pythagoras dan perbandingan sisi dengan toleransi floating-point
- **STL vector** — penyimpanan banyak segitiga sekaligus sebelum diproses
