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
    updateFallingBlock(p_field, p_sdl_management->deltaTime);

    // ---FPS wird aktualisiert---
    updateFps(p_field, p_sdl_management->deltaTime);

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

void updateFps(Field *p_field, double deltaTime){
    p_field->fpscount++;
    if (p_field->deltaCounter >= 1.0) {
        p_field->deltaCounter = 0.0;
        p_field->counterFPS = Sentence{};
        p_field->counterFPS.sentence = "FPS: " + std::to_string(p_field->fpscount);
        p_field->counterFPS.charHeight = p_field->squarelen;
        p_field->counterFPS.cords = Vector2{p_field->form.form.X - 200, p_field->form.form.Y - 100};
        p_field->fpscount = 0;
    }
    else{
        p_field->deltaCounter += deltaTime;
    }

}

void updateFallingBlock(Field *p_field, double deltaTime){
    p_field->fallingBlock.cords.Y += p_field->fallspeed * deltaTime;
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
    field.squarelen = 20;


    if (windowSize.X == 0 || windowSize.Y == 0){
        field.form.form = Vector2{800, 800};
    }
    else{
        field.form.form = windowSize;
    }
    field.playingField.square.cords = Vector2{20, 20};
    field.playingField.square.form = Vector2{380, 760};
    field.playingField.square.color = Color{0.2f, 0.2f, 0.2f, 1.0f};
    field.SideBoard.square.cords = Vector2{420, 20};
    field.SideBoard.square.form = Vector2{360, 760};
    field.SideBoard.square.color = Color{0.2f, 0.2f, 0.2f, 1.0f};

    field.score = Sentence{};
    field.score.sentence = "Score: 0";
    field.score.cords = Vector2{field.form.form.X - 200, field.form.form.Y - 50};
    field.score.charHeight = field.squarelen;
    field.counterFPS.cords = Vector2{field.form.form.X - 200, field.form.form.Y - 100};
    field.counterFPS.charHeight = field.squarelen;
    field.deltaCounter = 0.0;
    for (int i = 0; i < 3; i++){
        field.NextBlocks[i] = generateBlock(&field.library, field.playingField.square.form.X / 2 - 10, field.playingField.square.form.Y - 50 - i * 50);
    }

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
    drawSquare(p_sdl_management->window, &p_field->form);
    drawSquare(p_sdl_management->window, &p_field->playingField.square);
    drawSquare(p_sdl_management->window, &p_field->SideBoard.square);
    drawString(p_sdl_management->window, &p_field->score);
    drawString(p_sdl_management->window, &p_field->counterFPS);

    double cellSize = p_field->squarelen;
    for (const Block& block : p_field->NextBlocks) {
        const Grid& grid = block.blockform;

        for (int row = 0; row < grid.height; ++row) {
            for (int col = 0; col < grid.width; ++col) {
                if (grid.cells[row][col] != 1) {
                    continue;
                }

                const Vector2 position{
                    block.cords.X + col * cellSize + p_field->SideBoard.square.cords.X,
                    block.cords.Y + (grid.height - 1 - row ) * cellSize - p_field->SideBoard.square.cords.Y * 4
                };

                Square cell{position, {cellSize, cellSize}};
                cell.color = {0.0f, 1.0f, 1.0f, 1.0f};
                Vector2 borderPosition{position.X + cellSize * 0.1, position.Y + cellSize * 0.1};
                Square border{borderPosition, {cellSize*0.8, cellSize*0.8}};
                border.color = {0.5f, 0.5f, 0.5f, 1.0f};
                drawSquare(p_sdl_management->window, &cell);
                drawSquare(p_sdl_management->window, &border);
            }
        }
    }
    return updateWindow(p_sdl_management);;
}
