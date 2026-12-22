#include <iostream>
#include <raylib.h>
#include <string>
#include <vector>
#include <algorithm>
#include "ui/window.h"
#include "casino/wallet.h"




struct Button{
    Rectangle rect;
    std::string label;
};



int main(){

    Window window(800,600,"Casino");
    Wallet wallet;



    std::vector<Button> btns = {
        {{300,200,200,60},"Slotovi"},
        {{300,290,200,60},"Blackjack"},
        {{300,380,200,60},"Rutle"},
    };

    std::string message = "Izaberi igru";

    while(!window.shouldClose()){

        Vector2 mouse = GetMousePosition();


        for(const auto& b:btns){
            if(CheckCollisionPointRec(mouse,b.rect) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                message = "kliknuo si: " + b.label;
            }

        }


            BeginDrawing();
            ClearBackground(DARKGREEN);
            DrawText("CASINO",300,80,50,GOLD);
            const std::string balanceText = "zetoni: " + std::to_string(wallet.balance());
            DrawText(balanceText.c_str(),20,20,24,WHITE);

            for(const auto& b:btns){
                bool hover = CheckCollisionPointRec(mouse,b.rect);
                DrawRectangleRec(b.rect,hover ? GOLD:LIGHTGRAY);
                DrawText(b.label.c_str(), (int)b.rect.x + 20, (int)b.rect.y + 18, 24, BLACK);
            }

            DrawText(message.c_str(), 300, 500, 24, WHITE);
            EndDrawing();



    }


    

    return 0;
}
