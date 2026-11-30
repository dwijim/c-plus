/*
nama file : pacman-batasan-dinding.cpp

Labirin Pac-Man polos menggunakan karakter garis tabel (box drawing) dan ncurses
Kompilasi : g++ -std=c++17 -Wall -O2 pacman-batasan-dinding.cpp -o coba -lncursesw
Jalankan  : ./coba       (tekan tombol ESC untuk keluar)
Catatan   : butuh terminal UTF-8 dan library ncursesw (libncursesw5-dev / ncurses-devel)

dimodifikasi oleh dwi sakethi

*/
#include <ncurses.h>

#include <clocale>
#include <cstdio>
#include <string>
#include <vector>
#include <iostream>


using namespace std;

// '#' = dinding, ' ' = jalan, '-' = pintu rumah hantu
// Ubah isi array ini untuk membuat labirin sendiri (semua baris harus sama panjang).
static const vector<string> LABIRIN = {
    "###################",
    "#        #        #",
    "# ## ### # ### ## #",
    "#                 #",
    "# ## # ##### # ## #",
    "#    #   #   #    #",
    "#### ### # ### ####",
    "#### #       # ####",
    "#### # ##-## # ####",
    "     # #   # #     ",
    "#### # ##### # ####",
    "#### #       # ####",
    "#### ### # ### ####",
    "#    #   #   #    #",
    "# ## # ##### # ## #",
    "#                 #",
    "# ## ### # ### ## #",
    "#        #        #",
    "###################",
};

static const int TINGGI = LABIRIN.size();
static const int LEBAR = LABIRIN[0].size();

static const int PASANGAN_DINDING = 1;
static const int PASANGAN_PINTU = 2;

static bool adalahDinding(int baris, int kolom) {
    if (baris < 0 || baris >= TINGGI || kolom < 0 || kolom >= LEBAR) return false;
    return LABIRIN[baris][kolom] == '#' || LABIRIN[baris][kolom] == '-';
}

// Di luar papan dianggap "terbuka" agar bingkai terluar tetap tergambar penuh
static bool adalahTerbuka(int baris, int kolom) {
    if (baris < 0 || baris >= TINGGI || kolom < 0 || kolom >= LEBAR) return true;
    return !adalahDinding(baris, kolom);
}

// Dua sel dinding bertetangga disambung garis jika berada di tepi (outline) blok dinding,
// yaitu bila salah satu sel di sisi sampingnya terbuka. Bagian dalam blok tebal dikosongkan.
// (db, dk) = selisih baris dan kolom menuju sel tetangga.
static bool tersambung(int baris, int kolom, int db, int dk) {
    int barisTetangga = baris + db, kolomTetangga = kolom + dk;
    if (!adalahDinding(barisTetangga, kolomTetangga)) return false;
    if (db == 0)
        return adalahTerbuka(baris - 1, kolom) || adalahTerbuka(baris - 1, kolomTetangga) ||
               adalahTerbuka(baris + 1, kolom) || adalahTerbuka(baris + 1, kolomTetangga);
    return adalahTerbuka(baris, kolom - 1) || adalahTerbuka(barisTetangga, kolom - 1) ||
           adalahTerbuka(baris, kolom + 1) || adalahTerbuka(barisTetangga, kolom + 1);
}

// Indeks = bit: 1 = atas, 2 = kanan, 4 = bawah, 8 = kiri
static const char *KARAKTER_GARIS[16] = {
    " ", "║", "═", "╚", "║", "║", "╔", "╠",
    "═", "╝", "═", "╩", "╗", "╣", "╦", "╬",
};

#define KEY_ESC 27

#define wajah "😀"
//#define wajah "@"

int main() {

    short int barisAwal, kolomAwal,bariscek,kolomcek,kolomkanan,kolomkiri,kolomif;
    int tombol,i,jumlah_karakter;
    short int baris, kolom,barisArray, kolomArray,kolomnya;
    bool boleh[200] [200];


    wstring tulisan[20];
    string tulisan_sementara;
    tulisan[ 0] = L"1234567890123456789012345678901234567";
    tulisan[ 1] = L"╔═════════════════╦═════════════════╗";
    tulisan[ 2] = L"║                 ║                 ║";
    tulisan[ 3] = L"║   ═══   ═════   ║   ═════   ═══   ║";
    tulisan[ 4] = L"║                                   ║";
    tulisan[ 5] = L"║   ═══   ║   ════╦════   ║   ═══   ║";
    tulisan[ 6] = L"║         ║       ║       ║         ║";
    tulisan[ 7] = L"╠═════╗   ╠════   ║   ════╣   ╔═════╣";
    tulisan[ 8] = L"║     ║   ║               ║   ║     ║";
    tulisan[ 9] = L"╚═════╝   ║   ╔══   ══╗   ║   ╚═════╝";
    tulisan[10] = L"          ║   ║       ║   ║          ";
    tulisan[11] = L"╔═════╗   ║   ╚═══════╝   ║   ╔═════╗";
    tulisan[12] = L"║     ║   ║               ║   ║     ║";
    tulisan[13] = L"╠═════╝   ╠════   ║   ════╣   ╚═════╣";
    tulisan[14] = L"║         ║       ║       ║         ║";
    tulisan[15] = L"║   ═══   ║   ════╩════   ║   ═══   ║";
    tulisan[16] = L"║                                   ║";
    tulisan[17] = L"║   ═══   ═════   ║   ═════   ═══   ║";
    tulisan[18] = L"║                 ║                 ║";
    tulisan[19] = L"╚═════════════════╩═════════════════╝";


/*
    tulisan[ 0] = "1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7";
    tulisan[ 1] = "╔ ═ ═ ═ ═ ═ ═ ═ ═ ═ ═ ═ ═ ═ ═ ═ ═ ═ ╦ ═ ═ ═ ═ ═ ═ ═ ═ ═ ═ ═ ═ ═ ═ ═ ═ ═ ╗";
    tulisan[ 0] = "1234567890123456789012345678901234567";
    tulisan[ 1] = "╔═════════════════╦═════════════════╗";
    tulisan[ 2] = "║                 ║                 ║";
    tulisan[ 3] = "║   ═══   ═════   ║   ═════   ═══   ║";
    tulisan[ 4] = "║                                   ║";
    tulisan[ 5] = "║   ═══   ║   ════╦════   ║   ═══   ║";
    tulisan[ 6] = "║         ║       ║       ║         ║";
    tulisan[ 7] = "╠═════╗   ╠════   ║   ════╣   ╔═════╣";
    tulisan[ 8] = "║     ║   ║               ║   ║     ║";
    tulisan[ 9] = "╚═════╝   ║   ╔═══──══╗   ║   ╚═════╝";
    tulisan[10] = "          ║   ║       ║   ║          ";
    tulisan[11] = "╔═════╗   ║   ╚═══════╝   ║   ╔═════╗";
    tulisan[12] = "║     ║   ║               ║   ║     ║";
    tulisan[13] = "╠═════╝   ╠════   ║   ════╣   ╚═════╣";
    tulisan[14] = "║         ║       ║       ║         ║";
    tulisan[15] = "║   ═══   ║   ════╩════   ║   ═══   ║";
    tulisan[16] = "║                                   ║";
    tulisan[17] = "║   ═══   ═════   ║   ═════   ═══   ║";
    tulisan[18] = "║                 ║                 ║";
    tulisan[19] = "╚═════════════════╩═════════════════╝";
*/
    setlocale(LC_ALL, "");
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    // supaya dapat dideteksi penekanan tombol khusus seperti
    // F1 .. F10, panah kanan, panah kiri dst ...
    keypad(stdscr,TRUE);

    int jumlahBaris, jumlahKolom;
    getmaxyx(stdscr, jumlahBaris, jumlahKolom);



    if (jumlahBaris < TINGGI + 2 || jumlahKolom < LEBAR * 2 + 2) {
        endwin();
        printf("Terminal terlalu kecil. Minimal %d kolom x %d baris.\n", LEBAR * 2 + 2,
               TINGGI + 2);
        return 1;
    }

    bool berwarna = has_colors();
    if (berwarna) {
        start_color();
        init_pair(PASANGAN_DINDING, COLOR_BLUE, COLOR_BLACK);
        init_pair(PASANGAN_PINTU, COLOR_MAGENTA, COLOR_BLACK);
    }

    int batasAtas = (jumlahBaris - TINGGI) / 2;
    int batasKiri = (jumlahKolom - LEBAR * 2) / 2;

    for (int baris = 0; baris < TINGGI; baris++) {
        for (int kolom = 0; kolom < LEBAR; kolom++) {
            char sel = LABIRIN[baris][kolom];

            // tempat menyisipkan true false tujuan
            if (sel != '#' && sel != '-')
               {
                  boleh[baris] [kolom] = true;
               }
            else
            {
                boleh[baris] [kolom] = false;
            };


            if (sel != '#' && sel != '-') continue;

            int warna = (sel == '-') ? PASANGAN_PINTU : PASANGAN_DINDING;
            int layarBaris = batasAtas + baris;
            int layarKolom = batasKiri + kolom * 2;

            if (berwarna) attron(COLOR_PAIR(warna) | A_BOLD);
            if (sel == '-') {
                mvaddstr(layarBaris, layarKolom, "──");
            } else {
                int topeng = (tersambung(baris, kolom, -1, 0) ? 1 : 0) |
                             (tersambung(baris, kolom, 0, 1) ? 2 : 0) |
                             (tersambung(baris, kolom, 1, 0) ? 4 : 0) |
                             (tersambung(baris, kolom, 0, -1) ? 8 : 0);
                mvaddstr(layarBaris, layarKolom, KARAKTER_GARIS[topeng]);
                // Kolom kedua sel: lanjutkan garis horizontal ke kanan jika tersambung
                if (topeng & 2) mvaddstr(layarBaris, layarKolom + 1, "═");
            }
            if (berwarna) attroff(COLOR_PAIR(warna) | A_BOLD);
        }
    }

    /*
     * posisi yang pas
     Jumlah baris :  35
     Jumlah kolom : 124
     Tinggi lab   :  19
     Lebar lab    :  19
     Baris awal   :  17
     Kolom awal   :  59
     *
     * */

    // hapus tampilan labirin yang sudah dibuat sebelumnya
    clear();

    for (baris=0;baris<=19;baris++)
    {
        //mvprintw(7+baris,30,"%s",tulisan[baris].c_str());
        mvaddwstr(baris, 30, tulisan[baris].c_str());
        //tulisan_sementara = tulisan[baris][2];
        //tulisan_sementara = tulisan_sementara[1];
        for(kolom=0;kolom<=36;kolom++)
          {
             if (kolom==0)
                 {
                     ///mvprintw(7+baris,70,"%s",tulisan_sementara.c_str());
                     //mvprintw(7+baris,70,"%s",tulisan_sementara);
                     //mvaddwstr(7+baris, 70, tulisan_sementara);
                     //wchar_t pertama[2] = { tulisan[baris][0], L'\0' };   // karakter + penutup
                     //mvaddwstr(7+baris, 70, pertama);
                     if (tulisan[baris][kolom] == L' ')
                     {
                        //mvprintw(7+baris,70,"t");
                     }
                 }
                 if (tulisan[baris][kolom] == L' ')
                  {
                     boleh[baris][kolom] = true;
                  }
                  else
                  {
                      boleh[baris][kolom] = false;
                  }
                  //mvprintw(baris, 80+kolom,"%1d",boleh[baris][kolom]);
          }
        //mvaddwstr(7+baris, 30+kolom, tulisan[baris][kolom]);
    }
    barisAwal = 10;
    kolomAwal = 46;
    /*
    mvprintw(14,5,"%s %3d", "Batas atas   : ",batasAtas);
    mvprintw(15,5,"%s %3d", "Batas kiri   : ",batasKiri);
    mvprintw(16,5,"%s %3d", "Jumlah baris : ",jumlahBaris);
    mvprintw(17,5,"%s %3d", "Jumlah kolom : ",jumlahKolom);
    mvprintw(18,5,"%s %3d", "Tinggi lab   : ",TINGGI);
    mvprintw(19,5,"%s %3d", "Lebar lab    : ",LEBAR);
    mvprintw(20,5,"%s %3d", "Baris awal   : ",barisAwal);
    mvprintw(21,5,"%s %3d", "Kolom awal   : ",kolomAwal);
    */
    baris = barisAwal;
    kolom = kolomAwal;

    barisArray = baris;
    kolomArray = kolom-30;

    bariscek = 13;
    kolomcek = 28;

    mvprintw(barisAwal,kolomAwal,wajah);

    cout << boolalpha;
    // membuat looping selama tidak menekan tombol ESC
    while (tombol != KEY_ESC)
    {

        //mvprintw(22,5,"%s %d", "Baris        : ",baris);
        //mvprintw(23,5,"%s %d", "Kolom        : ",kolom);


        kolomkiri = kolomArray-1;
        kolomkanan = kolomArray+1;

        mvprintw(24,5,"%s %d", "Boleh Kiri x  : ",boleh[barisArray][kolomkiri]);

        //kolomkanan = kolomArray+1;
        mvprintw(25,5,"%s %d", "Boleh Kanan y : ",boleh[barisArray][kolomkanan]);

        kolomif = kolomArray-1;
        //            kolomnya = kolomArray-1;
        //            mvprintw(7, 5,"%s %3d", "baris cek    : ",boleh[1][2]);
        /*
         *            mvprintw(8,5,"%s %3d", "cek    : ",boleh[bariscek][kolomcek]);
         *            mvprintw(9, 5,"%s %3d", "Boleh[1][2]    : ",boleh[1][2]);
         *            mvprintw(10,5,"%s %3d", "Boleh[1][1]    : ",boleh[1][1]);
         *            mvprintw(11,5,"%s %3d", "Boleh[0][0]    : ",boleh[0][0]);
         */
        kolomkanan = kolomArray+2;
        /*
        mvprintw(7,5,"%s %3d %3d",  "Boleh kanan   : ",boleh[barisArray][kolomkanan],kolomkanan);
        mvprintw(8,5,"%s %3d",  "Boleh saat ini: ",boleh[barisArray][kolomArray]);
        mvprintw(9,5,"%s %3d %3d", "Boleh kiri    : ",boleh[barisArray][kolomif], kolomif);
        //            mvprintw(9,5,"%s %3d",  "Boleh kiri    : ",kolomArray-1);
        mvprintw(10,5,"%s %3d", "Baris array   : ",barisArray);
        mvprintw(11,5,"%s %3d", "Kolom array   : ",kolomArray);
        */
        //mvprintw(12,5,"%s %3d", "Baris layar   : ",baris);
        //mvprintw(13,5,"%s %3d", "Kolom layar   : ",kolom);
        if ((tombol = getch()) == ERR) {
            /* user hasn't responded
             *               ...
             */
        }
        else
            /* user has pressed a key ch
             *               ...
             */
            if (tombol == KEY_ENTER)
            {
            }
            //else if ( (tombol == KEY_LEFT) )
                 else if ( (tombol == KEY_LEFT) and (boleh[barisArray] [kolomArray-1]==true) and
                           (boleh[barisArray] [kolomArray-2]==true)  )
                 {
                 // bergerak ke kiri, jadi kolom berkurang
                 kolom = kolom - 1;
                 kolomArray = kolomArray - 1;
                 // jika sudah mentok ke kiri, kolom tetap 1
                 if (kolom<=1) kolom=1;
                 mvprintw (baris,kolom,wajah);
                     if (boleh[barisArray] [kolomArray+1]==false)
                     {
                       mvprintw (baris,kolom+1," ");
                       //  clear();
                     }
                 }
//            else if(tombol == KEY_RIGHT)
else if ( (tombol == KEY_RIGHT) and (boleh[barisArray] [kolomArray+2]==true)  )
{
                // bergerak ke kiri, jadi kolom berkurang
                kolom = kolom + 1;
                kolomArray = kolomArray + 1;

                // jika sudah mentok ke kiri, kolom tetap 1
                if (kolom>=75) kolom=75;
                mvprintw (baris,kolom,wajah);
                mvprintw (baris,kolom-1," ");
            }
            else if ( (tombol == KEY_UP) and (boleh[barisArray-1][kolomArray]) )
            {
                // bergerak ke kiri, jadi kolom berkurang
                baris = baris - 1;
                barisArray = barisArray - 1;

                // jika sudah mentok ke kiri, kolom tetap 1
                if (baris<=1) baris=1;
                mvprintw (baris,kolom,wajah);
                mvprintw (baris+1,kolom," ");
            }
            else if ( (tombol == KEY_DOWN) and (boleh[barisArray+1][kolomArray]==true) )
            {
                // bergerak ke kiri, jadi kolom berkurang
                baris = baris + 1;
                barisArray = barisArray + 1;

                // jika sudah mentok ke kiri, kolom tetap 1
                if (baris<=1) baris=1;
                mvprintw (baris,kolom,wajah);
                mvprintw (baris-1,kolom," ");
            }

    }

    //mvprintw(10,30,"😀");

    refresh();
    getch();
    endwin();
    return 0;
}
