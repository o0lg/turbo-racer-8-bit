#include <ncurses.h>
#include <fstream>
#include <cstdlib>
#include <ctime>
using namespace std;

int main() {
    srand(time(0));
    int px = 8, nyawa = 3, skor = 0, rekor = 0, frame = 0;
    int ex[5], ey[5];
    for (int i = 0; i < 5; i++) ey[i] = -1;

    ifstream baca("skor.txt");
    baca >> rekor;
    baca.close();

    initscr();
    cbreak(); noecho(); curs_set(0);
    keypad(stdscr, TRUE);
    start_color();
    init_pair(1, COLOR_YELLOW, COLOR_BLACK);
    init_pair(2, COLOR_RED, COLOR_BLACK);

    mvprintw(5, 3, "TURBO RACER 8-BIT");
    mvprintw(7, 3, "Hindari mobil V !");
    mvprintw(8, 3, "Nyawa: 3. Habis = GAME OVER");
    mvprintw(10, 3, "Tekan tombol apa saja...");
    getch();
    

int ch = getch();

    if (ch == KEY_LEFT && px > BATAS_KIRI) {
        px--;
    }
    else if (ch == KEY_RIGHT && px < BATAS_KANAN) {
        px++;
    }
    else if (ch == 'q') {
        nyawa = 0;
    }
}

void munculkanMusuh() {
    if (rand() % 3 == 0) {
        int i = rand() % JUMLAH_MUSUH;

        if (ey[i] == -1) {
            ex[i] = 1 + rand() % 15;
            ey[i] = 0;
        }
    }
}

int main() {
    inisialisasiGame();

    while (nyawa > 0) {

        prosesKontrolPemain();

        if (nyawa <= 0) {
            break;
        }

        munculkanMusuh();

        clear();
        frame++;

        for (int y = 0; y < TINGGI_JALAN; y++) {
            mvaddch(y, 0, '|');
            mvaddch(y, 16, '|');

            if ((y + frame) % 4 < 2) {
                mvaddch(y, 8, '.');
            }
        }
