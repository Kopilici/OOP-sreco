#include <raylib.h>
#include <string>
#include <vector>
#include "ui/window.h"
#include "ui/button.h"
#include "ui/slots_screen.h"
#include "casino/wallet.h"

// AI-AST: Claude (Screen i prelazak izmedu zaslona)

enum class Screen { 
    Menu, Slots
 };

int main(){

    Window window(800,600,"Casino");
    Wallet wallet;
    SlotsScreen slotsScreen(wallet);   
    Screen screen = Screen::Menu;

    std::vector<Button> btns = {
        {{300,200,200,60},"Slotovi"},
        {{300,290,200,60},"Blackjack"},
        {{300,380,200,60},"Rulet"},
    };

    std::string message = "Izaberi igru";

    while(!window.shouldClose()){

        //AI-AST: CLAUDE
        if(screen == Screen::Menu){
            for(const auto& b:btns){
                if(b.clicked()){
                    if(b.label == "Slotovi"){
                        screen = Screen::Slots;
                        SetExitKey(KEY_NULL);     // u igri Esc ne gasi prozor
                    }else{
                        message = b.label + ": uskoro";
                    }
                }
            }
        }else{
            slotsScreen.update();
            if(IsKeyPressed(KEY_ESCAPE)){
                screen = Screen::Menu;
                SetExitKey(KEY_ESCAPE);          
            }
        }

     
        BeginDrawing();
        ClearBackground(DARKGREEN);
   

        if(screen == Screen::Menu){
            DrawText("CASINO",300,80,50,GOLD);
            const std::string balanceText = "zetoni: " + std::to_string(wallet.balance());
            DrawText(balanceText.c_str(),20,20,24,WHITE);

            for(const auto& b:btns){
                b.draw();
            }

            DrawText(message.c_str(), 300, 500, 24, WHITE);
        }else{
            slotsScreen.draw();
        }

        EndDrawing();
    }

    return 0;
}
