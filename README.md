# Casino

**Članovi para:** [ime i prezime], [ime i prezime]

**Grafička biblioteka:** Raylib [verzija iz predloška]

Casino s virtualnim žetonima: iz izbornika birate slotove, blackjack ili rulet. Svaka igra koristi isti novčanik; cilj je zadržati što više žetona. Stanje se sprema između pokretanja.

## Prevođenje i pokretanje

    cmake -S . -B build
    cmake --build build

Pokretanje:

- Linux: `./build/game`
- Windows: `build\Debug\game.exe`

## Kontrole

| Tipka / miš | Akcija |
|-------------|--------|
| Klik mišem | odabir igre, gumbi u igrama |
| + / − (gumbi) | promjena uloga |
| Razmaknica | vrtnja slotova (planirano) |
| Esc | povratak u izbornik |
| M | zvuk uključen/isključen (planirano) |

## Ovisnosti

- Raylib – preuzima se automatski pri prvoj konfiguraciji (traje nekoliko minuta, treba internet).
- Linux (Ubuntu/Debian): `sudo apt install cmake g++ git libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libxext-dev libgl1-mesa-dev libudev-dev libasound2-dev`
- CMake 3.24 ili noviji.

## Poznati problemi i rješenja

- [popuniti pred predaju]
