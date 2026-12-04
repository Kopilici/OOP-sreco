# Srećo.cpp

**Članovi projektnog tima:** Antonio Mihael Vrdoljak, Ivan Jurić

**Programski jezik:** C++17

**Grafička biblioteka:** Raylib 6.2

**Sustav izgradnje:** CMake 3.24 ili noviji

## Opis projekta

_Srećo_ je grafička igra za jednog igrača koja objedinjuje više igara na sreću koristeći virtualne žetone, bez pravog novca.

Igrač na početku svake sesije dobiva 1000 virtualnih žetona koje koristi za igranje različitih igara. Iz glavnog izbornika bira između slot igara, blackjacka i europskog ruleta. Sve igre koriste isti novčanik, a dobici i gubici automatski mijenjaju njegovo stanje.

Posebnost projekta je konfigurabilni sustav slot igara. Umjesto zasebnog programiranja logike svake slot igre, koristi se jedan zajednički SlotEngine koji podržava različite konfiguracije koluta, simbola, isplatnih linija, tablica isplata i posebnih značajki poput Wild i Scatter simbola te jackpota. Pojedine igre razlikuju se konfiguracijom i grafičkim prikazom.

## Arhitektura

Projekt je organiziran prema objektno orijentiranim principima, uz odvajanje logike igara od grafičkog prikaza.

Glavne komponente planirane arhitekture:

- **GameManager** – upravlja aktivnim zaslonom aplikacije i životnim vijekom zaslona.
- **PlayerSession** – predstavlja trenutačnu sesiju igrača i sadrži njegov novčanik.
- **Wallet** – upravlja stanjem virtualnih žetona.
- **IGameScreen** – zajedničko sučelje grafičkih zaslona.
- **SlotEngine** – zajednička logika svih konfigurabilnih slot igara.
- **SlotConfig** – definira pravila i karakteristike pojedine slot igre.
- **BlackjackEngine** – upravlja logikom blackjacka.
- **RouletteEngine** – upravlja logikom europskog ruleta.

Grafički zasloni koriste pripadajuće engine klase, dok je logika igara neovisna o Raylibu.

## Planirane igre

### Slot igre

- Jedan zajednički konfigurabilni engine.
- Cilj od približno 5–10 različitih slot igara.
- Konfigurabilan broj koluta i redova simbola.
- Različiti simboli i njihove raspodjele.
- Konfigurabilne isplatne linije i tablice isplata.
- Wild i Scatter simboli.
- Opcionalne jackpot značajke.
- Grafičke animacije vrtnje i zaustavljanja koluta.

### Blackjack

- Standardni špil od 52 karte.
- Igrač protiv djelitelja.
- Povlačenje karata i zaustavljanje.
- Obračun vrijednosti karata i isplata.
- Double Down.

### Europski rulet

- Brojevi od 0 do 36.
- Jedna nula, bez dvostruke nule.
- Oklade na crveno/crno i parno/neparno.
- Oklade na pojedinačne brojeve.
- Animacija vrtnje kotača i obračun dobitaka.

## Upravljanje sesijom i novčanikom

- Svaka nova sesija započinje s 1000 virtualnih žetona.
- Sve igre koriste isti novčanik.
- Povratkom u glavni izbornik stanje novčanika ostaje sačuvano tijekom trenutačne sesije.
- Zatvaranjem aplikacije sesija završava i stanje se ne sprema trajno.
- Svako novo pokretanje aplikacije stvara novu sesiju s početnih 1000 žetona.

## Prevođenje i pokretanje

### Preduvjeti

- C++17 kompatibilan prevoditelj.
- CMake 3.24 ili noviji.
- Git.
- Internet za prvo preuzimanje Rayliba putem CMake FetchContent.

### Windows – naredbeni redak

Uz instaliran CMake i odgovarajući C++ prevoditelj:

```powershell
cmake -S . -B build
cmake --build build
```

Pokretanje izvršne datoteke:

```powershell
.\build\game.exe
```

### Linux

Potrebno je instalirati CMake, Git, C++ prevoditelj i razvojne pakete potrebne za Raylib.

Za Ubuntu/Debian:

```bash
sudo apt update

sudo apt install cmake g++ git \
libx11-dev libxrandr-dev libxinerama-dev \
libxcursor-dev libxi-dev libxext-dev \
libgl1-mesa-dev libudev-dev libasound2-dev
```

Preuzimanje i izgradnja projekta:

```bash
git clone https://github.com/Kopilici/OOP-sreco.git
cd OOP-sreco

cmake -S . -B build
cmake --build build
```

Pokretanje:

```bash
./build/game
```

## Kontrole

| Tipka / miš | Akcija |
|---|---|
| Klik mišem | Odabir stavki glavnog izbornika i interakcija s gumbima |
| Esc | Zatvaranje aplikacije iz početnog kostura; povratak u izbornik u odgovarajućim zaslonima prema implementaciji |
| Razmaknica | Pokretanje vrtnje slotova (planirano) |
| + / − | Promjena iznosa uloga (planirano) |
| M | Uključivanje i isključivanje zvuka (planirano) |

Kontrole pojedinih igara bit će proširene i ažurirane tijekom implementacije.

## Ovisnosti

| Ovisnost | Verzija / namjena |
|---|---|
| C++ | C++17 |
| Raylib | 6.2 – grafički prikaz |
| CMake | 3.24 ili noviji – sustav izgradnje |
| Git | Kontrola verzija |

Raylib se automatski preuzima iz službenog GitHub repozitorija pomoću CMake FetchContent tijekom prve konfiguracije projekta. Nije potrebno ručno instalirati ili kopirati Raylib u projekt.

## Poznati problemi i rješenja

- **Prva konfiguracija traje dulje:** CMake mora preuzeti Raylib i konfigurirati njegove ovisnosti. Potrebna je internetska veza.
- **CMake ne pronalazi C++ prevoditelj:** Provjeriti je li instaliran MSVC ili drugi podržani C++17 prevoditelj.
- **Raylib se ne može preuzeti:** Provjeriti internetsku vezu i dostupnost GitHuba.
- **Promjene u CMakeLists.txt nisu prepoznate:** Ponovno pokrenuti CMake konfiguraciju u razvojnom okruženju.
- **Izvršna datoteka nije pronađena:** Provjeriti je li projekt uspješno izgrađen i odabrana odgovarajuća konfiguracija.

## Struktura repozitorija

```text
OOP-sreco/
│
├── docs/                 # Dokumentacija i UML dijagram
├── src/                  # Izvorni C++ kod
│
├── CMakeLists.txt        # CMake konfiguracija
├── BACKLOG.md            # Popis funkcionalnosti i napretka
├── AI_LOG.md             # Evidencija korištenja AI alata
├── README.md             # Dokumentacija projekta
├── .gitignore            # Git iznimke
└── LICENSE
```

Projekt je u razvoju. Dokumentacija, kontrole i opis funkcionalnosti ažuriraju se usporedno s implementacijom.