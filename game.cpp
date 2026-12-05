#include <ncurses.h>
#include <fstream>
#include <cstdlib>
#include <ctime>
using namespace std;

const int JUMLAH_MUSUH = 5;
const int BATAS_KIRI = 1;
const int BATAS_KANAN = 15;
const int TINGGI_JALAN = 20;

int px = 8;
int nyawa = 3;
int skor = 0;
int rekor = 0;
int frame = 0;

int ex[JUMLAH_MUSUH];
int ey[JUMLAH_MUSUH];

// ===== Bagian Safira: variabel item immunity =====
int itemX = -1;
int itemY = -1;
bool immunity = false;
time_t waktuImmunity = 0;

void muatHighScore() {
    ifstream file("skor.txt");

    if (file.is_open()) {
        file >> rekor;
        file.close();
    }
}

void simpanHighScore() {
    ofstream file("skor.txt");

    if (file.is_open()) {
        file << skor;
        file.close();
    }
}

void inisialisasiGame() {
    srand(time(0));

    for (int i = 0; i < JUMLAH_MUSUH; i++) {
        ey[i] = -1;
    }

    muatHighScore();

    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    start_color();

    init_pair(1, COLOR_YELLOW, COLOR_BLACK);
    init_pair(2, COLOR_RED, COLOR_BLACK);

    mvprintw(5, 3, "TURBO RACER 8-BIT");
    mvprintw(7, 3, "Hindari mobil V !");
    mvprintw(8, 3, "Nyawa: 3. Habis = GAME OVER");
    mvprintw(10, 3, "Ambil item * untuk Immunity 7 Detik!");
    mvprintw(12, 3, "Tekan tombol apa saja...");
    refresh();
    getch();
}

void prosesKontrolPemain() {
    int delay = 120 - skor * 2;

    if (delay < 40) {
        delay = 40;
    }

    timeout(delay);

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

// ===== Bagian Safira: fungsi item immunity =====
void munculkanItem() {
    if (itemY == -1 && rand() % 100 == 0) {
        itemX = 1 + rand() % 15;
        itemY = 0;
    }
}

void prosesItem() {
    if (itemY == -1) {
        return;
    }

    itemY++;

    if (itemY == 18 && itemX == px) {
        immunity = true;
        waktuImmunity = time(0) + 7;
        itemY = -1;
        beep();
    }
    else if (itemY > 19) {
        itemY = -1;
    }
}

void gambarItem() {
    if (itemY != -1) {
        attron(COLOR_PAIR(1));
        mvaddch(itemY, itemX, '*');
        attroff(COLOR_PAIR(1));
    }
}

void prosesImmunity() {
    if (immunity && time(0) >= waktuImmunity) {
        immunity = false;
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
        munculkanItem();      // Safira
        prosesItem();         // Safira
        prosesImmunity();     // Safira

        clear();
        frame++;

        for (int y = 0; y < TINGGI_JALAN; y++) {
            mvaddch(y, 0, '|');
            mvaddch(y, 16, '|');

            if ((y + frame) % 4 < 2) {
                mvaddch(y, 8, '.');
            }
        }

        for (int i = 0; i < JUMLAH_MUSUH; i++) {

            if (ey[i] == -1) {
                continue;
            }

            ey[i]++;

            if (ey[i] == 18 && ex[i] == px) {

                // Safira: kebal saat immunity aktif
                if (!immunity) {
                    nyawa--;
                    beep();
                }

                ey[i] = -1;
            }
            else if (ey[i] > 19) {
                ey[i] = -1;
                skor++;
            }
            else {
                attron(COLOR_PAIR(2));
                mvaddch(ey[i], ex[i], 'V');
                attroff(COLOR_PAIR(2));
            }
        }

        gambarItem();         // Safira

        attron(COLOR_PAIR(1));
        mvaddch(18, px, 'A');
        attroff(COLOR_PAIR(1));

        mvprintw(1, 19, "SKOR  : %d", skor);
        mvprintw(2, 19, "REKOR : %d", rekor);
        mvprintw(3, 19, "NYAWA : %d", nyawa);
        mvprintw(4, 19, "IMMUNITY: %s",
                 immunity ? "AKTIF" : "NONAKTIF");   // Safira

        refresh();
    }

    if (skor > rekor) {
        rekor = skor;
        simpanHighScore();
    }

    clear();
    mvprintw(8, 5, "GAME OVER");
    mvprintw(10, 5, "Skor kamu: %d", skor);
    mvprintw(12, 5, "Tekan tombol apa saja...");
    refresh();

    timeout(-1);
    getch();

    endwin();

    return 0;
}


    
            k;
        
