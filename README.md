# SLIMEBOUND — Arcane Neon Survival Platformer

Gim 2D *action-platformer* bertema **Arcane Neon Dungeon** yang dikembangkan menggunakan bahasa pemrograman **C++** dan library **Raylib 6.2**. Pemain berperan sebagai *Knight* yang harus bertahan hidup melewati gelombang (*wave*) serangan monster slime di setiap stage hingga mengalahkan boss utama, **King Slime**.

---

## 1. Identitas Tim Pengembang
* **Ketua Tim:** M. Farhan Zaky (`245150207111041`)
* **Anggota Tim:** Gregory Daniello (`245150207111064`)

## 2. Fitur Utama
* **Sistem Progres 3 Stage Bertahap:**
  * **Level 1 (Slime Outpost):** 3 Wave (*Green Slime* & *Arcane Spitter*)
  * **Level 2 (Arcane Sanctum):** 3 Wave (*Spitter Invasion*)
  * **Level 3 (Royal Throne):** 1 Boss Wave (*King Slime* dengan *Enraged Mode*)
* **Mekanik Boss Dinamis:** King Slime memasuki *Enraged Mode* saat HP tersisa 50% atau kurang dengan perubahan sprite, kecepatan gerak, dan pola serangan.
* **Sistem Audio Lengkap:** *Background Music* (Menu, Gameplay, Boss Battle) serta *Sound Effects* (Player & Enemy) dilengkapi tombol *Mute* terpisah.
* **Antarmuka & Tampilan:** Layar *Fullscreen* otomatis (dapat diubah melalui tombol UI atau `F11`), pop-up panduan kontrol sebelum Stage 1, menu *Pause* (`ESC`), efek *Screen Shake*, dan layar *Credits* penutup.

## 3. Kontrol Permainan
| Tombol | Fungsi |
| :--- | :--- |
| **`A`** / **`D`** | Bergerak ke kiri dan kanan |
| **`W`** | Melompat ke platform |
| **`J`** | Menembakkan proyektil *Arcane Orb* |
| **`ESC`** | Membuka menu *Pause* (Resume, Level Select, Main Menu, Mute Music/SFX, Fullscreen) |
| **`F11`** | Beralih mode *Fullscreen* / *Windowed* |

## 4. Cara Menjalankan & Kompilasi

### Menjalankan Langsung (Windows 64-bit)
1. Pastikan file `SLIMEBOUND.exe` dan folder `assets/` berada di dalam satu direktori yang sama.
2. Klik dua kali pada **`SLIMEBOUND.exe`** untuk memulai permainan.

### Kompilasi Ulang dari Source Code
1. Buka **x64 Native Tools Command Prompt for VS** (Visual Studio).
2. Arahkan direktori terminal ke folder utama proyek (tempat `build.bat` berada).
3. Jalankan perintah berikut:
   ```bat
   build
