#include "Engine.hpp"
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>
#include <iterator>
#include <ctime>


class Grid {
public:

    // Breite und Höhe des Grids
    int width;
    int height;

    // Position des Grids
    Vector2 cords;
    
    // 2D-Vektor, der die Zellen des Grids darstellt
    std::vector<std::vector<char>> cells;

    Grid() : width(0), height(0), cords({0, 0}) {}

    Grid(int w, int h) {
        width = w;
        height = h;
        cells.resize(height, std::vector<char>(width, 0));
        cords = Vector2{};
    }
};

class Block {
    public:

        // Form des Blocks
        Grid blockform;

        // Position des Blocks
        Vector2 cords;
        Block(){
            blockform = Grid{};
            cords = Vector2{};
        }
        Block(Grid tempgrid, Vector2 tempcords){
            blockform = tempgrid;
            cords = tempcords;
        }
};

class BlockLibrary {
    public:

        // Anzahl der Blöcke in der Bibliothek
        Block blocks[2]{};

        BlockLibrary(){

            // I-Block
            Grid iForm(4, 1);
            iForm.cells = {
                {1, 1, 1, 1}
            };
            
            // T-Block
            Grid tForm(3, 2);
            tForm.cells = {
                {0, 1, 0},
                {1, 1, 1}
            };

            blocks[0] = Block{iForm, {0, 0}};
            blocks[1] = Block{tForm, {0, 0}};
        }
};

class Board {
    public:

        // Form des Boards
        Square square;

        // Grid des Boards
        Grid grid;

        Board(){
            square = Square{};
            grid = Grid{};
        }
};

class Field {
    public:

        // Form des Spielfeldes
        Square form;

        // Spielfeld und Sideboard
        Board playingField;
        Board SideBoard;

        // Bibliothek der Blöcke
        BlockLibrary library{};

        // Fallender Block mit Position und Form
        Block fallingBlock;

        // Nächsten x Blöcke
        Block NextBlocks[3]{};


        int squarelen;

        // Score Text
        Sentence score;
        
        // Punktezahl des Spielers
        int points = 0;

        // FPS Counter Text
        Sentence counterFPS;

        // FPS Counter
        int fpscount = 0;

        // Delta Zeit Counter
        double deltaCounter;

        // Fallgeschwindigkeit des fallenden Blocks
        double fallspeed;

        // Spielstatus: 0 = laufend, 1 = Game Over
        int gameover;

        Field(){

            // Form des Spielfeldes wird initialisiert
            form = Square{};

            // Score wird initialisiert
            score = Sentence{};

            // FPS Counter wird initialisiert
            counterFPS = Sentence{};

            // Spielfelder werden initialisiert
            playingField = Board{};

            // Sideboard wird initialisiert
            SideBoard = Board{};
            deltaCounter = 0.0;
            points = 0;
            fallspeed = 0.0;
            gameover = 0;
        }
};

struct termios original;

Field initFild(Vector2 windowSize);
int Update(Field *p_field, SDL_Management *p_sdl_management);
void updateFps(Field *p_field, double deltaTime);
int renderField(Field *p_field, SDL_Management * p_sdl_management);
Block generateBlock(BlockLibrary *library, int x, int y);
void updateFallingBlock(Field*, double deltaTime);
bool canMoveTo(Field*, Vector2 target);
int placeBlock(Field*);

void enableInput(void);
void disableInput(void);
int getinput(void);
