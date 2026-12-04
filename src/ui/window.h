#pragma once
#include <raylib.h>


class Window{

    public:

    Window(int width, int height, const char* title){
        InitWindow(width,height,title);
        SetTargetFPS(60);
    }

     ~Window() { 
        CloseWindow();
     }


     Window(const Window&) = delete;

     Window& operator=(const Window&) = delete;


     bool shouldClose() const {
        return WindowShouldClose();
     }
     
};