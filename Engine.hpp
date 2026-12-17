#pragma once

#include <SDL3/SDL.h>
#include <string>
#include "FontData.hpp"
#include <variant>
#include <cmath>
#include <vector>

class SDL_Management;
class Vector2;
class Color;
class DrawableObject;
class Triangle;
class Square;
class Circle;
class Char;
class Sentence;
class Renderer;

class Renderer
{
    private:
        std::vector<std::variant<Square, Circle, Char, Sentence>> commands;

    public:
        void submit(const Square& square);
        void submit(const Circle& circle);
        void submit(const Sentence& sentence);
        void submit(const Char& character);
        void flush();
};

class SDL_Management
{
    public:
        // Das von der Engine erstellte SDL-Fenster.
        SDL_Window* window;

        // OpenGL-Kontext, in dem die Engine zeichnet.
        SDL_GLContext context;

        // Hier legt SDL_PollEvent das zuletzt abgeholte Ereignis ab.
        SDL_Event event{};

        // Renderer welcher alle objekte speichert und zeichnet.
        Renderer renderer;

        // Soll-Abstand zwischen zwei Bildwechseln in Nanosekunden.
        // 0 deaktiviert das FPS-Limit.
        Uint64 frameIntervalNs = 60;

        // Geplanter Zeitpunkt für den nächsten Bildwechsel in Nanosekunden.
        // Verwendet dieselbe Zeitbasis wie SDL_GetTicksNS().
        Uint64 nextSwapNs = 0;
        
        // Zeitpunkt des letzten Bildwechsels in Nanosekunden.
        Uint64 lastFrameTimeNs = 0;

        // Zeit seit dem letzten Bildwechsel in Sekunden.
        double deltaTime = 0;

        // FPS Zähler
        int fpscount = 0;

        // FPS
        int fps = 0;

        // Zeit seit letztem FPS Update in Sekunden.
        double deltaCounter = 0.0;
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

// ---Dreieck zeichnen---
class Triangle : public DrawableObject
{
    public:
        Vector2 point1;
        Vector2 point2;
        Vector2 point3;

        Triangle(Vector2 p1, Vector2 p2, Vector2 p3){
            point1 = p1;
            point2 = p2;
            point3 = p3;
        }
};

// ---basisbaustein aus welchem alle anderen teile bestehen---
class Square : public DrawableObject
{
    public:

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
void updateDeltaTime(SDL_Management *p_sdl_management);
void updateFps(SDL_Management *p_sdl_management);
int terminateprogram(SDL_Management*);
int updateWindow(SDL_Management*);
bool isKeyDown(SDL_Scancode);

int drawSquare(SDL_Window*, Square*);
int drawCircle(SDL_Window*, Circle*);
int drawChar(SDL_Window*, Char*);
int drawString(SDL_Window*, Sentence*);