#include <ncurses.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define Opoznienie 30000
#define Ilosc_gwiazd 20
#define Ilosc_mysliwych 5
#define Zycie_jaskolki 3
#define Szansa_na_gwiazde 2
#define Szerokosc_ekranu 80
#define Wysokosc_ekranu 50

typedef struct {
    float pozycja_x, pozycja_y;
    float przemieszczenie_x, przemieszczenie_y; 
    int aktualne_pukty;
    int aktualne_zycie;
} Jaskolka;

typedef struct {
    float pozycja_x, pozycja_y;
    float przemieszczenie_y; 
    bool czy_widoczna;
} Gwiazda;

typedef struct {
    float pozycja_x, pozycja_y;
    float przemieszczenie_x, przemieszczenie_y; 
    int szerokosc, wysokosc;
    int aktualne_zycie;
    bool czy_widoczny;
} Mysliwy;

void PojawienieJaskolki(Jaskolka *jaskolka){
    jaskolka -> pozycja_x = 10;
    jaskolka -> pozycja_y = 10;
    jaskolka -> przemieszczenie_x = 0.1;
    jaskolka -> przemieszczenie_y = 0.1;
    jaskolka -> aktualne_zycie = Zycie_jaskolki;
}

//Segment poswiecony gwiazdom
void CzyszczenieGwiazd(Gwiazda *gwiazdy){
    for (int i = 0; i < Ilosc_gwiazd; i++){
        gwiazdy[i].czy_widoczna = false;
    }
}
void CzyZebranoPunkt(Gwiazda *gwiazda, Jaskolka *jaskolka){
    if(((int)gwiazda->pozycja_x == (int)jaskolka->pozycja_x) && ((int)gwiazda->pozycja_y == (int)jaskolka->pozycja_y)){
        jaskolka->aktualne_pukty +=1;
        gwiazda->czy_widoczna=false;
    }
}
bool CzyPozaEkranem(Gwiazda *gwiazda, int wysokosc_ekranu){
    if(gwiazda->pozycja_y >= wysokosc_ekranu) return true;
    return false;
}
void MechanikaGwiazd(Gwiazda *gwiazdy, Jaskolka *jaskola, int wysokosc_ekranu){
    for(int i = 0; i < Ilosc_gwiazd; i++){
        if(gwiazdy[i].czy_widoczna == true){
            gwiazdy[i].przemieszczenie_y = 0.3;
            gwiazdy[i].pozycja_y += gwiazdy[i].przemieszczenie_y; 
            CzyZebranoPunkt(&gwiazdy[i], jaskola);
            mvaddch((int)gwiazdy[i].pozycja_y, (int)gwiazdy[i].pozycja_x, '*' | A_BOLD);
            if(CzyPozaEkranem(&gwiazdy[i], wysokosc_ekranu)) gwiazdy[i].czy_widoczna = false;
        }
        else{
            if((rand() % 100) < Szansa_na_gwiazde){
                gwiazdy[i].czy_widoczna = true;
                gwiazdy[i].pozycja_y = 1;
                gwiazdy[i].pozycja_x = rand() % Szerokosc_ekranu;
            }

        }
    }
}
void CzyszczenieMysliwych(Mysliwy *mysliwi){
    for (int i = 0; i < Ilosc_mysliwych; i++){
        mysliwi[i].czy_widoczny = false;
        mysliwi[i].aktualne_zycie = false;
    }
}


int main(){
    srand(time(NULL));

    Mysliwy Mysliwi[Ilosc_mysliwych];
    Gwiazda Gwiazdy[Ilosc_gwiazd];
    Jaskolka gracz;

    PojawienieJaskolki(&gracz);
    CzyszczenieGwiazd(Gwiazdy);
    CzyszczenieMysliwych(Mysliwi);

    initscr();
    noecho();
    curs_set(0);
    nodelay(stdscr, true);

    bool czy_gramy = true;
    int przyspieszenie = 1;
    while (czy_gramy)
    {
        int znak = getch();
        if (znak != ERR){
            switch (znak)
            {
            case 'q':
                czy_gramy = false;
                break;
            case 'w':
                gracz.przemieszczenie_y = -1 * przyspieszenie;
                gracz.przemieszczenie_x = 0;
                break;
            case 's':
                gracz.przemieszczenie_y = 1 * przyspieszenie;
                gracz.przemieszczenie_x = 0;
                break;
            case 'a':
                gracz.przemieszczenie_x = -1 * przyspieszenie;
                gracz.przemieszczenie_y = 0;
                break;
            case 'd':
                gracz.przemieszczenie_x = 1 * przyspieszenie;
                gracz.przemieszczenie_y = 0;
                break;
            case 'p':
                przyspieszenie = (przyspieszenie + 1)%5;
                break;
            case 'o':
                przyspieszenie = (przyspieszenie - 1)%5;
                break;
                
            default:
                break;
            }
        }

        gracz.pozycja_x += gracz.przemieszczenie_x;
        gracz.pozycja_y += gracz.przemieszczenie_y;

        int max_y, max_x;
        getmaxyx(stdscr, max_y, max_x);
        
        if(gracz.pozycja_x >= max_x-1) {
             gracz.pozycja_x = max_x-2;
             gracz.przemieszczenie_x = -gracz.przemieszczenie_x;
        }
        if(gracz.pozycja_x <= 0) {
             gracz.pozycja_x = 1;
             gracz.przemieszczenie_x = -gracz.przemieszczenie_x;
        }
        if(gracz.pozycja_y >= max_y-1) {
             gracz.pozycja_y = max_y-2;
             gracz.przemieszczenie_y = -gracz.przemieszczenie_y;
        }
        if(gracz.pozycja_y <= 0) {
             gracz.pozycja_y = 1;
             gracz.przemieszczenie_y = -gracz.przemieszczenie_y;
        }
        printf("Liczba punktow: %i", gracz.aktualne_pukty);
        clear();
        mvaddch((int)gracz.pozycja_y, (int)gracz.pozycja_x, 'V' | A_BOLD);
        MechanikaGwiazd(Gwiazdy, &gracz, max_y);
        refresh();
        usleep(Opoznienie);
    }
    endwin();
    return 0;
}