# Solo Leveling // Rendszer Interfész (C++ / raylib)

A `sdc1/System` SCP-s Rendszer projektjének mintájára készült, anime témájú – alapból **Solo Leveling** – asztali „Rendszer” felület C++-ban, raylib segítségével.

## Funkciók

- **Bejelentkezés (username / password)**: a program induláskor egy Solo Leveling stílusú belépőpanelt mutat. Alapértelmezett fiók: `sungjinwoo` / `shadow123`. Új fiók a **REGISZTRÁCIÓ** gombbal hozható létre (3–24 karakteres név: betű, szám, `_`, `-`, `.`; legalább 4 karakteres jelszó). A fiókok a `users.tsv` fájlban tárolódnak (jelszó-hashhel, FNV-1a 64 bit + fix só). Belépés után `F10`-zel lehet kijelentkezni.
- **Játékos állapotlap**: szint, osztály (E-rangú vadász → Árnyék Monarcha), XP sáv, 5 osztható stat (STR / AGI / SEN / VIT / INT), ebből számolt Életerő, Mana, Támadóerő, Védelem, Sebesség, Kritikus esély, Mana regen.
- **Játékosok / Bounty**: új **JÁTÉKOSOK** fül a Friend / Enemy / Nemesis / Bot kategóriákkal. Minden játékoshoz tartozik rang, szint, státusz, leírás, képességek és **Bounty** érték (`₩`). A kategóriák között bal/jobb nyíllal lehet váltani, a lista kereshető és görgethető; a fejlécben a szűrt lista összesített bounty-ja, a főoldalon a kitűzött (Enemy + Nemesis) bounty látszik. Az adatok a `players.tsv` fájlból töltődnek (20 minta játékos: 6 Friend, 4 Enemy, 5 Nemesis, 5 Bot).
- **Küldetések / Kapuk**: 12 Solo Leveling ihletésű küldetés (E-rangú kaputól a Jeju-szigeten át a végső csatáig). Teljesítésért XP és stat pont jár, az XP-ből szintlépés és további +3 pont. Szintlépésnél Rendszer-üzenet (toast) jelenik meg.
- **Anime adatbázis (1051 bejegyzés)**: az `anime_archive.tsv` 51 kézzel írt bejegyzése (árnyak, vadászok, szörnyek, monarchák, világ elemek, 10 manga), valamint az `anime_manga_1000.txt` 1000 tételes anime + manga listája. Utóbbi három kategóriába rendezve jelenik meg: **ANIMÉK – MANGA ALAPÚ** (882), **ANIMÉK – EREDETI** (92), **ANIMÉK – EGYÉB FORRÁS** (26). Kereséssel (cím, kód, év, forrás), kategóriaszűréssel, görgethető listával és részletes adatlappal (év, státusz, manga forrás) böngészhető.
- **Dungeonok / Kapuk (lista + élő időzítő)**: a **DUNGEON** fülön a 30 dungeon listája látható élő állapottal (**NYITVA / KÖZELGŐ / ZÁRVA**), és minden kapunál: rang, mióta van nyitva (megnyílás időpontja), mikor zár, eltelt idő, zárásig hátralévő idő, folyamatjelző sáv, valamint az ellenfelek listája rangokkal és darabszámmal. A kiválasztott dungeon szerkeszthető (**SZERKESZTÉS** / `E`): név, rang, nyitás percekben (+ már nyitva / - még nyitva lesz), időtartam és ellenfelek; mentés a `dungeons.tsv` fájlba. **ÚJRAINDÍTÁS** (`R`) és **ZÁRÁS** (`C`) gomb is van.
- **Kasztok (1000 class)**: a **KASZTOK** ablak (`K` billentyű vagy az állapotlapon az `OSZTÁLY:` sorra kattintva) 1000 kasztot tartalmaz: 20 archetípus × 10 elem × 5 fokozat (Kezdő, Haladó, Mester, Nagymester, Legendás). Minden kaszthoz tartozik kód (`CL-0001`–`CL-1000`), archetípus, elem, ritkaság (KÖZÖNSÉGES / RITKA / EPIKUS / LEGENDÁS / MITIKUS), szükséges szint (1 / 3 / 5 / 8 / 12), stat bónusz és leírás. Kereséssel és archetípus-szűrővel böngészhető; a kiválasztott kaszt az `OSZTÁLY:` mezőben jelenik meg, bónuszai pedig hozzáadódnak a statokhoz és a harci értékekhez (Életerő, Mana, Támadás stb.). A szinthez nem elérhető kasztok zároltak („MÉG ZÁRT”). Az adatok a `classes.tsv` fájlból töltődnek.
- **Párbaj / PVP kihívások**: a **PÁRBAJ** ablak (`D` billentyű, vagy a JÁTÉKOSOK ablak **PÁRBAJ** gombja) segítségével egymást lehet párbajra hívni. Kiválasztható vagy beírható a kihívott neve, elküldhető a kihívás a saját harci statjaiddal (szint, kaszt, támadás, védelem, életerő, sebesség, kritikus esély). A beérkező kihívások elfogadhatók / elutasíthatók, a saját kihívás visszavonható. Elfogadáskor a szerver kiszámolja mindkét fél erejét (`Támadás×2 + Védelem + Életerő/5 + Sebesség + Kritikus×3 + Szint×10`), és hirdet győztest; az eredmény és a legutóbbi párbaj kimenetele az ablakban látszik. Az adatok a beépített szerveren tárolódnak.
- **Pályagenerátor Google Maps polyline alapján**: a **PÁLYA GENERÁTOR** ablak (`G` billentyű, vagy a DUNGEONOK ablak **PÁLYA** gombja) egy Google Maps **encoded polyline** (`overview_polyline.points` a Directions API válaszából, vagy Google Maps útvonal export) dekódolásával generál vertex-pályát: kirajzolja a töréspontokat számozva (START / CÉL), kiszámolja a távolságot km-ben, listázza a vertexek koordinátáit, és `route.tsv` fájlba menthető. API-kulcs nem kell hozzá, a dekódolás helyben történik; alapértelmezett példa: Budapest, Andrássy út – Hősök tere.
- **Mentés / betöltés**: a játékos állapota (szint, XP, statok, arany, kaszt, teljesített kapuk, hátizsák-mennyiségek, felszerelés, petek/feladataik, árnyéksereg) automatikusan mentődik a `save.txt` fájlba 10 másodpercenként és kilépéskor, induláskor pedig betöltődik.
- **Felszerelés**: az INVENTORY ablakban a kiválasztott tárgy **FELSZERELÉS** / **LEVESZ** gombbal (`E`) felszerelhető a fegyver, páncél vagy kiegészítő slotba (Kiegészítő / Ékszer / Relikvia). A felszerelt tárgyak effect szövegéből kiolvasott bónuszok (Támadás, Védelem, Életerő, Mana, Erő, Ügyesség, Intelligencia, Kritikus esély, Sebesség) ténylegesen hozzáadódnak a statokhoz és a harci értékekhez; a felszerelt tárgy `FELSZERELVE` jelölést kap.
- **Árnyéksereg**: a **H** billentyűvel nyitható ablakban a teljesített küldetésekhez tartozó árnyékokat lehet kinyerni aranyért (pl. Goblin Árnyék, Igris, Beru, Antares Árnyék), szintet léptetni (max. 10. szint) vagy elengedni. Az árnyéksereg ereje passzívan növeli a Támadóerőt (+erő/10) és a Védelmet (+erő/20).
- **Piaci kereső**: a PIAC ablak jobb oldali kínálata szűrhető a `SZŰRŐ:` mezővel (`/` billentyű vagy klikk) név, típus, ritkaság vagy hatás alapján – 1111 tárgynál ez elég hasznos.
- **Barátok (add / remove friend)**: a **JÁTÉKOSOK** ablakban a kiválasztott játékosnál a **BARÁT HOZZÁADÁSA** / **BARÁT ELTÁVOLÍTÁSA** gombbal (`F` billentyű) kezelhető a barátlista. A barátok zölddel és `BARÁT` jelöléssel látszanak, a kategóriaváltóban külön **BARÁTAIM** szűrő van. A lista a `friends.txt` fájlban tárolódik.
- **Lobbi / klán meghívás**: a **LOBBI / KLÁN** ablak (`L` billentyű, vagy a JÁTÉKOSOK ablak **LOBBI / KLÁN** gombja) klán létrehozását, játékosok meghívását és a beérkező meghívások elfogadását / elutasítását teszi lehetővé. Megadható a **klán név**, látszik a vezér, a tagok listája, a saját tagság `[TAG]` jelölése; a vezér törlése az egész klánt megszünteti. Az adatok a beépített szerveren (`/api/lobbies`, `/api/invites`) tárolódnak, és az `embedded_server_db.txt` fájlban maradnak meg.
- **Pet / bot / farm bot / speckó feladatok**: a **PET / BOT / FARM** ablak (`P` billentyű, vagy az INVENTORY ablak **PET / BOT** gombja) petek, botok, farm botok és speckók létrehozását és feladatokkal való megbízását teszi lehetővé. Típusonként külön feladatok érhetők el (pl. Őrjárat, Kincs keresés, Piaci figyelő, XP gyűjtés, Arany farm, Tárgy farm, XP farm, Bounty vadászat, Boss farm, Klán erősítés). A feladat valós időben fut, folyamatjelző sávot mutat, majd **BESZEDÉS** gombbal (`SPACE`) a jutalom jóváíródik: arany (`₩`), tárgy a hátizsákba és/vagy XP (szintlépéssel, +3 stat ponttal). Maximum 12 pet / bot lehet.
- **Online piac / csere (beépített web API)**: a **PIAC** ablakból az **ONLINE PIAC** gombbal vagy `O` billentyűvel nyitható meg (főoldalról szintén `O`). A HTTP REST API és a weboldal **az alkalmazásba van beépítve** (`EmbeddedServer.h`): induláskor automatikusan elindul a `8080`-as porton (ha foglalt, akkor `8081`-en stb.), és a weboldal a `http://localhost:<port>/` címen érhető el. A `SZERVER:` mezőben átírható külső szerver címe is. Saját hátizsák-tárgyat ajánlhatsz fel egy katalógusbeli tárgyért cserébe, az aktív ajánlatokat böngészheted, elfogadhatod (`ELFOGADÁS` / `Enter`), vagy törölheted a sajátodat (`TÖRLÉS` / `Delete`). A feladott tárgy a csere idejére zárolva van; elfogadáskor a vevő megkapja a felajánlott tárgyat, az eladó pedig jóváírásként kapja meg a kért tárgyat (a `KAPCSOLÓDÁS` / `FRISSÍTÉS` begyűjti). A szerver (`server/trade_server.py`) egy weboldalt is kiszolgál az aktív ajánlatokkal.
- **Inventory és Piac / csere**: **INVENTORY** fül a hátizsákkal (tárgyak, darabszám, ritkaság, érték, leírás, hatás) és egyenleggel (`₩`). A **PIAC** fülön bal oldalon a hátizsák, jobb oldalon a piaci kínálat látható; **VÉTEL** (`V`), **ELADÁS** (`E`) és **CSERE** (`C`) műveletekkel. A csere a kiválasztott hátizsák-tárgyat cseréli a kiválasztott piaci tárgyra; ha az új tárgy drágább, a különbözetet az egyenlegből fizeti, ha olcsóbb, visszatéríti. Az adatok az `items.tsv` fájlból töltődnek (1111 tárgy).
- **Képernyő mód**: ablakos 1200×900, Full HD 1920×1080, teljes képernyő (F11), szabad átméretezés.
- Virtuális 800×600-as UI 2× rendereléssel, élesített DejaVuSans betűtípusokkal (magyar karakterekkel).

## Vezérlés

| Művelet | Leírás |
|---|---|
| `Q / W / E / R / T` | Stat pontok elosztása (STR / AGI / SEN / VIT / INT) |
| `+` gombok | Ugyanaz egérrel |
| `Tab` (belépésnél) | Mező váltás felhasználónév / jelszó között |
| `Enter` (belépésnél) | Belépés |
| `F10` | Kijelentkezés (vissza a belépőpanelre) |
| `KÜLDETÉSEK` | Kapuk / küldetések ablak |
| `ADATBÁZIS` | Anime adatbázis böngészése |
| `DUNGEON` | Dungeonok / kapuk listája, élő időzítőkkel és szerkesztővel |
| `INVENTORY` | Hátizsák és tárgy részletek |
| `PIAC` | Piac / csere (vétel, eladás, tárgycsere) |
| `O` vagy `ONLINE PIAC` | Online piac / csere a web API szerverrel |
| `L` vagy `LOBBI / KLÁN` | Lobbi / klán létrehozása, meghívás, csatlakozás |
| `P` vagy `PET / BOT` | Pet / bot / farm / speckó feladatok |
| `F` (JÁTÉKOSOK ablakban) | Barát hozzáadása / eltávolítása |
| `H` | Árnyéksereg ablak |
| `D` | Párbaj / PVP kihívások ablak |
| `G` | Pályagenerátor (Google Maps polyline) |
| `E` (INVENTORY ablakban) | Tárgy felszerelése / levétele |
| `K` vagy `OSZTÁLY:` klikk | Kasztok ablak (1000 class) |
| `KÉPERNYŐ` | Ablakmódok |
| `F11` | Teljes képernyő / ablakos váltás |
| `ESC` | Kilépés (raylib alap) |

Az adatbázisban: egérrel tallózás, `FEL/LE` választás, `/` keresés, `BAL/JOBB` nyíl kategóriaváltás, görgő görgetés, scrollbar húzható.

Dungeonok ablakban: `FEL/LE` választás, `E` szerkesztés, `R` újraindítás, `C` zárás. Szerkesztéskor: `Tab` következő mező, `Enter` mentés, `Esc` mégse.

Piacon: `Tab` lista váltás (hátizsák / piac), `FEL/LE` választás, `V` vétel, `E` eladás, `C` csere; a gombok egérrel is működnek.

Kasztok ablakban: egérrel tallózás, `FEL/LE` választás, `/` keresés, `BAL/JOBB` nyíl archetípus-váltás, `ENTER` vagy a **KASZT KIVÁLASZTÁSA** gomb a kiválasztáshoz.

Lobby / klán ablakban: `Tab` panel váltás (lobbik / játékosok / meghívások), `FEL/LE` választás, `Enter` meghívás vagy meghívás elfogadása, `Delete` meghívás elutasítása, `F5` frissítés; a `KLÁN NÉV:` mezőbe írva és `Enter`-rel klán hozható létre.

Pet / bot ablakban: `Tab` panel váltás (pet / bot lista és feladat lista), `FEL/LE` választás, `Enter` feladat indítása, `SPACE` jutalom beszedése; a felső sorban típus (`PET`, `BOT`, `FARM BOT`, `SPECKÓ`) és név megadásával új hozható létre.

Árnyéksereg ablakban: `Tab` panel váltás (kinyerhető árnyak / árnyéksereg), `FEL/LE` választás, `Enter` kinyerés vagy szintlépés, `Delete` elengedés.

Felszerelés (INVENTORY): `E` vagy a **FELSZERELÉS / LEVESZ** gomb a kiválasztott tárgyat a megfelelő slotba teszi / leveszi.

Online piacon: `Tab` panel váltás (hátizsák / katalógus / ajánlatok), `FEL/LE` választás, `Enter` ajánlat feladása vagy elfogadás, `Delete` saját ajánlat törlése, `F5` frissítés; a `SZERVER:` mezőre kattintva átírható a szerver URL (Enter: mentés és kapcsolódás).

## Fordítás és futtatás

Szükséges: `g++` (C++17), raylib fejlesztői fájlok (`libraylib`, `raylib.h`).

```bash
cd /home/mart/sdc1/AnimeSystem
make
./anime_system
```

Önálló teszt (ablak nélkül, adatbázis + küldetéslogika ellenőrzése):

```bash
make selftest
# vagy: ./anime_system --selftest
```

A program indításkor az futtatható állomány könyvtárába lép, így más munkakönyvtárból is megtalálja az `anime_archive.tsv`, `anime_manga_1000.txt`, `players.tsv`, `dungeons.tsv`, `items.tsv`, `classes.tsv`, `users.tsv` és betűtípus fájlokat.

Első indításkor, ha a `users.tsv` nem létezik, a program automatikusan létrehozza az alapértelmezett `sungjinwoo` / `shadow123` fiókkal.

## Fájlok

| Fájl | Tartalom |
|---|---|
| `main.cpp` | Belépési pont, stat hotkey-ek, `--selftest` |
| `AnimeData.h` | `GateQuest`, `AnimeEntry`, `PlayerEntry`, `DungeonEntry`, `ItemEntry`, `ClassEntry`, `SystemState` (XP, szintek, statok, játékosok, dungeonok, tárgyak, piac, kasztok, betöltés) |
| `AnimeUI.h` | Teljes raylib UI (bejelentkezés, állapotlap, játékosok, küldetések, adatbázis, dungeonok, inventory, piac, kasztok, képernyő) |
| `Auth.h` | `UserStore`, jelszó-hash, regisztráció és hitelesítés |
| `PlatformIO.h` | Fájlolvasás/írás a raylib-en át (Android asset + belső tárhely) |
| `TradeClient.h` | HTTP kliens és Online Piac / Lobbi / Párbaj API hívások (POSIX socket, JSON feldolgozás) |
| `RouteGenerator.h` | Google Maps encoded polyline dekódoló, távolságszámítás és alap példaútvonal |
| `EmbeddedServer.h` | Beépített HTTP szerver: Online Piac + Lobbi + Párbaj API és weboldal (POSIX socket + szál) |
| `DungeonScript.h` | Régi turtle-script motor (legacy, a felület már nem használja) |
| `anime_archive.tsv` | Adatbázis (tabbal elválasztott, 7 oszlop; 51 bejegyzés) |
| `players.tsv` | Játékosok (8 oszlop: kategória, név, rang, szint, bounty, státusz, leírás, képességek) |
| `users.tsv` | Felhasználók (`felhasználónév<TAB>jelszó-hash`) |
| `save.txt` | Automatikus játékmentés (helyi, nem része a repónak) |
| `anime_manga_1000.txt` | 1000 tételes anime + manga lista (az eredeti `/home/mart/anime_manga_1000.txt` másolata) |
| `gate.scr` | Régi kapu térkép script (legacy) |
| `dungeons.tsv` | Dungeonok / kapuk (7 oszlop, 30 kapu: kód, név, rang, nyitás percekben, időtartam perc, ellenfelek, leírás) |
| `items.tsv` | Tárgyak és piac (8 oszlop, 1111 tárgy: kód, név, típus, ritkaság, ár, darab, leírás, hatás) |
| `classes.tsv` | 1000 kaszt (12 oszlop: kód, név, archetípus, elem, ritkaság, szint, 5 stat bónusz, leírás) |
| `DejaVuSans*.ttf` | Betűtípusok |
| `Makefile` | Build, futtatás, selftest |

## Adatbázis bővítése más animékkel

Az `anime_archive.tsv` sorai tabulátorral elválasztott 7 mezőt tartalmaznak:

```
kategória<TAB>kód<TAB>név<TAB>rang<TAB>státusz<TAB>leírás<TAB>képességek
```

Példa:

```
VADÁSZOK	HU-001	Sung Jinwoo	E-rang → S-rang	Főhős	A világ leggyengébb E-rangú vadásza...	Rendszer, Árnyék kivonás, Felszívás
```

Új kategória (pl. más anime neve vagy `DEMON SLAYER`) egyszerűen felvéve automatikusan megjelenik a kategóriaváltóban. A kódokat érdemes rövidre venni (pl. `SH-001`), mert a listában 108 px széles a kód oszlopa.

## Játékosok és Bounty (`players.tsv`)

A `players.tsv` sorai tabulátorral elválasztott 8 mezőt tartalmaznak:

```
kategória<TAB>név<TAB>rang<TAB>szint<TAB>bounty<TAB>státusz<TAB>leírás<TAB>képességek
```

A használt kategóriák: `FRIEND`, `ENEMY`, `NEMESIS`, `BOT`. Új kategória felvétele esetén az automatikusan megjelenik a kategóriaváltóban. A bounty érték egész szám (a felületen ezres tagolással, `₩` jellel jelenik meg); példa:

```
ENEMY	Hwang Dongsoo	S-rang	79	125000	Ellenséges	Hwang Dongsuk bátyja...	Óriási erő, Pusztító ököl, Gyűlölet aura
```

## Anime + manga 1000 lista (`anime_manga_1000.txt`)

A program induláskor az `anime_archive.tsv` után beolvassa az `anime_manga_1000.txt` fájlt is. A várt sorformátum:

```
   1. Dragon Ball (1986) — Manga: Dragon Ball (Akira Toriyama)
```

A feldolgozó a sorszámból `AN-0001` formájú kódot, a címből és évből címet/évet, a `Manga:` utáni részből pedig forrást készít:
- ha a forrás nem `nincs`-sel kezdődik → `ANIMÉK – MANGA ALAPÚ`, státusz: `Manga alapú`
- ha `nincs` és tartalmazza az `eredeti anime` szöveget → `ANIMÉK – EREDETI`, státusz: `Eredeti anime`
- minden más `nincs (...)` → `ANIMÉK – EGYÉB FORRÁS`, státusz: `Egyéb forrás`

A részletes adatlap ezeknél `ÉV:` és `[FORRÁS]` mezőket mutat. Ha frissíteni szeretnéd a listát, írd felül a projekt mappájában lévő `anime_manga_1000.txt` fájlt.

## Dungeonok / kapuk (`dungeons.tsv`)

A `dungeons.tsv` 30 dungeon / kapu variánst tartalmaz, soronként tabulátorral elválasztott 7 mezővel:

```
kód<TAB>név<TAB>rang<TAB>nyitás_perccel_ezelőtt<TAB>időtartam_perc<TAB>ellenfelek<TAB>leírás
```

- A `nyitás_perccel_ezelőtt` értelmezése: pozitív szám = már ennyi perce nyitva van; negatív szám = ennyi perc múlva fog nyílni; `0` = most nyílik.
- Az időzítők induláskor az aktuális időhöz igazodnak, és valós időben ketyegnek (NYITVA / KÖZELGŐ / ZÁRVA állapot, megnyílás és zárás órája, eltelt és hátralévő idő).
- Az `ellenfelek` mezőt pontosvessző választja el, például: `Goblin felderítő (E) x10; Goblin harcos (E) x4; Hobgoblin (E) x1`.
- Szerkesztéskor a program visszaírja a `dungeons.tsv` fájlt.

## Inventory és piac (`items.tsv`)

Az `items.tsv` 1111 tárgyat tartalmaz, soronként 8 mezővel:

```
kód<TAB>név<TAB>típus<TAB>ritkaság<TAB>ár<TAB>darab<TAB>leírás<TAB>hatás
```

A `darab` a hátizsákban lévő mennyiség (0 = nincs a hátizsákban, de a piacon elérhető). A kezdő egyenleg 300 000 ₩. A vétel/eladás/csere a program futása alatt módosítja a mennyiségeket és az egyenleget; újraindításkor az `items.tsv`-ben lévő állapot töltődik be.

## Kasztok (`classes.tsv`)

A `classes.tsv` 1000 sort tartalmaz, soronként 12 tabulátorral elválasztott mezővel:

```
kód<TAB>név<TAB>archetípus<TAB>elem<TAB>ritkaság<TAB>szükséges_szint<TAB>STR<TAB>AGI<TAB>SEN<TAB>VIT<TAB>INT<TAB>leírás
```

- 20 archetípus (Harcos, Kardmester, Pajzsharcos, Berserker, Lovag, Sötét Lovag, Tolvaj, Orgyilkos, Árnyékvadász, Íjász, Mágus, Nekromanta, Idéző, Szerzetes, Sárkánylovas, Vadász, Bárd, Gyógyító, Gépmester, Démonvadász)
- 10 elem (Tűz, Jég, Villám, Árnyék, Fény, Vér, Méreg, Szél, Föld, Kristály)
- 5 fokozat: Kezdő (KÖZÖNSÉGES, 1. szint), Haladó (RITKA, 3.), Mester (EPIKUS, 5.), Nagymester (LEGENDÁS, 8.), Legendás (MITIKUS, 12.)
- A kaszt bónusza az archetípus és az elem alapbónuszának összege szorozva a fokozat számával (1–5), és hozzáadódik a játékos statjaihoz, amíg az a kaszt aktív.
- Példa: `CL-0068	Árnyék Kardmester – Mester	Kardmester	Árnyék	EPIKUS	5	6	6	3	0	0	...`

A kiválasztott kaszt az állapotlapon az `OSZTÁLY:` sorban látszik; a `classes.tsv` szerkesztésével vagy bővítésével a kasztlista módosítható.
# System

## Android APK fordítása

A projekt Androidra (`arm64-v8a`) a gyökérkönyvtárban lévő scripttel fordítható:

```bash
cd /home/mart/sdc1/AnimeSystem
./build_android.sh
# eredmény: SoloSystem.apk
adb install -r SoloSystem.apk
```

A script a raylibet CMake + NDK toolchain segítségével statikus könyvtárként fordítja Androidra, majd `libmain.so`-t készít, az adatfájlokat és betűtípusokat az APK `assets/` mappájába csomagolja, végül `aapt2` + `zipalign` + `apksigner` segítségével aláírt APK-t állít elő. Nem kell hozzá Android Studio vagy Gradle.

Szükséges:
- Android NDK (r25b vagy újabb) – `ANDROID_NDK` / `ANDROID_NDK_HOME`, vagy automatikusan megtalálja a `/var/tmp/scp-build/.../android-ndk-r25b` helyen
- Android SDK `platforms/android-33/android.jar` és `build-tools` (`aapt2`, `zipalign`, `apksigner`)
- `cmake`, `python3`, `keytool` (JDK)
- raylib 6.x forrás (`../raylib`, vagy `RAYLIB_PATH=/útvonal/raylib`)

Ha az eszközök máshol vannak:

```bash
ANDROID_NDK=/útvonal/android-ndk \
ANDROID_SDK=/útvonal/android-sdk \
ANDROID_BUILD_TOOLS=/útvonal/build-tools/36.1.0 \
RAYLIB_PATH=/útvonal/raylib \
./build_android.sh
```

További részletek: `android/README.md`.

Android-specifikus dolgok:
- `main.cpp` Androidon nem vált könyvtárat; az adatfájlok és betűtípusok az APK `assets/` mappájából töltődnek (raylib `__wrap_fopen` + `LoadFileText`).
- A `users.tsv` és `dungeons.tsv` mentése Androidon az alkalmazás belső tárhelyére történik.
- A belépőpanelen az **ALAP FIÓK** gombbal érintőképernyőn is be lehet lépni (`sungjinwoo` / `shadow123`) – Androidon a raylib NativeActivity nem nyit automatikusan virtuális billentyűzetet a szövegmezőkhöz.
- Az APK alapból `arm64-v8a` ABI-ra készül; más ABI-hoz állítsd az `ANDROID_ABI` változót (pl. `armeabi-v7a`, `x86_64`).

## Online piac / csere szerver (beépített)

A piac, a lobbik és a hozzá tartozó weboldal **alapból az alkalmazáson belül fut** (`EmbeddedServer.h`), nem kell külön szervert indítani:

- Az app indulásakor elindul a `0.0.0.0:8080` címen (ha foglalt, akkor `8081`, `8082`, ...).
- A weboldal és API: `http://localhost:<port>/` – az Online Piac és a Lobbi ablak fejlécében látszik a `BEÉPÍTETT SZERVER: <port>` felirat.
- Az Online Piac / Lobbi ablak megnyitásakor az app automatikusan kapcsolódik a beépített szerverhez, ha a szerver URL helyi (`127.0.0.1` / `localhost`).
- Az adatok az `embedded_server_db.txt` fájlban maradnak meg.
- Más eszközök (pl. telefon, másik PC) a gépen futó app felé a `http://<gép LAN IP-je>:<port>/` címen kapcsolódhatnak, ha a tűzfal engedi.

Opcionális külső szerver (`server/trade_server.py`, csak Python standard library kell hozzá) is használható:

```bash
cd /home/mart/sdc1/AnimeSystem
python3 server/trade_server.py
# más port: TRADE_PORT=9090 python3 server/trade_server.py
```

- Weboldal: `http://localhost:8080/` (aktív ajánlatok és klánok táblázata, 5 másodpercenként frissül)
- API státusz: `http://localhost:8080/api/status`
- Az adatok: `server/trade_db.json` (a `TRADE_DB` env változóval átírható)

### API végpontok

| Módszer | Végpont | Leírás |
|---|---|---|
| GET | `/api/status` | szerver állapota, aktív ajánlatok és függő jóváírások száma |
| GET | `/api/items` | tárgykatalógus az `items.tsv`-ből |
| GET | `/api/listings` | aktív ajánlatok (`?all=1` az összes) |
| POST | `/api/listings` | új ajánlat: `{"seller":"név","have_code":"IT-003","have_qty":1,"want_code":"IT-007","want_qty":1}` |
| POST | `/api/listings/<id>/accept` | ajánlat elfogadása: `{"buyer":"név"}` – a vevő megkapja a felajánlott tárgyat, az eladó jóváírást kap a kért tárgyból |
| POST | `/api/listings/<id>/cancel` | saját ajánlat törlése: `{"user":"név"}` |
| GET | `/api/claims?user=név` | függő jóváírások lekérése |
| POST | `/api/claims/collect` | jóváírások begyűjtése: `{"user":"név"}` |

### Kliens beállítása

- Asztali gépen és Androidon alapból a beépített szerver fut, az app automatikusan a helyi (`127.0.0.1`) szerverhez kapcsolódik; a `server.txt` / `server_url.txt` alapértéke `http://127.0.0.1:8080`.
- Ha külső szerverhez (pl. gépen futó Python szerverhez) akarsz kapcsolódni telefonról, írd át a `server.txt`-t a gép LAN IP-jére (pl. `http://192.168.1.50:8080`), vagy az appban a `SZERVER:` mezőt, majd csatlakozz. A telefon és a gép legyen ugyanazon a WiFi-n, és engedélyezd a portot a tűzfalon. Az app `INTERNET` engedélyt és cleartext HTTP-t használ.
- A szerver csak `http://` URL-t támogat (TLS nélkül); nyilvános internetes hosztinghoz tegyél elé HTTPS reverse proxyt, vagy használd LAN-on.
- Egy csere menete: az eladó felad egy ajánlatot (a tárgy zárolva lesz a hátizsákjában) → a vevőnek van a kért tárgyból és elfogadja → a vevő azonnal megkapja a felajánlott tárgyat → az eladó a következő `KAPCSOLÓDÁS` / `FRISSÍTÉS` alkalmával megkapja a kért tárgyat jóváírásként.

## Online lobbi / klán API

A beépített szerver (és az opcionális `server/trade_server.py`) a piac mellett lobbikat / klánokat és meghívásokat is kezel. A weboldal (`http://localhost:<port>/`, alapból `8080`) az aktív ajánlatokat és klánokat is listázza.

| Módszer | Végpont | Leírás |
|---|---|---|
| GET | `/api/lobbies` | lobbik / klánok listája (név, vezér, tagok) |
| POST | `/api/lobbies` | új klán: `{"name":"Árnyék Sereg","leader":"sungjinwoo"}` |
| POST | `/api/lobbies/<id>/invite` | meghívás: `{"from":"sungjinwoo","to":"Cha Hae-In"}` (csak tag hívhat) |
| GET | `/api/invites?user=név` | a felhasználó függő meghívásai |
| POST | `/api/invites/<id>/accept` | meghívás elfogadása: `{"user":"név"}` – a felhasználó bekerül a tagok közé |
| POST | `/api/invites/<id>/decline` | meghívás elutasítása: `{"user":"név"}` |
| POST | `/api/lobbies/<id>/leave` | kilépés: `{"user":"név"}`; ha a vezér lép ki, a klán törlődik |
| GET | `/api/duels?user=név` | a felhasználó függő (bejövő és kimenő) párbajkihívásai |
| GET | `/api/duels/results?user=név` | a felhasználó legutóbbi párbajeredményei |
| POST | `/api/duels` | párbajkihívás: `{"from":"név","to":"másik","from_level":5,"from_class":"...","from_attack":80,"from_defense":45,"from_hp":360,"from_speed":28,"from_crit":12}` |
| POST | `/api/duels/<id>/accept` | kihívás elfogadása a saját snapshotoddal; a szerver kiszámolja a győztest |
| POST | `/api/duels/<id>/decline` | kihívás elutasítása: `{"user":"név"}` |
| POST | `/api/duels/<id>/cancel` | saját kihívás visszavonása: `{"user":"név"}` |

A klán létrehozásához és a meghívások kezeléséhez ugyanaz a `SZERVER:` URL használatos, mint az Online Piaconál (`server.txt` / `server_url.txt`).

## Pet / bot / farm feladatok

A petek / botok / farm botok / speckók a program memóriájában élnek (alapból 4 minta: `Árnyékfarkas` PET, `Bánya Bot` BOT, `Farm Bot 01` FARM BOT, `Speckó Őrszem` SPECKÓ). Típusonként elérhető feladatok:

| Típus | Feladat | Idő | Jutalom |
|---|---|---|---|
| PET | Őrjárat | 30 mp | 2 500 ₩ + 40 XP |
| PET | Kincs keresés | 40 mp | 2× Gyógyfőzet |
| BOT | Piaci figyelő | 35 mp | 3 500 ₩ |
| BOT | XP gyűjtés | 40 mp | 80 XP |
| FARM BOT | Arany farm | 25 mp | 6 000 ₩ |
| FARM BOT | Tárgy farm | 35 mp | 2× Mana ital |
| FARM BOT | XP farm | 40 mp | 120 XP |
| SPECKÓ | Bounty vadászat | 45 mp | 30 000 ₩ |
| SPECKÓ | Boss farm | 60 mp | 1× Sárkány pikkely + 150 XP |
| SPECKÓ | Klán erősítés | 50 mp | 5 000 ₩ + 100 XP |

Egy pet / bot egyszerre egy feladaton dolgozik; a feladat befejezése után a **BESZEDÉS** gombbal (`SPACE`) vehető át a jutalom (a `MEGSZAKÍTÁS` gomb megszakítja a feladatot jutalom nélkül). A jutalom valóban módosítja a játékos állapotát: aranyegyenleg, hátizsák-mennyiségek és/vagy XP / szint.

## Mentés, felszerelés és árnyéksereg

- **Mentés**: `save.txt` (a beépített szerver `embedded_server_db.txt` fájlja külön kezeli a piacot / klánokat). A `save.txt` a szintet, XP-t, statokat, aranyat, aktív kasztot, kapuk állapotát, a birtokolt tárgyak mennyiségét, a felszerelt tárgyakat, a peteket és az árnyéksereget tartalmazza.
- **Felszerelés**: a felszerelt tárgyak effektjei a statokba és a harci értékekbe is beszámítanak (pl. IT-001 Kamish haragja: Támadás +120, Kritikus esély +15%). Egy tárgy felszerelése nem fogyasztja el azt; a slotból levéve a bónusz eltűnik.
- **Árnyéksereg**: a 12 küldetéshez (KAPU-01 … KAPU-12) 12 kinyerhető árnyék tartozik. Kinyerni csak a teljesített küldetés után, aranyért lehet; a szintlépés ára `rang-erő × (szint+1) × 50 ₩`. Az árnyékok összereje passzívan növeli a támadást és a védelmet, és megjelenik a főoldali harci statisztikákban is.

## Párbaj és Google Maps pályagenerátor

- **Párbaj**: a `D` billentyűvel (vagy a JÁTÉKOSOK ablak **PÁRBAJ** gombjával) nyitható ablak a beépített szerverhez kapcsolódik. A kihívás a pillanatnyi statjaidat tartalmazza; a kihívott fél elfogadásakor a szerver hasonló pillanatképet kér tőle, kiszámolja mindkét erőt (`Támadás×2 + Védelem + Életerő/5 + Sebesség + Kritikus×3 + Szint×10`), és eldönti a győztest (holtversénynél a nagyobb sebesség, majd a kihívó dönt). Az eredmény és a legutóbbi párbaj a jobb alsó dobozban jelenik meg. A kihívásokat a beépített szerver (és az opcionális Python szerver) tárolja.
- **Google Maps pálya**: a `G` billentyűvel (vagy a DUNGEONOK ablak **PÁLYA** gombjával) nyitható ablak bemenete egy Google Maps **encoded polyline** szöveg. A `GENERÁLÁS` gomb dekódolja a pontokat, a vászonra normalizálva kirajzolja a vertex-pályát (START zöld, CÉL arany, számozott töréspontok), kiírja a vertexek számát és a távolságot km-ben, valamint az első vertexek koordinátáit. A `ALAP PÉLDA` gomb a beépített budapesti útvonalat tölti be, a `MENTÉS (route.tsv)` gomb a dekódolt pontokat `index<TAB>lat<TAB>lng` formátumban menti. Az `overview_polyline.points` értéke a Google Maps Directions API JSON válaszából másolható be (a `routes[0].overview_polyline.points` mező).
