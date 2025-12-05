#include <ncurses.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// ==========================================================
// Constants
// ==========================================================

#define Delay 60000
#define Stars_Quantity 20
#define Hunters_Quantity 20
#define Swallow_Lp 3
#define Star_Spawn_Rate 2
#define Hunter_Spawn_Rate 2
#define Window_Width 80
#define Window_Height 50

// =====================================================
// Actors Structures - Swallow, Hunter, Star Structures
// =====================================================

typedef struct {
    float position_x, position_y;
    float move_x, move_y; 
    int total_points;
    int life_points;
} Swallow;

typedef struct {
    float position_x, position_y;
    float move_y; 
    bool is_visible;
} Star;

typedef struct {
    float position_x, position_y;
    float move_x, move_y; 
    int width, height;
    int life_points;
    bool is_visible;
} Hunter;


// =====================================================
//                Swallow Functionality
// =====================================================

void SwallowSpawn(Swallow *Swallow){
    Swallow -> position_x = 10;
    Swallow -> position_y = 10;
    Swallow -> move_x = 0.1;
    Swallow -> move_y = 0.1;
    Swallow -> life_points = Swallow_Lp;
}

// =====================================================
//               Mixed Actors Functionality
// =====================================================

void PoinReached(Star *Star, Swallow *Swallow){
    if(((int)Star->position_x == (int)Swallow->position_x) && ((int)Star->position_y == (int)Swallow->position_y)){
        Swallow->total_points +=1;
        Star->is_visible=false;
    }
}

// =====================================================
//                Star Functionality
// =====================================================


void StarClear(Star *Stars){
    for (int i = 0; i < Stars_Quantity; i++){
        Stars[i].is_visible = false;
    }
}


bool StarOutOfWindow(Star *Star, int Window_height){
    if(Star->position_y >= Window_height) return true;
    return false;
}
void MechanicsOfStars(Star *Stars, Swallow *Player, int Window_height){
    for(int i = 0; i < Stars_Quantity; i++){
        if(Stars[i].is_visible == true){
            Stars[i].move_y = rand() % 2 + 0.1; // wykombinowac lepszy sposob na predkosc
            Stars[i].position_y += Stars[i].move_y; 
            PoinReached(&Stars[i], Player);
            mvaddch((int)Stars[i].position_y, (int)Stars[i].position_x, '*' | A_BOLD);
            if(StarOutOfWindow(&Stars[i], Window_height)) Stars[i].is_visible = false;
        }
        else{
            if((rand() % 100) < Star_Spawn_Rate){
                Stars[i].is_visible = true;
                Stars[i].position_y = 1;
                Stars[i].position_x = rand() % Window_Width;
            }

        }
    }
}


// =====================================================
//                Hunter Functionality
// =====================================================


void ClearHunter(Hunter *Hunters){
    for (int i = 0; i < Hunters_Quantity; i++){
        Hunters[i].is_visible = false;
        Hunters[i].life_points = false;
    }
}

bool HunyerOutOfWindow(Hunter *Hunter, int Window_height, int Window_width){
    if(Hunter->position_y >= Window_height || Hunter->position_y < 0 || Hunter->position_x < 0 || Hunter->position_x >= Window_width) return true;
    return false;
}

void MechanicOfHunter(Hunter *Hunters, Swallow *Player, int Window_height, int Window_width){
    for (int i = 0; i < Hunters_Quantity; i++){
            if(Hunters[i].is_visible == true){
                Hunters[i].position_x += Hunters[i].move_x;
                Hunters[i].position_y += Hunters[i].move_y;
                mvaddch((int)Hunters[i].position_y, (int)Hunters[i].position_x, 'A' | A_BOLD);
                if(HunyerOutOfWindow(&Hunters[i],Window_height,Window_width))Hunters[i].is_visible = false;
            }
            else{
                if((rand() % 100) < Hunter_Spawn_Rate){
                Hunters[i].is_visible = true;
                Hunters[i].position_y = 1;
                Hunters[i].position_x = rand() % Window_Width;
                int Difference_x = Hunters[i].position_x - Player->position_x;
                int Difference_y = Hunters[i].position_y - Player->position_y;
                if(Difference_x > 0) Hunters[i].move_x = 1;
                else if (Difference_x < 0) Hunters[i].move_x = -1;
                else Hunters[i].move_x = 0;

                if(Difference_y > 0) Hunters[i].move_y = 1;
                else if(Difference_y < 0) Hunters[i].move_y = -1;
                else Hunters[i].move_y = 0;
            }
            }

    }
}




// =====================================================
//               Game Functionality
// =====================================================




void StartGame(Swallow *Player, Star *Stars, Hunter *Hunters){
    bool Is_game = true;
    int Acceleration = 1;
    while (Is_game)
    {
        int Keyboard_ch = getch();
        if (Keyboard_ch != ERR){
            switch (Keyboard_ch)
            {
            case 'q':
                Is_game = false;
                break;
            case 'w':
                Player->move_y = -1 * Acceleration;
                Player->move_x = 0;
                break;
            case 's':
                Player->move_y = 1 * Acceleration;
                Player->move_x = 0;
                break;
            case 'a':
                Player->move_x = -1 * Acceleration;
                Player->move_y = 0;
                break;
            case 'd':
                Player->move_x = 1 * Acceleration;
                Player->move_y = 0;
                break;
            case 'p':
                Acceleration = (Acceleration + 1)%5;
                break;
            case 'o':
                Acceleration = (Acceleration - 1)%5;
                break;
                
            default:
                break;
            }
        }

        Player->position_x += Player->move_x;
        Player->position_y += Player->move_y;

        int max_y, max_x;
        getmaxyx(stdscr, max_y, max_x);
        
        if(Player->position_x >= max_x-1) {
             Player->position_x = max_x-2;
             Player->move_x = -Player->move_x;
        }
        if(Player->position_x <= 0) {
             Player->position_x = 1;
             Player->move_x = -Player->move_x;
        }
        if(Player->position_y >= max_y-1) {
             Player->position_y = max_y-2;
             Player->move_y = -Player->move_y;
        }
        if(Player->position_y <= 0) {
             Player->position_y = 1;
             Player->move_y = -Player->move_y;
        }
        printf("Liczba punktow: %i", Player->total_points);
        clear();
        mvaddch((int)Player->position_y, (int)Player->position_x, 'V' | A_BOLD);
        MechanicsOfStars(Stars, Player, max_y);
        MechanicOfHunter(Hunters,Player,max_x,max_y);
        refresh();
        usleep(Delay);
    }
    endwin();
    
}

// =====================================================
//                        Main
// =====================================================


int main(){
    srand(time(NULL));

    Hunter Hunters[Hunters_Quantity];
    Star Stars[Stars_Quantity];
    Swallow Player;

    SwallowSpawn(&Player);
    StarClear(Stars);
    ClearHunter(Hunters);

    initscr();
    noecho();
    curs_set(0);
    nodelay(stdscr, true);
    StartGame(&Player, Stars, Hunters);
    
    return 0;
}