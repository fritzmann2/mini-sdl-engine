#include <SDL3/SDL.h>
#include <SDL3/SDL_opengl.h>
#include "Engine.hpp"
#include "GlyphAtlas.hpp"

// ---Beispiel main---

// int main(void){
//     SDL_Management sdl_management{};
//     initProgram(&sdl_management);

//     while(run){
//         run = updateWindow(&sdl_management);
//     }

//     terminateprogram(&sdl_management);
//     return 0;
// }

// ---Ende vor dem schließen des Programmes---

static GLuint glyphTexture = 0;

static void setPixelProjection(int width, int height)
{
    if (width <= 0 || height <= 0) return;

    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, 0, height, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int terminateprogram(SDL_Management *p_sdl_management){
    SDL_GL_DestroyContext(p_sdl_management->context);
    SDL_DestroyWindow(p_sdl_management->window);
    SDL_Quit();
    return 1;
}


// ---richtet das Fenster ein---
int initProgram(SDL_Management *p_sdl_management, Vector2 *windowSize, int fpslimit){

    SDL_PumpEvents();
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_Log("SDL konnte nicht starten: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }   
    
    if (windowSize->X > 0 && windowSize->Y > 0)
    {
        p_sdl_management->window = SDL_CreateWindow(
            "ME Engine",
            windowSize->X,
            windowSize->Y,
            SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE
        );
    }

    else
    {
        p_sdl_management->window = SDL_CreateWindow(
            "ME Engine",
            800,
            800,
            SDL_WINDOW_FULLSCREEN | SDL_WINDOW_OPENGL
        );

    }

    if (p_sdl_management->window == nullptr)
    {
        SDL_Log("Fenster konnte nicht erstellt werden: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    p_sdl_management->context = SDL_GL_CreateContext(p_sdl_management->window);

    

    if (p_sdl_management->context == nullptr)
    {
        SDL_Log("OpenGL konnte nicht starten: %s", SDL_GetError());
        SDL_DestroyWindow(p_sdl_management->window);
        SDL_Quit();
        return 1;
    }

    glGenTextures(1, &glyphTexture);
    glBindTexture(GL_TEXTURE_2D, glyphTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, GlyphAtlas::atlasWidth, GlyphAtlas::atlasHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE, GlyphAtlas::atlasPixels.data());

    int width = 0;
    int height = 0;
    if (SDL_GetWindowSizeInPixels(p_sdl_management->window, &width, &height)) {
        setPixelProjection(width, height);
    }

    p_sdl_management->frameIntervalNs = fpslimit > 0 ? 1'000'000'000ULL / static_cast<Uint64>(fpslimit) : 0;
    p_sdl_management->nextSwapNs = 0;

    if (!SDL_GL_SetSwapInterval(0)) {
        SDL_Log("VSync konnte nicht deaktiviert werden: %s", SDL_GetError());
    }

    return 0;
}

// ---berechnet die delta zeit---
void updateDeltaTime(SDL_Management *p_sdl_management){
    Uint64 now = SDL_GetTicksNS();
    p_sdl_management->deltaTime = (now - p_sdl_management->lastFrameTimeNs) / 1'000'000'000.0;
    p_sdl_management->lastFrameTimeNs = now;
    updateFps(p_sdl_management);
}

// ---berechnet die fps---
void updateFps(SDL_Management *p_sdl_management){
    p_sdl_management->fpscount++;
    if (p_sdl_management->deltaCounter >= 1.0) {
        p_sdl_management->fps = p_sdl_management->fpscount;
        p_sdl_management->deltaCounter = 0.0;
        p_sdl_management->fpscount = 0;
    }
    else{
        p_sdl_management->deltaCounter += p_sdl_management->deltaTime;
    }

}

// ---erzeugt das fenster also auch nutzbar vor dem updateloop---
int updateWindow(SDL_Management *p_sdl_management){
    updateDeltaTime(p_sdl_management);
    Uint64 *now = &p_sdl_management->lastFrameTimeNs;
    while (SDL_PollEvent(&p_sdl_management->event))
        {
            if (p_sdl_management->event.type == SDL_EVENT_QUIT)
            {
                return 0;
            }
            if (p_sdl_management->event.type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED) {
                setPixelProjection(p_sdl_management->event.window.data1,
                                p_sdl_management->event.window.data2);
            }
        }
        if (p_sdl_management->frameIntervalNs > 0) {

            if (*now < p_sdl_management->nextSwapNs) {
                SDL_DelayPrecise(p_sdl_management->nextSwapNs - *now);
            }

            p_sdl_management->nextSwapNs =
                *now + p_sdl_management->frameIntervalNs;
        }

        SDL_GL_SwapWindow(p_sdl_management->window);

        //SDL_Delay(10);

        glClearColor(0.1f, 0.15f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        return 1;
}

// ---Key abfrage---
bool isKeyDown(SDL_Scancode key){
    const bool* keys = SDL_GetKeyboardState(nullptr);
    if (keys[key]){
        return true;
    }
    else{
        return false;
    }
}

// ---Gibt farbe vom object zurück---
int applyColor(const Color &color){
    glClearColor(color.r, color.g, color.b, color.alpha);
    return 1;
}

// ---zeichnet in einen bereich---
int setDrawArea(const Vector2& position, const Vector2& size){
    glScissor(position.X, position.Y, size.X, size.Y);
    return 1;
}


int drawChar(const Char* character)
{
    if (character->height <= 0) {
        return 0;
    }

    const auto& glyph = FontData::getGlyph(character->buchstabe);
    const float scale = static_cast<float>(character->height)
                      / FontData::referenceHeight;
    const int advance = std::lround(glyph.advance * scale);

    if (glyph.width == 0) {
        return advance;
    }

    const std::size_t slot = &glyph == &FontData::fallbackGlyph
        ? GlyphAtlas::fallbackIndex
        : static_cast<std::size_t>(&glyph - FontData::glyphs);

    const float atlasX = slot * GlyphAtlas::slotWidth;
    const float u0 = atlasX / GlyphAtlas::atlasWidth;
    const float u1 = (atlasX + glyph.width) / GlyphAtlas::atlasWidth;

    const float left = character->cords.X;
    const float bottom = character->cords.Y
        - (FontData::rowCount - FontData::baselineRow) * scale;
    const float right = left + glyph.width * scale;
    const float top = bottom + FontData::rowCount * scale;

    glColor4f(1, 1, 1, 1);

    glTexCoord2f(u0, 0); glVertex2f(left, bottom);
    glTexCoord2f(u1, 0); glVertex2f(right, bottom);
    glTexCoord2f(u1, 1); glVertex2f(right, top);

    glTexCoord2f(u0, 0); glVertex2f(left, bottom);
    glTexCoord2f(u1, 1); glVertex2f(right, top);
    glTexCoord2f(u0, 1); glVertex2f(left, top);

    return advance;
}

void Renderer::submit(const Square& square)
{
    commands.emplace_back(square);
}

void Renderer::submit(const Sentence& sentence)
{
    commands.emplace_back(sentence);
}

void Renderer::submit(const Circle& circle)
{
    commands.emplace_back(circle);
}

void Renderer::flush()
{
    bool textBatch = false;

    glBegin(GL_TRIANGLES);

    for (const auto& command : commands) {
        const bool isText = std::holds_alternative<Char>(command)
                         || std::holds_alternative<Sentence>(command);

        if (isText != textBatch) {
            glEnd();

            if (isText) {
                glEnable(GL_TEXTURE_2D);
                glBindTexture(GL_TEXTURE_2D, glyphTexture);
                glEnable(GL_BLEND);
                glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            } else {
                glDisable(GL_BLEND);
                glDisable(GL_TEXTURE_2D);
            }

            textBatch = isText;
            glBegin(GL_TRIANGLES);
        }

        if (const auto* square = std::get_if<Square>(&command)) {
            const double left = square->cords.X;
            const double bottom = square->cords.Y;
            const double right = left + square->form.X;
            const double top = bottom + square->form.Y;

            glColor3f(square->color.r, square->color.g, square->color.b);

            glVertex2d(left, bottom);
            glVertex2d(right, bottom);
            glVertex2d(right, top);

            glVertex2d(left, bottom);
            glVertex2d(right, top);
            glVertex2d(left, top);
        } else if (const auto* circle = std::get_if<Circle>(&command)) {
            const double x = circle->cords.X;
            const double y = circle->cords.Y;
            const double radius = circle->radius;
            constexpr int segments = 36;
            constexpr double step = 6.283185307179586 / segments;

            glColor3f(circle->color.r, circle->color.g, circle->color.b);

            for (int i = 0; i < segments; ++i) {
                const double a = i * step;
                const double b = (i + 1) * step;

                glVertex2d(x, y);
                glVertex2d(x + radius * std::cos(a), y + radius * std::sin(a));
                glVertex2d(x + radius * std::cos(b), y + radius * std::sin(b));
            }
        } else if (const auto* sentence = std::get_if<Sentence>(&command)) {
            double cursorX = sentence->cords.X;

            for (char letter : sentence->sentence) {
                if (letter == ' ') {
                    cursorX += 9;
                    continue;
                }

                const Char character{
                    letter, {cursorX, sentence->cords.Y}, sentence->charHeight
                };
                cursorX += drawChar(&character);
            }
        } else if (const auto* character = std::get_if<Char>(&command)) {
            drawChar(character);
        }
    }

    glEnd();

    if (textBatch) {
        glDisable(GL_BLEND);
        glDisable(GL_TEXTURE_2D);
    }

    commands.clear();
}