#include "Tetris.hpp"
#include <SDL3/SDL_main.h>


// ---Basisfunktion main---
int main(void){

    // ---Spielstatus---
    int playing = 1;

    // ---FPS Limit 0 = Unlimitiert---
    int fpslimit = 0;

    // ---Fenstergröße 0, 0 ist full screen standard ist 800, 800 ---
    Vector2 windowSize{800, 800};

    // ---Zufallsgenerator wird initialisiert---
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    // ---Spielfeld wird initialisiert fenstergröße wird mitgegeben---
    Field field = initFild(windowSize);

    // --- Zeit Zähler wird initialisiert---
    Uint64 previousTime = SDL_GetTicksNS();

    // ---SDL Management wird initialisiert---
    SDL_Management sdl_management{};

    // ---Programm wird initialisiert und fenster gebaut größe und fps werden an engine weitergegeben---
    initProgram(&sdl_management, &windowSize, fpslimit);

    // ---Tasteneingabe wird aktiviert---
    enableInput();

    // ---Tasteneingabe wird deaktiviert wenn das Programm beendet wird---
    atexit(disableInput);

    // ---Spielschleife---
    while(playing){

        // ---Zeit wird gemessen---
        Uint64 now = SDL_GetTicksNS();


        // ---Update wird aufgerufen und Spielstatus wird zurückgegeben---
        playing = Update(&field, &sdl_management);
        previousTime = now;
    }

    // ---Programm wird beendet---
    terminateprogram(&sdl_management);
    return 0;
}

// ---Update funktion läuft ein mal pro frame---
int Update(Field *p_field, SDL_Management *p_sdl_management){

    // ---Der fallende Block wird aktualisiert---
    updateFallingBlock(p_field);

    updateFps(p_field, &p_sdl_management->fps);

    // ---Das Spielfeld wird gerendert und fehler zurügegeben---
    return renderField(p_field, p_sdl_management);
}

void enableInput(void) {
    tcgetattr(STDIN_FILENO, &original);

    struct termios raw = original;

    raw.c_lflag &= ~(ICANON | ECHO);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 0;

    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
}

void disableInput(void) {
    tcsetattr(STDIN_FILENO, TCSANOW, &original);
}

// ---Gibt Tasteneingabe zurück---
int getinput(void) {
    char key;

    if (isKeyDown(SDL_SCANCODE_W)){
        return 2;
    }
    else if (isKeyDown(SDL_SCANCODE_S)){
        return 3;
    }
    else if (isKeyDown(SDL_SCANCODE_A)){
        return -1;
    }
    else if (isKeyDown(SDL_SCANCODE_D)){
        return 1;
    }
    return 0;
}

// ---fps darstellung wird aktuallisiert---
void updateFps(Field *p_field, int *fps)
{
    p_field->counterFPS = Sentence{};
    p_field->counterFPS.sentence = "FPS: " + std::to_string(*fps);
    p_field->counterFPS.charHeight = p_field->squarelen;
    p_field->counterFPS.cords = Vector2{p_field->form.form.X - 200, p_field->form.form.Y - 100};
}
    

void updateFallingBlock(Field *p_field){
    if (SDL_GetTicksNS() - p_field->prevfallcounter >= 1000000000 * 2 / p_field->fallspeed){ // fallspeed bestimmt wie häufig der Block in 2 sekunden fällt
        p_field->fallingBlock.cords.Y -= p_field->playingField.grid.height;
        p_field->prevfallcounter = SDL_GetTicksNS();
    }
    int input = getinput();
    int xcord = 0;
    int ycord = 0;
    if (input == 1 || -1){
         xcord = input;
    }
    else if (input == 2 || 3){
        ycord = input;
    }
    Vector2 wantMoveTo = Vector2 {p_field->fallingBlock.cords.X + xcord * p_field->squarelen, p_field->fallingBlock.cords.Y};
    if (!canMoveTo(p_field, wantMoveTo)){
        placeBlock(p_field);
        p_field->fallingBlock = generateBlock(&p_field->library, p_field->playingField.square.form.X / 2 - 10, 0);
    }
}

bool canMoveTo(Field *p_field, Vector2 wantMoveTo){

    for (int x = 0; x < p_field->fallingBlock.blockform.width; x++){
        for (int y = 0; y < p_field->fallingBlock.blockform.height; y++){
            if (p_field->fallingBlock.blockform.cells[y][x] == 1){
                if (wantMoveTo.X <= x * p_field->squarelen || wantMoveTo.X + p_field->squarelen >= p_field->playingField.square.form.X - p_field->squarelen ||
                    wantMoveTo.Y <= y * p_field->squarelen || wantMoveTo.Y + p_field->squarelen >= p_field->playingField.square.form.Y - p_field->squarelen){
                    return false;
                }
            }
        }
    }
    return false;
}

int placeBlock(Field *p_field){
    return 1;
}

// ------initialisiert das Spielfeld---
Field initFild(Vector2 windowSize){
    Field field{};
    field.form.cords = Vector2{0, 0};
    //field.squarelen = 20;
    int devider = 40; // Anzahl der Quadrate in der Breite
    int squareSize = windowSize.X / devider; // Berechnung der Quadratgröße basierend auf der Fensterbreite
    field.squarelen = squareSize; // Setzen der Quadratgröße im Spielfeld

    if (windowSize.X == 0 || windowSize.Y == 0){
        field.form.form = Vector2{800, 800};
    }
    else{
        field.form.form = windowSize;
    }
    field.playingField.square.cords = Vector2{(double)squareSize, (double)squareSize};
    field.playingField.square.form = Vector2{(windowSize.X / 2 - squareSize * 2), (windowSize.Y - squareSize * 2)};
    field.playingField.square.color = Color{0.2f, 0.2f, 0.2f, 1.0f};

    field.playingField.grid = Grid{devider / 2 - 2, devider - 2}; // Setzen der Gridgröße basierend auf der Anzahl der Quadrate
    

    field.SideBoard.square.cords = Vector2{(windowSize.X / 2 + squareSize), (double)squareSize};
    field.SideBoard.square.form = Vector2{(windowSize.X / 2 - squareSize * 2), (windowSize.Y - squareSize * 2)};
    field.SideBoard.square.color = Color{0.2f, 0.2f, 0.2f, 1.0f};
    field.score = Sentence{};
    field.score.sentence = "Score: 0";
    field.score.cords = Vector2{field.form.form.X - squareSize * 10, field.form.form.Y - squareSize * 2};
    field.score.charHeight = field.squarelen;
    field.counterFPS.cords = Vector2{field.form.form.X - squareSize * 10, field.form.form.Y - squareSize * 4};
    field.counterFPS.charHeight = field.squarelen;
    for (int i = 0; i < 3; i++){
        field.NextBlocks[i] = generateBlock(&field.library, field.playingField.square.form.X / 2 - 10, field.playingField.square.form.Y - 50 - i * 50);
    }
    field.prevfallcounter = SDL_GetTicksNS(); 
    field.fallspeed = 1;   
    field.fallingBlock = generateBlock(&field.library, field.playingField.square.form.X / 2 - 10, windowSize.Y - 50);

    return field;
}

// ---Generiert Blöcke---
Block generateBlock(BlockLibrary *library, int x, int y){
    Block block{};
    block = library->blocks[rand() % std::size(library->blocks)];
    block.cords = Vector2{static_cast<double>(x), static_cast<double>(y)};
    return block;
}

// ---zeichnet das Feld---
int renderField(Field *p_field, SDL_Management * p_sdl_management){
    auto& renderer = p_sdl_management->renderer;
    renderer.submit(p_field->form);
    renderer.submit(p_field->playingField.square);
    renderer.submit(p_field->SideBoard.square);
    renderer.submit(p_field->score);
    renderer.submit(p_field->counterFPS);
    

    for (const Block& block : p_field->NextBlocks) {
        const Grid& grid = block.blockform;
        block.drawBlock(p_sdl_management->window, p_field->squarelen, p_field->SideBoard.square.cords, &renderer);        
    }

    //p_field->playingField.grid.DrawGrid(p_sdl_management->window, p_field->squarelen, p_field->playingField.square.cords, &renderer);
    p_field->fallingBlock.drawBlock(p_sdl_management->window, p_field->squarelen, p_field->SideBoard.square.cords, &renderer);
    renderer.flush();
    return updateWindow(p_sdl_management);
}
