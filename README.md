# Panduan Penggunaan Fungsi Robot X-MegaPro

Dokumen ini menjelaskan cara menggunakan berbagai fungsi yang tersedia di perangkat lunak robot X-MegaPro. Setiap fungsi dijelaskan beserta parameter dan contoh penggunaannya.

## Inisialisasi & Pengaturan Awal

Fungsi-fungsi ini biasanya ditempatkan di dalam file `setting.h` untuk mengkonfigurasi perilaku robot sebelum dijalankan.

---

### `setMode(mode)`
Mengatur mode operasi robot.

- **Parameter:**
  - `mode`: Mode yang akan digunakan. Pilihan yang tersedia:
    - `mazesolving`
    - `transporter`
    - `fire_fighting`

- **Contoh:**
  ```cpp
  setMode(fire_fighting);
  ```

---

### `setTeamName("nama_tim")`
Mengatur nama tim yang akan ditampilkan di layar OLED.

- **Parameter:**
  - `nama_tim`: String dengan nama tim (maksimal 10 karakter).

- **Contoh:**
  ```cpp
  setTeamName("X-megaPro");
  ```

---

### `linecolor(warna)`
Mengatur warna garis yang akan diikuti oleh robot.

- **Parameter:**
  - `warna`: Warna garis pada lintasan. Pilihan: `black` atau `white`.

- **Contoh:**
  ```cpp
  linecolor(black);
  ```

---

### `setSensorSensivity(nilai)`
Mengatur sensitivitas sensor garis saat kalibrasi.

- **Parameter:**
  - `nilai`: Tingkat sensitivitas (0-100).

- **Contoh:**
  ```cpp
  setSensorSensivity(40);
  ```

---

### `setDiameterRoda(diameter)`
Mengatur diameter roda robot dalam centimeter. Penting untuk akurasi fungsi berbasis jarak seperti `linecm` dan `belok`.

- **Parameter:**
  - `diameter`: Diameter roda dalam cm.

- **Contoh:**
  ```cpp
  setDiameterRoda(3.7);
  ```

---

### `PID(nomor)`
Memilih setelan PID yang akan digunakan.

- **Parameter:**
  - `nomor`: Nomor PID (1-5) yang telah diatur di menu, atau `0` untuk Auto-PID.

- **Contoh:**
  ```cpp
  PID(0); // Menggunakan Auto-PID
  ```

---

## Fungsi Gerakan & Navigasi

Fungsi-fungsi ini digunakan untuk mengontrol pergerakan robot di lintasan.

---

### `line(sensor, speed, backbrake)`
Robot mengikuti garis hingga sensor yang ditentukan mendeteksi persimpangan.

- **Parameter:**
  - `sensor`: Jenis sensor yang digunakan untuk berhenti (misal: `fl`, `fr`, `sr`, `sl`, `ff`). Lihat `Rumus.h` untuk daftar lengkap.
  - `speed`: Kecepatan motor (0-255).
  - `backbrake`: Nilai pengereman setelah berhenti (-500 hingga 500).

- **Contoh:**
  ```cpp
  // Robot jalan dengan kecepatan 150 dan berhenti setelah sensor depan-kiri (fl) mendeteksi garis
  line(fl, 150, 0);
  ```

---

### `linecount(jumlah, sensor, speed, backbrake)`
Robot mengikuti garis dan berhenti setelah melewati sejumlah persimpangan yang ditentukan.

- **Parameter:**
  - `jumlah`: Jumlah persimpangan yang harus dilewati.
  - `sensor`, `speed`, `backbrake`: Sama seperti fungsi `line`.

- **Contoh:**
  ```cpp
  // Robot jalan dan melewati 4 persimpangan yang dideteksi sensor depan-kanan (fr)
  linecount(4, fr, 150, 0);
  ```

---

### `linecm(speed, distance, backbrake)`
Robot mengikuti garis sejauh jarak yang ditentukan (menggunakan encoder).

- **Parameter:**
  - `speed`: Kecepatan motor (0-255).
  - `distance`: Jarak yang harus ditempuh dalam cm.
  - `backbrake`: Nilai pengereman.

- **Contoh:**
  ```cpp
  // Robot mengikuti garis dengan kecepatan 150 sejauh 36 cm
  linecm(150, 36, 0);
  ```

---

### `linedelay(speed, timer, backbrake)`
Robot mengikuti garis selama durasi waktu yang ditentukan.

- **Parameter:**
  - `speed`: Kecepatan motor (0-255).
  - `timer`: Durasi dalam milidetik (ms).
  - `backbrake`: Nilai pengereman.

- **Contoh:**
  ```cpp
  // Robot mengikuti garis dengan kecepatan 150 selama 300 ms
  linedelay(150, 300, 0);
  ```

---

### `belok(derajat)`
Robot berputar sesuai derajat yang ditentukan (menggunakan encoder).

- **Parameter:**
  - `derajat`: Sudut putaran. Nilai positif untuk putar kanan, negatif untuk putar kiri.

- **Contoh:**
  ```cpp
  // Robot berputar ke kanan 90 derajat
  belok(90);
  
  // Robot berputar ke kiri 105 derajat
  belok(-105);
  ```

---

### `motor(left_speed, right_speed, timer)`
Menggerakkan motor secara langsung tanpa mengikuti garis selama durasi tertentu.

- **Parameter:**
  - `left_speed`: Kecepatan motor kiri (-255 hingga 255).
  - `right_speed`: Kecepatan motor kanan (-255 hingga 255).
  - `timer`: Durasi dalam milidetik (ms).

- **Contoh:**
  ```cpp
  // Robot maju lurus dengan kecepatan 150 selama 15 ms
  motorcm(150, 150, 15);
  ```

---

### `lostline(speed, backbrake)`
Robot maju mengikuti garis sampai kehilangan jejak garis (masuk ke area putih).

- **Parameter:**
  - `speed`: Kecepatan motor (0-255).
  - `backbrake`: Nilai pengereman.

- **Contoh:**
  ```cpp
  lostline(150, 0);
  ```

---

## Fungsi Aksi Khusus

Fungsi untuk mode-mode spesifik seperti Fire Fighting.

---

### `readcolor(speed_fan, timer)`
Robot berhenti untuk mendeteksi warna. Jika merah, kipas menyala. Jika hijau, LED berkedip.

- **Parameter:**
  - `speed_fan`: Kecepatan kipas jika warna merah terdeteksi (0-255).
  - `timer`: Durasi kipas menyala atau LED berkedip dalam ms.

- **Contoh:**
  ```cpp
  // Robot mendeteksi warna, jika merah, kipas menyala dengan kecepatan 150 selama 1 detik
  readcolor(150, 1000);
  ```

---

### `motorfan(speed_fan, timer)`
Robot berhenti dan menyalakan kipas selama durasi tertentu.

- **Parameter:**
  - `speed_fan`: Kecepatan kipas (0-255).
  - `timer`: Durasi kipas menyala dalam ms.

- **Contoh:**
  ```cpp
  // Menyalakan kipas dengan kecepatan 80 selama 1 detik
  motorfan(80, 1000);
  ```

---

### `led(counter, timer_on, timer_off)`
Robot berhenti dan menyalakan LED berkedip.

- **Parameter:**
  - `counter`: Jumlah kedipan.
  - `timer_on`: Durasi LED menyala dalam ms.
  - `timer_off`: Durasi LED mati dalam ms.

- **Contoh:**
  ```cpp
  // LED berkedip 3 kali (nyala 250ms, mati 250ms)
  led(3, 250, 250);
  ```

---

## Utilitas

---

### `next`
Menjeda operasi robot. Robot akan melanjutkan setelah tombol START ditekan lagi.

- **Contoh:**
  ```cpp
  line(fr, 150, 0);
  next; // Menunggu tombol START sebelum melanjutkan ke perintah berikutnya
  belok(90);
  ```

---

### `rem(timer)`
Robot berhenti sejenak sesuai durasi yang ditentukan.

- **Parameter:**
  - `timer`: Durasi berhenti dalam ms.

- **Contoh:**
  ```cpp
  // Berhenti selama 2 detik
  rem(2000);
  ```
