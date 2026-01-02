#include <iostream>
#include <chrono>

using namespace std;
using namespace std::chrono;


const int MAX = 5000;

struct Shift {
    int Hari;
    int Pekerja;
    int Shift;
};
struct Jadwal {
    Shift data[MAX];
};
Jadwal buatShiftIteratif(int D, int N) {
    Jadwal jadwal;
    int posisi;

    for (int hari = 0; hari < D; hari++) {
        for (int pekerja = 0; pekerja < N; pekerja++) {
            posisi = (hari * N) + pekerja;

            jadwal.data[posisi].Hari    = hari;
            jadwal.data[posisi].Pekerja = pekerja;
            jadwal.data[posisi].Shift   = (hari + pekerja) % 3;
        }
    }

    return jadwal;
}
Jadwal buatShiftRecursive(int D, int N) {
    static int idx = 0;
    static Jadwal jadwal;

    int total = D * N;

    if (idx == total) {
        idx = 0;
        return jadwal;
    }

    int hari = idx / N;
    int pekerja = idx % N;

    jadwal.data[idx].Hari    = hari;
    jadwal.data[idx].Pekerja = pekerja;
    jadwal.data[idx].Shift   = (hari + pekerja) % 3;

    idx++;
    return buatShiftRecursive(D, N);
}
int main() {
    int D = 5;
    int N = 20;

    volatile long long checksum = 0;

    const int ITER = 200000;

    auto start = high_resolution_clock::now();

    for (int i = 0; i < ITER; i++) {
        Jadwal j = buatShiftIteratif(D, N);
        checksum += j.data[i % (D * N)].Shift;
    }

    auto end = high_resolution_clock::now();

    auto durasi = duration_cast<microseconds>(end - start);

    cout << "Checksum: " << checksum << endl;
    cout << "Total time: " << durasi.count() << " us\n";
    cout << "Avg per call: "
         << (double)durasi.count() / ITER
         << " us\n";
}
