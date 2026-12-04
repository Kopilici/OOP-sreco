
# Backlog – Sreco.cpp

"Srećo" je grafička igrica za jednog igrača u kojoj se igraju različite igre na sreću koristeći virtualnu valutu, bez pravog novca. Igrač na početku svake sesije dobiva tisuću jedinica te iz glavnog izbornika bira željenu igru: slotove, blackjack ili europski rulet. Sve igre koriste isti novčanik, a dobici i gubici mijenjaju zajedničko stanje na računu.

Igra sadrži više različitih slot igrica koje koriste jedan zajednički, konfigurabilni slot engine i univerzalni grafički prikaz. Pojedine slot igre razlikuju se konfiguracijom koluta, simbola, isplatnih linija, tablica isplata i posebnih značajki. Uz slotove, igra sadrži blackjack i europski rulet.

Projekt je implementiran u C++17 koristeći Raylib 6.2 za grafički prikaz i CMake za izgradnju projekta. Arhitektura odvaja grafički prikaz od logike igara. GameManager upravlja aktivnim zaslonom i PlayerSession objektom, dok pojedini zasloni koriste zasebne engine klase za logiku svojih igara.

## Pravila backloga

- **Prioritet:** 1 (nužno), 2 (važno), 3 (poželjno).
- **Procjena:** S (do 2 sata), M (2–6 sati), L (više od 6 sati).
- **Status:** nije počelo / u izradi / gotovo.

Stavke su poredane prema prioritetu. Oznaku stavke pišemo na početku commit poruke, npr. `B05: konfigurabilni slot engine`.

---

## B00 - Stvaranje repozitorija, početna dokumentacija

- **Prioritet:** 1
- **Procjena**: S
- **Status:** gotovo
- **Bilješke:** Naknadno uređivano, izglačani svi inicijalni propusti


## B01 — Kostur projekta: prozor i glavni izbornik

- **Prioritet:** 1
- **Procjena:** S
- **Status:** gotovo
- **Kako demonstrirati:** Pokrenuti aplikaciju pomoću CMake builda. Otvara se prozor s naslovom „Casino” i glavnim izbornikom s gumbima Slotovi, Blackjack i Rulet. Prozor se zatvara tipkom Esc ili klikom na X bez rušenja programa.
- **Bilješke:** Početni projektni kostur koristi Raylib 6.2. Prozorom se upravlja pomoću RAII klase Window koja u konstruktoru inicijalizira, a u destruktoru oslobađa Raylib prozor. Projekt koristi C++17 i CMake FetchContent za dohvat Rayliba.

## B02 — Novčanik (Wallet) i prikaz stanja

- **Prioritet:** 1
- **Procjena:** S
- **Status:** nije počelo
- **Kako demonstrirati:** Pri pokretanju aplikacije igrač ima 1000 kovanica. Stanje je vidljivo u korisničkom sučelju. Privremenim testnim akcijama moguće je povećati i smanjiti stanje. Pokušaj oduzimanja više kovanica nego što ih igrač posjeduje ne mijenja stanje novčanika.
- **Bilješke:** Wallet je čista C++ logika, neovisna o Raylibu. Omogućuje dohvat stanja, provjeru raspoloživih sredstava, povlačenje i dodavanje kovanica. Wallet je dio PlayerSession objekta i zajednički ga koriste sve igre. Početno stanje iznosi 1000 kovanica.

## B03 — GameManager, PlayerSession i navigacija između zaslona

- **Prioritet:** 1
- **Procjena:** M
- **Status:** nije počelo
- **Kako demonstrirati:** Pokretanjem aplikacije prikazuje se GamePickerScreen. Odabirom igre otvara se odgovarajući zaslon. Povratkom u glavni izbornik moguće je odabrati drugu igru, pri čemu stanje PlayerSession objekta i novčanika ostaje nepromijenjeno.
- **Bilješke:** GameManager upravlja aktivnim zaslonom i posjeduje PlayerSession objekt. IGameScreen je zajedničko apstraktno sučelje grafičkih zaslona. GamePickerScreen, SlotScreen, BlackjackScreen i RouletteScreen implementiraju IGameScreen. GameManager upravlja životnim vijekom trenutačnog zaslona pomoću odgovarajućeg pametnog pokazivača. PlayerSession predstavlja stanje igrača tijekom trenutačne sesije. Ne koristi se zasebna klasa Scene niti se grafički zasloni spajaju s logikom enginea.

## B04 — Zajedničko upravljanje ulozima i povezivanje igara s PlayerSession

- **Prioritet:** 1
- **Procjena:** M
- **Status:** nije počelo
- **Kako demonstrirati:** U zaslonu igre moguće je odabrati i promijeniti ulog. Ulog se ne može postaviti ispod minimalne vrijednosti ni iznad raspoloživog stanja novčanika. Pokretanjem runde odgovarajući iznos oduzima se iz zajedničkog novčanika, a nakon završetka runde isplaćuje se pripadajući dobitak. Isti postupak radi u svim igrama.
- **Bilješke:** PlayerSession pruža pristup zajedničkom Wallet objektu. SlotEngine, BlackjackEngine i RouletteEngine obračunavaju rezultate svojih igara, dok pripadajući zasloni povezuju rezultate s korisničkim sučeljem i PlayerSession objektom. Pravila upravljanja ulozima i novčanikom ne smiju biti duplicirana u pojedinim igrama. Ne uvodi se zasebna klasa Casino ni apstraktna klasa CasinoGame.

## B05 — Slotovi: konfigurabilni engine i logika igre

- **Prioritet:** 1
- **Procjena:** L
- **Status:** nije počelo
- **Kako demonstrirati:** Pokrenuti testove koji izvršavaju više spinova i provjeravaju rezultate i isplate prema konfiguraciji. Isti SlotEngine mora moći pokrenuti više različitih slot igara s različitim brojem koluta, simbolima, raspodjelom simbola i pravilima isplate, bez izmjene implementacije enginea.
- **Bilješke:** Implementirati jedan zajednički SlotEngine, bez zasebnog backenda za svaki slot. SlotEngine je neovisan o Raylibu. Osnovne klase i strukture uključuju Symbol, ReelStrip, SlotConfig, SlotEngine i SpinResult. SlotConfig određuje broj koluta, simbole i njihovu raspodjelu, isplatne linije, tablicu isplata i posebna pravila igre. Slučajno generiranje koristi std::mt19937. Podržati konfigurabilne Wild i Scatter simbole te mogućnost posebnih jackpot pravila. Engine mora podržavati različite konfiguracije bez hardkodiranja pravila pojedinih slot igara.

## B06 — Slotovi: univerzalni grafički prikaz, koluti i vrtnja

- **Prioritet:** 1
- **Procjena:** L
- **Status:** nije počelo
- **Kako demonstrirati:** Iz glavnog izbornika odabrati slot igru. Klikom na gumb „Zavrti” ili pritiskom razmaknice pokreće se animacija koluta koji se zaustavljaju prema rezultatima dobivenima iz SlotEnginea. Na kraju se prikazuju simboli, rezultat, dobitak ili gubitak i novo stanje žetona. Moguće je odabrati različite slot igre koje koriste isti grafički sustav, ali imaju različite konfiguracije i vizualne teme. Nakon ove stavke postoji prva potpuno igriva slot igra.
- **Bilješke:** Implementirati SlotScreen kao univerzalni grafički prikaz koji koristi SlotEngine i odabrani SlotConfig. Grafički prikaz mora biti odvojen od logike vrtnje i izračuna isplata. Podržati konfigurabilan broj koluta i redova simbola, prikaz isplatnih linija i dobitnih kombinacija. Animacija mora prikazivati pojedinačno zaustavljanje koluta. Različite slot igre koriste isti frontend, a razlikuju se konfiguracijom i grafičkim resursima. Cilj je implementirati približno 5–10 različitih slot igara kroz konfiguracije, koristeći jedan zajednički SlotEngine i univerzalni SlotScreen.

## B07 — Karte i špil

- **Prioritet:** 1
- **Procjena:** M
- **Status:** nije počelo
- **Kako demonstrirati:** Testni zaslon prikazuje špil od 52 karte. Miješanjem špila i izvlačenjem karata moguće je izvući svih 52 karte. Nakon pražnjenja špila pokušaj izvlačenja ne ruši program, nego se pravilno obrađuje.
- **Bilješke:** Implementirati klase Card, Deck i Hand. Deck koristi std::shuffle za miješanje i omogućuje izvlačenje karata. Hand predstavlja skup karata igrača ili djelitelja. Logika karata ne ovisi o Raylibu.

## B08 — Blackjack: logika igre

- **Prioritet:** 1
- **Procjena:** L
- **Status:** nije počelo
- **Kako demonstrirati:** Odigrati blackjack rundu. Igrač može vući kartu ili stati. As vrijedi 1 ili 11, brojčane karte imaju svoju vrijednost, a figure vrijede 10. Prelazak iznad 21 znači gubitak runde. Djelitelj vuče karte do najmanje 17. Pobjeda, blackjack i neriješen rezultat moraju proizvesti ispravne isplate.
- **Bilješke:** BlackjackEngine upravlja logikom blackjacka i koristi Deck te dvije Hand instance (igrač i djelitelj). BlackjackScreen upravlja prikazom i interakcijom s igračem. Jedna djeliteljeva karta ostaje skrivena do završetka poteza igrača. Početne isplate: pobjeda 2× ulog, blackjack 2,5× ulog, neriješeno vraća ulog. Multiplikatori označavaju ukupnu isplatu uključujući vraćeni ulog.

## B09 — Blackjack: grafički prikaz i kontrole

- **Prioritet:** 1
- **Procjena:** M
- **Status:** nije počelo
- **Kako demonstrirati:** Iz glavnog izbornika otvoriti Blackjack. Igrač bira ulog, pokreće dijeljenje karata, vidi svoje karte i djeliteljevu otvorenu kartu. Gumbi „Vuci” i „Stani” rade. Nakon završetka poteza djelitelj otkriva skrivenu kartu i odigrava svoj potez. Prikazuje se ishod runde i ažurirano stanje žetona.
- **Bilješke:** BlackjackScreen implementira IGameScreen i kompozicijski posjeduje BlackjackEngine. Nakon svake runde dostupan je gumb „Nova runda”. Zaslon koristi zajednički PlayerSession i Wallet.

## B10 — Kraj igre kad nestane žetona i nova sesija

- **Prioritet:** 2
- **Procjena:** S
- **Status:** nije počelo
- **Kako demonstrirati:** Izgubiti sve raspoložive žetone. Pojavljuje se poruka „Ostali ste bez žetona” i mogućnost pokretanja nove sesije. Nakon odabira nove sesije novčanik se postavlja na početnih 1000 žetona.
- **Bilješke:** Stanje igrača ne sprema se trajno. Svako novo pokretanje aplikacije stvara novi PlayerSession s početnih 1000 žetona. Pokretanje nove sesije unutar aplikacije također stvara novo stanje igrača.

## B11 — Europski rulet: logika igre

- **Prioritet:** 2
- **Procjena:** M
- **Status:** nije počelo
- **Kako demonstrirati:** Testirati izvlačenje brojeva od 0 do 36 i različite vrste oklada. Crveno/crno i parno/neparno moraju ispravno obračunati dobitak, kao i oklada na pojedinačni broj. Nula mora imati ispravnu posebnu obradu.
- **Bilješke:** Implementirati europski rulet s jednim zelenim poljem (0), bez dvostruke nule. RouletteEngine upravlja logikom ruleta. RouletteScreen koristi RouletteEngine i zajednički PlayerSession. Boje brojeva određuju se prema standardnoj tablici europskog ruleta. Podržati oklade na crveno, crno, parno, neparno i pojedinačni broj od 0 do 36. Logika ne ovisi o Raylibu.

## B12 — Europski rulet: grafički prikaz i kontrole

- **Prioritet:** 2
- **Procjena:** L
- **Status:** nije počelo
- **Kako demonstrirati:** Iz glavnog izbornika otvoriti europski rulet. Igrač odabire vrstu oklade i iznos uloga te pokreće vrtnju. Prikazuje se animacija kotača, izvučeni broj, njegova boja i rezultat oklade. Stanje novčanika ažurira se prema rezultatu.
- **Bilješke:** RouletteScreen implementira IGameScreen i kompozicijski posjeduje RouletteEngine. Grafički prikaz mora odgovarati pravilima europskog ruleta i koristiti zajednički PlayerSession i Wallet.

## B14 — Zvukovi

- **Prioritet:** 3
- **Procjena:** M
- **Status:** nije počelo
- **Kako demonstrirati:** Čuje se zvuk vrtnje i dobitka u slotovima te zvuk dijeljenja karata u blackjacku. Tipka M uključuje i isključuje zvuk.
- **Bilješke:** Zvukovi su u RAII klasi Sound koja u destruktoru oslobađa Raylib resurs. Kopiranje resursa je zabranjeno. Zvukovi ne smiju utjecati na logiku igara.

## B15 — Slike (teksture) za simbole i karte

- **Prioritet:** 3
- **Procjena:** L
- **Status:** nije počelo
- **Kako demonstrirati:** U slotovima se prikazuju slike simbola, a u blackjacku slike karata. Igra se ispravno pokreće i kada se pokrene iz drugog radnog direktorija, odnosno putanje do grafičkih resursa rade.
- **Bilješke:** Pripremiti najmanje 30 različitih grafičkih resursa simbola za slot igre, uz potrebne teksture za karte i ostale grafičke elemente. Implementirati RAII klasu Texture. Teksture koje se koriste na više mjesta mogu se dijeliti preko std::shared_ptr. Putanje do resursa moraju biti pouzdano riješene.

## B16 — Blackjack: double down

- **Prioritet:** 3
- **Procjena:** S
- **Status:** nije počelo
- **Kako demonstrirati:** Nakon početne podjele igrač odabire „Udvostruči”. Ulog se udvostručuje, igrač dobiva točno jednu dodatnu kartu i njegov potez završava. Opcija nije dostupna ako igrač nema dovoljno žetona.
- **Bilješke:** Double Down mora koristiti zajednički PlayerSession i Wallet te postojeći BlackjackEngine. Dodatna oklada mora biti pravilno oduzeta iz novčanika.
