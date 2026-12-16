#pragma once

#include <SDL3/SDL.h>
#include <string>
#include "FontData.hpp"
#include <cmath>
#include <vector>

class SDL_Management
{
    public:
        // Das von der Engine erstellte SDL-Fenster.
        SDL_Window* window;

        // OpenGL-Kontext, in dem die Engine zeichnet.
        SDL_GLContext context;

        // Hier legt SDL_PollEvent das zuletzt abgeholte Ereignis ab.
        SDL_Event event{};

        // Soll-Abstand zwischen zwei Bildwechseln in Nanosekunden.
        // 0 deaktiviert das FPS-Limit.
        Uint64 frameIntervalNs = 60;

        // Geplanter Zeitpunkt für den nächsten Bildwechsel in Nanosekunden.
        // Verwendet dieselbe Zeitbasis wie SDL_GetTicksNS().
        Uint64 nextSwapNs = 0;

        Uint64 lastFrameTimeNs = 0;

        double deltaTime = 0;
};

class Vector2
{
    public:
        double X;
        double Y;

        Vector2(double x, double y){ 
            X = x;
            Y = y;
        }
        Vector2(){
            X = 0;
            Y = 0;
        }
};

class Color
{
    public:
        // red gradient
        float r;
        // green gradient
        float g;
        // blue gradient
        float b;
        // alpha wert
        float alpha;
        Color(float rt, float gt, float bt, float alphat){
            r = rt;
            g = gt;
            b = bt;
            alpha = alphat;
        }
};

class DrawableObject
{
    public:
        Color color = {0.0f, 0.0f, 0.0f, 1.0f};
        Vector2 cords = {0, 0};

};

// ---basisbaustein aus welchem alle anderen teile bestehen---
class Square : public DrawableObject
{
    public:
        // x und y Längen
        Vector2 form = {20, 20};

        // Farbe wird gesetzt
        Square(float color0, float color1, float color2, float color3){
            color = {color0, color1, color2, color3};
        }

        // Position und Größe werden gesetzt
        Square(Vector2 tempcords, Vector2 tempform){
            cords = tempcords;
            form = tempform;
        }

        Square(){}
};

class Circle : public DrawableObject
{
    public:
        int radius = 0;
        Circle(){
            radius = 10;
        }
};

class Char : public DrawableObject
{
    public:
        char buchstabe = '\0';
        Vector2 cords;
        int height;
        Char(char t_char, Vector2 t_cords, int t_height){
            buchstabe = t_char;
            cords = t_cords;
            height = t_height;
        }
};

class Sentence
{
    public:
        std::string sentence;
        Vector2 cords;
        int charHeight;
};

int initProgram(SDL_Management*, Vector2*, int fpslimit);
int terminateprogram(SDL_Management*);
int updateWindow(SDL_Management*);
bool isKeyDown(SDL_Scancode);

int drawSquare(SDL_Window*, Square*);
int drawCircle(SDL_Window*, Circle*);
int drawChar(SDL_Window*, Char*);
int drawString(SDL_Window*, Sentence*);