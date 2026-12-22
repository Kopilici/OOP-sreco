
#include "slots_screen.h"
#include "../slots/games/demo_game.h"
#include <algorithm>
#include <exception>



// Pomocna funkcija: tekst vodoravno centriran oko tocke centerX.
static void drawCentered(const std::string& text, int centerX, int y, int fontSize, Color color){
    const int width = MeasureText(text.c_str(), fontSize);
    DrawText(text.c_str(), centerX - width / 2, y, fontSize, color);
}

//AI-AST: CLAUDE
SlotsScreen::SlotsScreen(Wallet& wallet)
    : wallet_(wallet), machine_(slots::makeDemoGame()) {}

void SlotsScreen::update(){
    // Tijekom besplatnih vrtnji ulog je zakljucan. Inace bi igrac mogao
    // osvojiti besplatne vrtnje s malim ulogom, a odigrati ih s najvecim.
    if(!machine_.featureState().hasFreeSpins()){
        if(minusButton_.clicked()) bet_ -= betStep;
        if(plusButton_.clicked())  bet_ += betStep;

        // Prvo gornja granica (stanje), pa donja (10): ulog nikad nije ispod 10.
        bet_ = std::min(bet_, wallet_.balance());
        bet_ = std::max(bet_, minBet);
    }

    if(spinButton_.clicked() || IsKeyPressed(KEY_SPACE)){
        spin();
    }
}

void SlotsScreen::spin(){
    try{
        // Ulog se skida samo kad vrtnja nije besplatna.
        // Ako nema dovoljno zetona, withdraw baca iznimku i vrtnje nema.
        if(!machine_.featureState().hasFreeSpins()){
            wallet_.withdraw(bet_);
        }

        result_ = machine_.spin(bet_);

        if(result_.totalPayout > 0){
            wallet_.deposit(result_.totalPayout);
            message_ = "Dobitak: " + std::to_string(result_.totalPayout);
        }else{
            message_ = "Nema dobitka";
        }
    }catch(const std::exception& e){
        message_ = e.what();
    }
}

void SlotsScreen::draw() const{
    const int cellSize = 80;
    const int gap = 10;
    const int gridX = 270;
    const int gridY = 100;

    drawCentered("SLOTOVI", 400, 30, 40, GOLD);
    DrawText(("zetoni: " + std::to_string(wallet_.balance())).c_str(), 20, 20, 24, WHITE);
    DrawText("Esc = izbornik", 640, 20, 18, WHITE);

    for(int row = 0; row < 3; row++){
        for(int reel = 0; reel < 3; reel++){
            const int x = gridX + reel * (cellSize + gap);
            const int y = gridY + row * (cellSize + gap);
            DrawRectangle(x, y, cellSize, cellSize, RAYWHITE);

            // Prije prve vrtnje nema rezultata, ide crtica.
            // Prvi indeks je kolut (stupac), drugi je redak.
            const std::string label = result_.reels.empty() ? "-" : result_.reels[reel][row].label;
            drawCentered(label, x + cellSize / 2, y + 22, 36, BLACK);
        }
    }

    drawCentered(message_, 400, 380, 26, WHITE);

    minusButton_.draw();
    plusButton_.draw();
    drawCentered("Ulog: " + std::to_string(bet_), 400, 433, 24, WHITE);
    spinButton_.draw();

    drawCentered("Besplatne vrtnje: " + std::to_string(machine_.featureState().freeSpinsRemaining()),
                 400, 562, 20, WHITE);
}
