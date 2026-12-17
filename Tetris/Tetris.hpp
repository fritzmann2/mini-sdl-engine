#include "Engine.hpp"
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>
#include <iterator>
#include <ctime>

class Grid;
class Field;
class Block;
class BlockLibrary;
class Board;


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

    void DrawGrid(SDL_Window* window, double cellSize, Vector2 offset, Renderer *renderer) const {
        Square cell{offset, {cellSize * width, cellSize * height}};
        cell.color = {0.0f, 0.0f, 1.0f, 0.5f};
        renderer->submit(cell);
        for (int row = 0; row < height; ++row) {
            for (int col = 0; col < width; ++col) {
                if (cells[row][col] != 0) {
                    continue;
                }

                const Vector2 position{
                    cords.X + col * cellSize + offset.X,
                    cords.Y + (height - 1 - row) * cellSize + offset.Y
                };
                Vector2 borderPosition{position.X + cellSize * 0.1, position.Y + cellSize * 0.1};
                Square border{borderPosition, {cellSize*0.8, cellSize*0.8}};
                border.color = {0.5f, 0.5f, 0.5f, 0.5f};
                renderer->submit(border);
            }
        }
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

        void drawBlock(SDL_Window* window, double cellSize, Vector2 offset, Renderer *renderer) const{
            const Grid& grid = blockform;
            
            for (int row = 0; row < grid.height; ++row) {
                for (int col = 0; col < grid.width; ++col) {
                    if (grid.cells[row][col] != 1) {
                        continue;
                    }

                    const Vector2 position{
                        cords.X + col * cellSize + offset.X,
                        cords.Y + (grid.height - 1 - row ) * cellSize - offset.Y * 4
                    };

                    Square cell{position, {cellSize, cellSize}};
                    cell.color = {0.0f, 1.0f, 1.0f, 1.0f};
                    Vector2 borderPosition{position.X + cellSize * 0.1, position.Y + cellSize * 0.1};
                    Square border{borderPosition, {cellSize*0.8, cellSize*0.8}};
                    border.color = {0.5f, 0.5f, 0.5f, 1.0f};
                    renderer->submit(cell);
                    renderer->submit(border);
                }
            }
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

        int previnput = 0;

        // Score Text
        Sentence score;
        
        // Punktezahl des Spielers
        int points = 0;

        // Level
        int level = 1;

        // FPS Counter Text
        Sentence counterFPS;

        // Fallgeschwindigkeit des fallenden Blocks
        int fallspeed;

        // previous fallcounter
        Uint64 prevfallcounter;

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
            points = 0;
            fallspeed = 0.0;
            gameover = 0;
        }
};

struct termios original;

Field initFild(Vector2 windowSize);
int Update(Field *p_field, SDL_Management *p_sdl_management);
void updateFps(Field *p_field, int *fps);
int renderField(Field *p_field, SDL_Management * p_sdl_management);
Block generateBlock(BlockLibrary *library, int x, int y, int blockoffset);
void updateFallingBlock(Field* p_field);
void dropBlock(Field *p_field);
bool canMoveTo(Field*, Vector2 target);
int placeBlock(Field*);

void enableInput(void);
void disableInput(void);
int getinput(void);
