#include <iostream>
#include <vector>
#include <thread>
#include <chrono>

#ifdef _WIN32
#include <conio.h> 
#include <windows.h>
#else
// Linux/macOS için bu kısımlar değiştirilmelidir!
void gotoxy(int x, int y) { std::cout << "\033[" << y << ";" << x << "H"; }
#endif

#ifdef _WIN32
void gotoxy(int x, int y) {
    COORD coord = {(short)x, (short)y};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}
#endif

using namespace std;

const int GENISLIK = 40;
const int YUKSEKLIK = 20;

int g_oyuncuX = GENISLIK / 2;
int g_oyuncuY = YUKSEKLIK - 2;

int g_mermiX = -1;
int g_mermiY = -1;

int g_dusmanX = 5;
int g_dusmanY = 1;

void cizim_yap(const vector<string>& ekran) {
    gotoxy(1, 1);
    
    for (const string& satir : ekran) {
        cout << satir << endl;
    }
}

void girdi_kontrol() {
    if (_kbhit()) { 
        char tus = _getch(); 
        
        switch (tus) {
            case 'a': 
            case 'A':
                if (g_oyuncuX > 1) g_oyuncuX--;
                break;
            case 'd': 
            case 'D':
                if (g_oyuncuX < GENISLIK - 2) g_oyuncuX++;
                break;
            case ' ': 
                if (g_mermiY == -1) { 
                    g_mermiX = g_oyuncuX;
                    g_mermiY = g_oyuncuY - 1;
                }
                break;
            case 27: 
                exit(0);
        }
    }
}

void mantik_guncelle() {
    if (g_mermiY > 0) {
        g_mermiY--;
    } else if (g_mermiY == 0) {
        g_mermiY = -1;
        g_mermiX = -1;
    }

    static int dusman_sayac = 0;
    if (dusman_sayac++ % 10 == 0) { 
        g_dusmanY++;
    }
    
    if (g_mermiY == g_dusmanY && g_mermiX == g_dusmanX) {

        g_dusmanX = rand() % (GENISLIK - 2) + 1; 
        g_dusmanY = 1;
        g_mermiY = -1; 
    }
}

int main() {
    srand(time(0)); 
    system("cls"); 
    
    while (true) {
        vector<string> ekran(YUKSEKLIK, string(GENISLIK, ' '));
        
        ekran[0] = string(GENISLIK, '#');
        for (int i = 1; i < YUKSEKLIK - 1; ++i) {
            ekran[i][0] = '#';
            ekran[i][GENISLIK - 1] = '#';
        }
        ekran[YUKSEKLIK - 1] = string(GENISLIK, '#');
    
        ekran[g_oyuncuY][g_oyuncuX] = '^'; 
        
        if (g_mermiY != -1) {
            ekran[g_mermiY][g_mermiX] = '|'; 
        }
        
        ekran[g_dusmanY][g_dusmanX] = 'M'; 

        cizim_yap(ekran);
        
        girdi_kontrol();
        mantik_guncelle();
        this_thread::sleep_for(chrono::milliseconds(50));
    }
    
    return 0;
}
