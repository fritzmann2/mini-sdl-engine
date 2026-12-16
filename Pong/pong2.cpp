#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>
#include "Engine.hpp"
#include <SDL3/SDL_main.h>

class Ball {
    public:
        double speedX;
        double speedY;
        Circle form;
        Ball(){
            form = Circle{};
        }
};

class Paddle {
    public:
        Square square;
        int movespeed;

        Paddle(){
            square = Square{};
        }
        
        Paddle(Square tempsquare){
            square = tempsquare;
        }
};

class Field {
    public:
        Square form;
        Paddle paddle;
        Ball ball;
        Sentence score;
        int points = 0;
        Sentence counterFPS;
        double deltaCounter;

        Field(){
            form = Square{};
            paddle = Paddle{};
            ball = Ball{};
            score = Sentence{};
            counterFPS = Sentence{};
            deltaCounter = 0.0;
            points = 0;
        }
};


// Funktionsdefinitionen
struct termios original;
int handleCollision(Field *);
int renderField(Field *, SDL_Management *);
Field initFild(Vector2);
int Update(Field *, int, SDL_Management *, double);
int getinput();
void enableInput(void);
void disableInput(void);
void updateBallPosition(Ball *, double);
void updatePaddlePosition(Paddle*, const int, const int, double);
Sentence initSentance(SDL_Window *, std::string, int, Vector2, int);

// ---Basisfunktion main---
int main(void){
    printf("\033[2J");
    int playing = 1;
    int fpslimit = 0;
    Field field = initFild({800, 600});

    Uint64 previousTime = SDL_GetTicksNS();

    Vector2 windowSize{800, 600};    

    SDL_Management sdl_management{};
    if (initProgram(&sdl_management, &windowSize, fpslimit) != 0) 
    {
        return EXIT_FAILURE;
    }

    enableInput();
    atexit(disableInput);

    while(playing){
        Uint64 now = SDL_GetTicksNS();

        double deltaTime = static_cast<double>(now - previousTime) / 1'000'000'000.0;
        previousTime = now;

        int newY = getinput();
        playing = Update(&field, newY, &sdl_management, deltaTime);
        //usleep(4000);
    }
    printf("Game Over \n");
    printf("\n");
    terminateprogram(&sdl_management);
    return 0;
}

// ---Update funktion läuft ein mal pro frame---
int Update(Field *p_field, int newY, SDL_Management *p_sdl_management, double deltaTime){
    updateBallPosition(&p_field->ball, deltaTime);
    updatePaddlePosition(&p_field->paddle, newY, p_field->form.form.Y, deltaTime);
    if(handleCollision(p_field)){

    }
    printf("\033[H");
    p_field->deltaCounter += deltaTime;
    if (p_field->deltaCounter >= 1.0) {
        p_field->deltaCounter = 0.0;
        
        p_field->counterFPS = initSentance(p_sdl_management->window, "FPS: ", static_cast<int>(1.0 / deltaTime), {p_field->form.form.X - 200, p_field->form.form.Y - p_field->counterFPS.charHeight * 1.2}, 20);
    }
    if (!renderField(p_field, p_sdl_management)){
        return 0;
    }
    if (p_field->ball.form.cords.X + p_field->ball.form.radius <= 0){
        return 0;
    }
    else{
        return 1;
    }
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
        return 1;
    }
    else if (isKeyDown((SDL_SCANCODE_S))){
        return -1;
    }
    return 0;
}

// ---initialisiert das Spielfeld---
Field initFild(Vector2 windowSize)
{
    Field field{};
    field.form.form = windowSize;
    field.form.color = {0.4f, 0.8f, 0.3f, 1.0f};

    field.paddle.square.form = {10, 80};
    field.paddle.square.cords = {40, 250};
    field.paddle.square.color = {1.0f, 0.0f, 0.0f, 1.0f};
    field.paddle.movespeed = 200;

    field.ball.form.cords = {400, 300};
    field.ball.form.radius = 7;
    field.ball.speedX = 300.0f;
    field.ball.speedY = 0.0f;
    field.ball.form.color = {1.0f, 1.0f, 1.0f, 1.0f};
    const double hudY = field.form.form.Y - 24;
    field.score = {"Score: 0", {10, hudY}, 20};
    field.counterFPS = {"FPS: 0", {field.form.form.X - 200, hudY}, 20};
    return field;
}

// ---Bewegt den Ball---
void updateBallPosition(Ball *p_ball, double deltaTime) {
    p_ball->form.cords.X += p_ball->speedX * deltaTime;
    p_ball->form.cords.Y += p_ball->speedY * deltaTime;
}

// ---Bewegt das Paddle---
void updatePaddlePosition(Paddle* p_paddle, const int newY, const int fieldheight, double deltaTime)
{
    const double nextY = p_paddle->square.cords.Y + newY* p_paddle->movespeed * deltaTime;
    if (nextY > 0 && nextY < fieldheight - p_paddle->square.form.Y)
    {
        p_paddle->square.cords.Y = nextY;
    }
}

// ---Kollisionsabfrage---
int handleCollision(Field *p_field)
{
    Ball ball = p_field->ball;
    Paddle paddle = p_field->paddle;
    if (ball.form.cords.X - ball.form.radius <= paddle.square.cords.X + paddle.square.form.X && ball.form.cords.X + ball.form.radius >= paddle.square.cords.X)
    {
        float bottom = paddle.square.cords.Y;
        float third = paddle.square.form.Y / 3.0f; 

        if (ball.form.cords.Y + ball.form.radius >= bottom && ball.form.cords.Y - ball.form.radius <= bottom + paddle.square.form.Y && ball.speedX < 0)
        {
            ball.speedX *= -1;
            
            if (ball.form.cords.Y >= bottom + 2*third && ball.form.cords.Y < bottom + paddle.square.form.Y) {
                ball.speedY += 100;
            }
            else if (ball.form.cords.Y >= bottom + third) {
                ball.speedY += (rand() % 2 == 0) ? 100.0f : -100.0f;
            }
            else if (ball.form.cords.Y >= bottom) {
                ball.speedY -= 100;
            }
            ball.speedX *= 1.1;
            ++p_field->points;
            p_field->score.sentence = "Score: " + std::to_string(p_field->points);
        }
    }
    if (ball.form.cords.X + ball.form.radius >=  p_field->form.form.X - 2 && ball.speedX > 0){
        ball.speedX *= -1;
    }
    if ((ball.form.cords.Y + ball.form.radius >= p_field->form.form.Y - 2 && ball.speedY > 0) || (ball.form.cords.Y - ball.form.radius <= 1 && ball.speedY < 0 && ball.speedY < 0)){
        ball.speedY *= -1;
    }
    p_field->ball = ball;
    return 1;
}

// ---initialisiert einen String---
Sentence initSentance(SDL_Window *p_window,std::string text, int score, Vector2 cords, int charHeight){
    Sentence scoreSentence;
    scoreSentence.sentence = text + std::to_string(score);
    scoreSentence.charHeight = charHeight;
    scoreSentence.cords = cords;
    return scoreSentence;
}


// ---zeichnet das Feld---
int renderField(Field *p_field, SDL_Management * p_sdl_management){
    
    drawSquare(p_sdl_management->window, &p_field->form);
    drawSquare(p_sdl_management->window, &p_field->paddle.square);
    drawCircle(p_sdl_management->window, &p_field->ball.form);
    drawString(p_sdl_management->window, &p_field->score);
    drawString(p_sdl_management->window, &p_field->counterFPS);

    return updateWindow(p_sdl_management);;
}
