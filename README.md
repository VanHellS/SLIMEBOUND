========================================================================
                              SLIMEBOUND
                   Arcane Neon Survival Platformer
========================================================================

1. IDENTITAS TIM PENGEMBANG
------------------------------------------------------------------------
- Ketua Tim   : M. Farhan Zaky (245150207111041)
- Anggota Tim : Gregory Daniello (245150207111064)

2. DESKRIPSI GIM
------------------------------------------------------------------------
SLIMEBOUND adalah gim 2D action-platformer bertema Arcane Neon Dungeon 
yang dikembangkan menggunakan bahasa pemrograman C++ dan library Raylib. 
Pemain berperan sebagai Knight yang harus bertahan hidup melewati 
gelombang (wave) serangan monster slime di setiap stage hingga mengalahkan 
boss utama, King Slime.

3. FITUR UTAMA
------------------------------------------------------------------------
- Sistem Progres 3 Stage Bertahap:
  * Level 1 (Slime Outpost)  : 3 Wave (Green Slime & Arcane Spitter)
  * Level 2 (Arcane Sanctum) : 3 Wave (Invasi Arcane Spitter)
  * Level 3 (Royal Throne)   : 1 Boss Wave (King Slime dengan Enraged Mode)
- Mekanik Boss Dinamis: King Slime memasuki Enraged Mode saat HP tersisa 
  50% atau kurang dengan perubahan sprite, kecepatan, dan pola serangan.
- Sistem Audio Lengkap: Background Music (Menu, Gameplay, Boss Battle) 
  serta Sound Effects (Player & Enemy) dilengkapi tombol Mute terpisah.
- Antarmuka & Tampilan: Layar Fullscreen otomatis (dapat diubah melalui 
  tombol UI atau F11), pop-up panduan kontrol sebelum Stage 1, sistem 
  Pause (ESC), efek Screen Shake, dan layar Credits penutup.

4. KONTROL PERMAINAN
------------------------------------------------------------------------
- [A] / [D] : Bergerak ke kiri dan kanan
- [W]       : Melompat ke platform
- [J]       : Menembakkan proyektil Arcane Orb
- [ESC]     : Membuka menu Pause (Resume, Level Select, Main Menu, 
              Mute Music/SFX, dan pengaturan Fullscreen)
- [F11]     : Beralih mode Fullscreen / Windowed

5. STRUKTUR PAKET & CARA MENJALANKAN GIM
------------------------------------------------------------------------
1. Ekstrak seluruh isi arsip ZIP ini ke dalam satu folder.
2. Untuk langsung bermain, klik dua kali pada "SLIMEBOUND.exe" 
   (pastikan folder "assets" tetap berada satu folder dengan file .exe).

6. SPESIFIKASI & CARA KOMPILASI ULANG (SOURCE CODE)
------------------------------------------------------------------------
- Bahasa & Library : C++ (MSVC x64) & Raylib 6.2
- Sistem Operasi   : Windows 10 / Windows 11 (64-bit)
- Cara Build       :
  1. Buka "x64 Native Tools Command Prompt for VS" (Visual Studio).
  2. Arahkan direktori ke folder hasil ekstrak (tempat build.bat berada).
  3. Jalankan perintah: build
========================================================================