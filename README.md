# RFID Web Login — README

Project kecil ini menunjukkan cara menggunakan modul RC522 (MFRC522) dengan Arduino untuk membaca UID kartu RFID, mengirim UID lewat Serial, dan melakukan otentikasi sederhana melalui antarmuka web yang memanfaatkan Web Serial API.

## Struktur proyek

- `rfid_login.ino` — Sketch Arduino (MFRC522). Mengirimkan baris berformat `UID_SCAN:<HEX_UID>` melalui Serial pada baud 115200.
- `index.html` — Halaman login berbasis Web Serial. Klik tombol untuk memilih perangkat serial, lalu sentuhkan kartu untuk masuk (whitelist berbasis array `ALLOWED_RFIDS`).
- `dashboard.html` — Contoh halaman tujuan setelah login berhasil.
- `test.html` — (Opsional) file tambahan untuk eksperimen.

> File utama yang akan Anda gunakan: `rfid_login.ino` dan `index.html`.

## Hardware yang dibutuhkan

- Arduino (Uno / Leonardo / Nano / kompatibel)
- Modul RC522 (MFRC522)
- Kabel jumper
- Komputer dengan port USB

Wiring RC522 ke Arduino (default sesuai sketch):

- SDA (SS) -> D10
- RST -> D9
- MOSI -> D11
- MISO -> D12
- SCK -> D13
- VCC -> 3.3V (JANGAN gunakan 5V pada RC522)
- GND -> GND

## Software yang dibutuhkan

- Arduino IDE (atau PlatformIO)
- Library Arduino: `MFRC522` (oleh Github user miguelbalboa) — pasang lewat Library Manager
- Browser yang mendukung Web Serial API: Google Chrome atau Microsoft Edge (Chromium)
- (Opsional) Python 3 untuk menjalankan local server

## Langkah 1 — Upload sketch ke Arduino

1. Buka `rfid_login.ino` di Arduino IDE.
2. Pastikan board, port, dan kecepatan upload sudah benar.
3. Pasang library `MFRC522` jika belum ada (Sketch -> Include Library -> Manage Libraries... -> cari "MFRC522").
4. Upload sketch.

Sketch akan mencetak ke Serial baris yang dimulai dengan `UID_SCAN:` diikuti UID dalam format hex (contoh: `UID_SCAN:93FE280D`). Sketch menggunakan baud 115200.

Anda bisa memverifikasi output menggunakan Serial Monitor (baud 115200). Ingat untuk menutup Serial Monitor sebelum membiarkan `index.html` mengakses port via Web Serial.

## Langkah 2 — Menjalankan antarmuka web (Web Serial API)

Web Serial API hanya bekerja pada secure contexts (https) atau `localhost`. Untuk kemudahan, jalankan server lokalan dari folder proyek.

gunakan extensi Live Server di VSCode

Lalu buka browser Chrome/Edge dan pergi ke:

```
http://localhost:5000/index.html
```

Alternatif (Node.js):

```cmd
cd /test-web-serial"
npx http-server -p 5000
```

## Langkah 3 — Menghubungkan dan menggunakan

1. Pastikan Arduino tersambung lewat USB dan sketch sudah berjalan.
2. Buka `index.html` di Chrome/Edge pada `http://localhost:5000`.
3. Klik tombol "Hubungkan Pemindai USB". Browser akan meminta izin untuk mengakses perangkat serial.
4. Pilih port Arduino yang sesuai.
5. Ketika terhubung, pesan pada area scan akan berubah menjadi "Terhubung. Silahkan pindai kartu.".
6. Sentuhkan kartu RFID ke pembaca. UID akan muncul di antarmuka jika terdeteksi.
7. Jika UID ada di whitelist (`ALLOWED_RFIDS` di `index.html`), pengguna akan dialihkan ke `dashboard.html`.

### Mengubah daftar yang diizinkan

Buka `index.html` dan sunting array `ALLOWED_RFIDS` di bagian atas skrip JavaScript. Contoh:

```js
const ALLOWED_RFIDS = [
  "93FE280D",
  "0A1B2C3D"
];
```

UID harus dalam format HEX (huruf besar) tanpa spasi, sama persis seperti yang dikirim oleh Arduino (`UID_SCAN:...`).

## Debug & Troubleshooting

- Pastikan Serial Monitor (di Arduino IDE) ditutup saat menggunakan Web Serial API; hanya satu klien serial yang boleh membuka port.
- Jika tidak ada perangkat yang muncul di dialog, coba cabut-cabut kabel USB atau ganti kabel.
- Periksa wiring: RC522 membutuhkan 3.3V.
- Jika Web Serial tidak tersedia, pastikan Anda menggunakan Chrome/Edge terbaru dan membuka dari `localhost` atau melalui HTTPS.
- Jika UID terlihat di Serial Monitor tetapi tidak muncul di web, pastikan baud rate di sketch (`Serial.begin(115200)`) cocok dengan harapan `index.html` (115200).
- Gunakan Developer Tools (Console) di browser untuk melihat pesan debug dari `index.html`.

## Keamanan dan catatan penting

- Whitelist di `index.html` hanya contoh sederhana untuk demo. Menyimpan daftar UID di sisi klien tidak aman untuk produksi.
- Untuk aplikasi nyata, lakukan otentikasi di server, gunakan HTTPS, dan jangan mengandalkan JavaScript klien untuk keputusan akses penting.

## Menguji tanpa perangkat (opsional)

Jika Anda ingin menguji antarmuka web tanpa hardware, Anda bisa memodifikasi sementara `index.html` agar memanggil `authenticateUID("SOMEUID")` lewat console atau menambahkan tombol tes.

Contoh di Console (DevTools):

```js
// Simulasi UID yang diterima
authenticateUID('93FE280D');
```
