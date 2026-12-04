# Backlog – Casino

Casino je igra za jednog igrača u kojoj se klađenje radi virtualnim žetonima (bez pravog novca). Igrač na početku dobije 1000 žetona i iz glavnog izbornika bira jednu od igara: slotove, blackjack ili rulet. Prije svake runde bira ulog, a dobitak ili gubitak mijenja stanje žetona koje je zajedničko svim igrama. Igra završava kad igraču ponestane žetona, a stanje se sprema u datoteku pa se igra može nastaviti pri sljedećem pokretanju. Posebno u našoj verziji: sve igre dijele isti novčanik i isto sučelje (apstraktna klasa `CasinoGame`), pa je dodavanje nove igre samo nova klasa.

Stavke su poredane po prioritetu tako da je igra igriva već nakon stavke B06 (izbornik + slotovi), a blackjack je gotov do B09.

- **Prioritet:** 1 (nužno), 2 (važno), 3 (poželjno)
- **Procjena:** S (do 2 sata), M (2–6 sati), L (više od 6 sati)
- **Status:** nije počelo / u izradi / gotovo

Oznaku stavke (B01, B02, …) pišemo na početku commit poruke, npr. `B01: iscrtavanje izbornika`.

---

## B01 — Kostur: prozor i izbornik s gumbima
- **Prioritet:** 1
- **Procjena:** S
- **Status:** GotovO
- **Kako demonstrirati:** Pokrenuti igru (CMake build na Linuxu i Windowsu). Otvara se prozor s naslovom „Casino” i tri nacrtana gumba: Slotovi, Blackjack, Rulet. Prozor se zatvara tipkom Esc ili klikom na X bez pada programa.
- **Bilješke:** Počinjemo od predloška za Raylib. Prozor je u klasi `Window` koja u konstruktoru radi `InitWindow`, a u destruktoru `CloseWindow` (RAII).

## B02 — Novčanik (Wallet) i prikaz stanja
- **Prioritet:** 1
- **Procjena:** S
- **Status:** nije počelo
- **Kako demonstrirati:** Pri pokretanju u kutu prozora piše „Žetoni: 1000”. Pritiskom na probne tipke (privremeno, samo za demo) stanje se smanji i poveća, a pokušaj skidanja više žetona nego što ih ima ne mijenja stanje.
- **Bilješke:** `Wallet` je čista logika (bez Raylib-a): `balance()`, `canAfford(n)`, `withdraw(n)`, `deposit(n)`. Pri nedovoljnom stanju `withdraw` baca iznimku.

## B03 — Scene sustav i navigacija izbornik ↔ igra
- **Prioritet:** 1
- **Procjena:** M
- **Status:** nije počelo
- **Kako demonstrirati:** Klik na gumb u izborniku otvara prazan zaslon odabrane igre s naslovom igre. Tipka Esc vraća u izbornik. Stanje žetona ostaje isto pri prelasku između zaslona.
- **Bilješke:** Apstraktna klasa `Scene` (`update`, `draw`), a izbornik i svaka igra imaju svoju scenu. Aplikacija drži trenutnu scenu u `std::unique_ptr<Scene>`.

## B04 — Sučelje CasinoGame, klasa Casino i odabir uloga
- **Prioritet:** 1
- **Procjena:** M
- **Status:** nije počelo
- **Kako demonstrirati:** U zaslonu igre gumbi + i − mijenjaju ulog (npr. korak 10), a ulog se ne može spustiti ispod 10 ni popeti iznad trenutnog stanja žetona. Pri pokretanju runde ulog se skine s novčanika.
- **Bilješke:** `CasinoGame` je apstraktna klasa s čisto virtualnim metodama (npr. `start(bet)`, `isFinished()`, `payout()`). `Casino` je vlasnik novčanika i igara (`std::vector<std::unique_ptr<CasinoGame>>`).

## B05 — Slotovi: logika
- **Prioritet:** 1
- **Procjena:** M
- **Status:** nije počelo
- **Kako demonstrirati:** Mali testni program (ili ispis u konzolu) pozove `SlotMachine::spin()` 20 puta i ispiše tri simbola i isplatu. Tri ista simbola isplaćuju ulog puta množitelj iz tablice, dvije trešnje isplaćuju 2× ulog, inače je isplata 0. Zbroj stanja žetona nakon svake runde je točan.
- **Bilješke:** Pet simbola (trešnja, limun, zvono, zvijezda, sedmica). Slučajni brojevi iz `std::mt19937`. Logika ne smije uključivati Raylib.

## B06 — Slotovi: prikaz i vrtnja
- **Prioritet:** 1
- **Procjena:** M
- **Status:** nije počelo
- **Kako demonstrirati:** U zaslonu slotova klik na „Zavrti” (ili razmaknica) pokreće animaciju tri koluta koja se redom zaustavljaju. Na kraju se vidi rezultat, poruka „Dobitak: X” ili „Nema dobitka” i novo stanje žetona. **Nakon ove stavke igra je igriva.**
- **Bilješke:** Simboli su u početku obojeni krugovi ili tekst; prave slike dolaze u B15.

## B07 — Karte i špil
- **Prioritet:** 1
- **Procjena:** M
- **Status:** nije počelo
- **Kako demonstrirati:** Testni zaslon prikazuje špil od 52 karte, tipka N miješa špil i izvlači prvu kartu koja se crta kao pravokutnik s bojom i vrijednošću. Nakon 52 izvlačenja špil je prazan i pokušaj izvlačenja ne ruši program (baca iznimku koja je uhvaćena).
- **Bilješke:** `Card` (boja i rang), `Deck` (miješanje s `std::shuffle`, `draw()`), `Hand` (popis karata). Sve čista logika.

## B08 — Blackjack: logika
- **Prioritet:** 1
- **Procjena:** M
- **Status:** nije počelo
- **Kako demonstrirati:** U konzoli ili testnom programu odigrati rundu: `deal`, `hit`, `stand`. Zbroj ruke je točan (as vrijedi 11 ili 1, figure 10), preko 21 je „bust”, djelitelj vuče do 17. Pobjeda isplaćuje 2× ulog, blackjack (as + desetka) 2.5× ulog, neriješeno vraća ulog.
- **Bilješke:** Klasa `Blackjack` nasljeđuje `CasinoGame` i ima `Deck` i dvije `Hand` (igrač, djelitelj). Podijeljena karta je zatvorena dok igrač ne završi potez.

## B09 — Blackjack: prikaz i kontrole
- **Prioritet:** 1
- **Procjena:** M
- **Status:** nije počelo
- **Kako demonstrirati:** U zaslonu blackjacka igrač bira ulog, klikne „Podijeli”, vidi svoje karte i jednu djeliteljevu. Gumbi „Vuci” i „Stani” rade, djelitelj otkriva kartu, ispiše se ishod runde i stanje žetona se ažurira.
- **Bilješke:** Nakon svake runde gumb „Nova runda”.

## B10 — Kraj igre kad nestane žetona i nova igra
- **Prioritet:** 2
- **Procjena:** S
- **Status:** nije počelo
- **Kako demonstrirati:** Izgubiti sve žetone (npr. ulog sve više puta). Pojavi se poruka „Ostali ste bez žetona” i gumb „Nova igra” koji vraća stanje na 1000 i vodi u izbornik.

## B11 — Rulet: logika
- **Prioritet:** 2
- **Procjena:** M
- **Status:** nije počelo
- **Kako demonstrirati:** Testni program zavrti rulet 20 puta (brojevi 0–36). Za klađenje na crveno/crno i paran/neparan isplata je 2× ulog, za klađenje na jedan broj 36× ulog, a 0 gubi sve osim klađenja na broj 0.
- **Bilješke:** `Roulette` nasljeđuje `CasinoGame`. Boja broja se određuje tablicom crvenih brojeva.

## B12 — Rulet: prikaz
- **Prioritet:** 2
- **Procjena:** M
- **Status:** nije počelo
- **Kako demonstrirati:** U zaslonu ruleta klikom se bira vrsta uloga (crveno, crno, paran, neparan ili broj), zatim „Zavrti”. Prikaže se izvučeni broj u boji i ishod runde, a stanje žetona se ažurira.

## B13 — Spremanje i učitavanje stanja
- **Prioritet:** 2
- **Procjena:** M
- **Status:** nije počelo
- **Kako demonstrirati:** Dobiti ili izgubiti nešto žetona, zatvoriti igru i ponovno ju pokrenuti. Stanje žetona je isto kao prije zatvaranja. Ako se datoteka obriše ili pokvari (ručno upisati smeće), igra krene s 1000 žetona i ne padne.
- **Bilješke:** `SaveManager` piše u tekstualnu datoteku. Greške su vlastite iznimke (`SaveError` izvedena iz `GameError`).

## B14 — Zvukovi
- **Prioritet:** 3
- **Procjena:** M
- **Status:** nije počelo
- **Kako demonstrirati:** Zvuk vrtnje i dobitka u slotovima i zvuk dijeljenja karata. Tipka M uključuje i isključuje zvuk.
- **Bilješke:** Zvukovi su u RAII klasi (`Sound`) koja u destruktoru oslobađa Raylib resurs; kopiranje je zabranjeno.

## B15 — Slike (teksture) za simbole i karte
- **Prioritet:** 3
- **Procjena:** M
- **Status:** nije počelo
- **Kako demonstrirati:** U slotovima i blackjacku umjesto obojenih oblika vide se slike simbola i karata. Igra se prevodi i pokreće i kad se pokrene iz drugog direktorija (putanje do slika rade).
- **Bilješke:** RAII klasa `Texture`; teksture koje se koriste na više mjesta dijele se preko `std::shared_ptr`.

## B16 — Blackjack: double down
- **Prioritet:** 3
- **Procjena:** S
- **Status:** nije počelo
- **Kako demonstrirati:** Nakon podjele klik na „Udvostruči” udvostruči ulog, igrač dobije točno jednu kartu i potez završava. Gumb je onemogućen ako igrač nema dovoljno žetona.

## B17 — Četvrta igra: Kocke (više ili manje)
- **Prioritet:** 3
- **Procjena:** M
- **Status:** nije počelo
- **Kako demonstrirati:** U izborniku se pojavi gumb „Kocke”. Igrač se kladi na zbroj dvije kocke (manje od 7, 7, više od 7), kocke se bacaju s animacijom, a isplata je 2× ulog za manje/više i 5× ulog za točno 7.
- **Bilješke:** Pokazuje da se nova igra dodaje samo novom klasom izvedenom iz `CasinoGame` i novom scenom.

## B18 — Statistika
- **Prioritet:** 3
- **Procjena:** M
- **Status:** nije počelo
- **Kako demonstrirati:** Na zaslonu „Statistika” (gumb u izborniku) piše broj odigranih rundi po igri, ukupni dobitak i najveće stanje žetona. Podaci ostaju spremljeni nakon ponovnog pokretanja.
- **Bilješke:** Ako ne stignemo, ova stavka se izbacuje prva (zatim B17, B16, B15, B14).
