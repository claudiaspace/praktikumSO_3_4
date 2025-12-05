#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int main() {

    pid_t pid = fork(); // Membuat proses baru. Parent mendapat PID child, child mendapat 0.

    if (pid < 0) { //jika pid < 0 berarti fork gagal dilakukan
        perror("fork gagal"); // menampilkan pesan error
        exit(1); // keluar dari program
    }

    // CHILD → Worker yang menjalankan tugas
    else if (pid == 0) { // mengecek apakah proses adalah child, child memiliki pid 0
        printf("[CHILD] Worker mulai mengerjakan tugas perhitungan...\n");

        int sum = 0; // variabel untuk menyimpan hasil penjumlahan
        for (int i = 1; i <= 5; i++) { //melakuukan penjumlahan sederhana dari 1 sampai 5
            sum += i; // menambahkan nilai i ke sum
            printf("[CHILD] Menghitung... total = %d\n", sum);
            sleep(1);   // simulasi waktu pekerjaan
        }

        printf("[CHILD ] Worker selesai. Hasil akhir = %d\n", sum); // menampilkan hasil akhir saat perhitungan sudah selesai dilakukan
        exit(0); //mengakhiri proses child
    }

    // PARENT → Manager yang menunggu laporan
    else { // dijalankan oleh proses parent (pid > 0) dan parent bertindak sebagai "manager" yang menunggu hasil pengerjaan child
        printf("[PARENT] Manager menunggu worker menyelesaikan tugas...\n");
        sleep(6);   // memberi waktu untuk child bekerja

        printf("[PARENT] Worker telah selesai. Manager melakukan proses lanjutan...\n");
    }

    return 0;
}

