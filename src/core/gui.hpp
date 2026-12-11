#pragma once
#include <SDL.h>

class Gui {
public:
    Gui(SDL_Window* window, SDL_GLContext gl_context);

    ~Gui();

    void setFPS(const double fps) { mFPS = fps; }

    void render(bool& stop, bool& next, bool& reset, int& speed);

private:
    static void renderControlUI(bool& stop, bool& next, bool& reset, int& speed);

    double mFPS{0.0};
};
