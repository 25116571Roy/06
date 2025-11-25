/*
* Catch Me If You Can
* Game kejar-kejaran antara 'hero' dan 'enemy'
* hero harus mengejar enemy yang bergerak secara acak
* bila hero berhasil menangkap enemy, skor akan bertambah
* 
* Kontrol
* - ESC			keluar
* - Panah		pergerakan
* 
*/

#include <iostream> // Untuk input-output standar (cout, cin)
#include <conio.h>  // Untuk _getch() (baca tombol) dan _kbhit() (deteksi tombol)
#include <cstdlib>  // Untuk fungsi random (srand, rand)
#include <ctime>    // Untuk fungsi waktu (time) - dipakai untuk mengacak seed random

#include "cursor.h" // PERHATIAN: Ini adalah file header buatan sendiri (custom), bukan standar C++.
// File ini berisi fungsi untuk warna (setcolor) dan posisi kursor (gotoxy).

using namespace std; // Agar tidak perlu menulis std:: sebelum cout
using namespace cur; // Agar bisa menggunakan fungsi dari cursor.h langsung
int main()
{
	system("title Catch Me If You Can"); // Mengubah judul window console
	
	// koordinat awal hero 
	short heroX = 30;
	short heroY = 12;

	// koordinat awal enemy
	short enemX = 30;
	short enemY = 5;

	// arah pergerakan disimbolkan dengan 4 karakter:
	// U	atas
	// D	bawah
	// L	kiri
	// R	kanan
	char heroDir = ' ';		// hero (' ' berarti hero diam diawal)
	char enemDir = 'U';		// enemy ( enemy bergerak ke atas diawal)

	short tick = 0;			// counter perulangan
	int score = 0;			// skor

	srand((unsigned int)time(NULL)); // Mengacak angka random berdasarkan waktu saat ini

	while (true)
	{
		system("cls"); // Menghapus layer terminal agar frame bisa digambar dengan bersih

		// menggambar garis bawah
		setcolor(4, 1);// mengubah warna teks menjadi 4() dan backgraund menjadi 1() 
		gotoxy(1, 29);// memindah kursor ke bawah (baris ke 29)
		for(int i = 0; i < 60; ++i)
			cout << char(196);// menampikan karakter 196 dari tabel ASCII

		// menggambar enemy
		if (enemDir == 'U' && enemY > 2) enemY--;  // Kalau ke Atas, Y berkurang (naik)
		if (enemDir == 'L' && enemX > 2) enemX--;  // Kalau ke Kiri, X berkurang (kiri)
		if (enemDir == 'D' && enemY < 28) enemY++; // Kalau ke Bawah, Y bertambah (turun)
		if (enemDir == 'R' && enemX < 59) enemX++; // Kalau ke Kanan, X bertambah (kanan)

		gotoxy(enemX, enemY); // memindah kursor ke lokasi baru musuh
		// range set collor 0-15
		setcolor(13, 4); // mengubah warna menjadi ungu (13 adalah warna text dan 4 adalah warna bayangan text)
		cout << char(219);// menampikan karakter 219 dari tabel ASCII

		// menggambar hero
		// untuk if dibawah ini sama fungsinya seperti di menggambar enemy
		if (heroDir == 'U' && heroY > 1) heroY--;
		if (heroDir == 'L' && heroX > 1) heroX--;
		if (heroDir == 'D' && heroY < 28) heroY++;
		if (heroDir == 'R' && heroX < 59) heroX++;
		//


		gotoxy(heroX, heroY);// memidah kursor ke lokasi baru hero
		setcolor(3, 0); // mengubah warna menjadi
		cout << char(219);// menampikan karakter 219 dari tabel ASCII

		// menampilkan 'press ESC to exit
		gotoxy(1, 30);
		setcolor(7, 0);
		cout << "press ";
		setcolor(0, 7);
		cout << " ESC ";
		setcolor(7, 0);
		cout << " to exit";

		// menampilkan score
		gotoxy(50, 30);
		setcolor(3, 0);
		cout << "score: ";
		setcolor(10, 0);
		cout << score << ' ';

		// mendeteksi apakah posisi hero dan enemy sama
		if (heroX == enemX && heroY == enemY)
		{
			// tambahkan score
			score++;
			Beep(440, 100);

			// reset posisi hero dan enemy
			heroX = 30;
			heroY = 12;
			enemX = 30;
			enemY = 5;

			// reset arah hero dan enemy
			heroDir = ' ';
			enemDir = ' ';
		}

		// mendeteksi input dari keyboard
		// fungsi _kbhit() memungkinkan agar perulangan
		// tetap berjalan tanpa tertahan oleh penekanan tombol
		if (_kbhit())
		{
			char key = _getch();
			if (key == 27) break;
			if (key == 72) heroDir = 'U';
			if (key == 75) heroDir = 'L';
			if (key == 80) heroDir = 'D';
			if (key == 77) heroDir = 'R';
		}

		// tiap 5x tick
		// acak arah pergerakan enemy
		tick++;
		if (tick >= 5)
		{
			int rnd = rand() % 12 + 1;
			if (rnd < 4) enemDir = 'U';
			else if (rnd < 7) enemDir = 'D';
			else if (rnd < 10) enemDir = 'L';
			else enemDir = 'R';

			tick = 0;
		}

		Sleep(200);
	}
	
	return 0;
}