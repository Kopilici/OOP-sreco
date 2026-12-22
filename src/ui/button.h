#pragma once


#include <raylib.h>
#include <string>
#include <string.h>

struct Button{

    Rectangle rect;
    std::string label;

    bool hovered() const{
        return CheckCollisionPointRec(GetMousePosition(),rect);

    }

    bool clicked() const {
        return hovered() && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    }

   //AI-AST: CLAUDE

    void draw() const{
         
        int fontSize = 24;
        
        int textWidth = MeasureText(label.c_str(),fontSize);
        DrawRectangleRec(rect,hovered() ? GOLD:LIGHTGRAY);

        DrawText(label.c_str(),(int)(rect.x + (rect.width - textWidth)/2),
    (int)(rect.y + (rect.height-fontSize)/2),
    fontSize,BLACK);

    }

};