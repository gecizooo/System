# Solo Leveling // Rendszer Interfész (C++ / raylib)

A `sdc1/System` SCP-s Rendszer projektjének mintájára készült, anime témájú – alapból **Solo Leveling** – asztali „Rendszer” felület C++-ban, raylib segítségével.

## Funkciók

- **Bejelentkezés (username / password)**: a program induláskor egy Solo Leveling stílusú belépőpanelt mutat. Alapértelmezett fiók: `sungjinwoo` / `shadow123`. Új fiók a **REGISZTRÁCIÓ** gombbal hozható létre (3–24 karakteres név: betű, szám, `_`, `-`, `.`; legalább 4 karakteres jelszó). A fiókok a `users.tsv` fájlban tárolódnak (jelszó-hashhel, FNV-1a 64 bit + fix só). Belépés után `F10`-zel lehet kijelentkezni.
- **Játékos állapotlap**: szint, osztály (E-rangú vadász → Árnyék Monarcha), XP sáv, 5 osztható stat (STR / AGI / SEN / VIT / INT), ebből számolt Életerő, Mana, Támadóerő, Védelem, Sebesség, Kritikus esély, Mana regen.
- **Játékosok / Bounty**: új **JÁTÉKOSOK** fül a Friend / Enemy / Nemesis / Bot kategóriákkal. Minden játékoshoz tartozik rang, szint, státusz, leírás, képességek és **Bounty** érték (`₩`). A kategóriák között bal/jobb nyíllal lehet váltani, a lista kereshető és görgethető; a fejlécben a szűrt lista összesített bounty-ja, a főoldalon a kitűzött (Enemy + Nemesis) bounty látszik. Az adatok a `players.tsv` fájlból töltődnek (20 minta játékos: 6 Friend, 4 Enemy, 5 Nemesis, 5 Bot).
- **Küldetések / Kapuk**: 12 Solo Leveling ihletésű küldetés (E-rangú kaputól a Jeju-szigeten át a végső csatáig). Teljesítésért XP és stat pont jár, az XP-ből szintlépés és további +3 pont. Szintlépésnél Rendszer-üzenet (toast) jelenik meg.
- **Anime adatbázis (1051 bejegyzés)**: az `anime_archive.tsv` 51 kézzel írt bejegyzése (árnyak, vadászok, szörnyek, monarchák, világ elemek, 10 manga), valamint az `anime_manga_1000.txt` 1000 tételes anime + manga listája. Utóbbi három kategóriába rendezve jelenik meg: **ANIMÉK – MANGA ALAPÚ** (882), **ANIMÉK – EREDETI** (92), **ANIMÉK – EGYÉB FORRÁS** (26). Kereséssel (cím, kód, év, forrás), kategóriaszűréssel, görgethető listával és részletes adatlappal (év, státusz, manga forrás) böngészhető.
- **Dungeonok / Kapuk (lista + élő időzítő)**: a **DUNGEON** fülön a 12 dungeon listája látható élő állapottal (**NYITVA / KÖZELGŐ / ZÁRVA**), és minden kapunál: rang, mióta van nyitva (megnyílás időpontja), mikor zár, eltelt idő, zárásig hátralévő idő, folyamatjelző sáv, valamint az ellenfelek listája rangokkal és darabszámmal. A kiválasztott dungeon szerkeszthető (**SZERKESZTÉS** / `E`): név, rang, nyitás percekben (+ már nyitva / - még nyitva lesz), időtartam és ellenfelek; mentés a `dungeons.tsv` fájlba. **ÚJRAINDÍTÁS** (`R`) és **ZÁRÁS** (`C`) gomb is van.
- **Kasztok (1000 class)**: a **KASZTOK** ablak (`K` billentyű vagy az állapotlapon az `OSZTÁLY:` sorra kattintva) 1000 kasztot tartalmaz: 20 archetípus × 10 elem × 5 fokozat (Kezdő, Haladó, Mester, Nagymester, Legendás). Minden kaszthoz tartozik kód (`CL-0001`–`CL-1000`), archetípus, elem, ritkaság (KÖZÖNSÉGES / RITKA / EPIKUS / LEGENDÁS / MITIKUS), szükséges szint (1 / 3 / 5 / 8 / 12), stat bónusz és leírás. Kereséssel és archetípus-szűrővel böngészhető; a kiválasztott kaszt az `OSZTÁLY:` mezőben jelenik meg, bónuszai pedig hozzáadódnak a statokhoz és a harci értékekhez (Életerő, Mana, Támadás stb.). A szinthez nem elérhető kasztok zároltak („MÉG ZÁRT”). Az adatok a `classes.tsv` fájlból töltődnek.
- **Inventory és Piac / csere**: **INVENTORY** fül a hátizsákkal (tárgyak, darabszám, ritkaság, érték, leírás, hatás) és egyenleggel (`₩`). A **PIAC** fülön bal oldalon a hátizsák, jobb oldalon a piaci kínálat látható; **VÉTEL** (`V`), **ELADÁS** (`E`) és **CSERE** (`C`) műveletekkel. A csere a kiválasztott hátizsák-tárgyat cseréli a kiválasztott piaci tárgyra; ha az új tárgy drágább, a különbözetet az egyenlegből fizeti, ha olcsóbb, visszatéríti. Az adatok az `items.tsv` fájlból töltődnek (14 tárgy).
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
| `K` vagy `OSZTÁLY:` klikk | Kasztok ablak (1000 class) |
| `KÉPERNYŐ` | Ablakmódok |
| `F11` | Teljes képernyő / ablakos váltás |
| `ESC` | Kilépés (raylib alap) |

Az adatbázisban: egérrel tallózás, `FEL/LE` választás, `/` keresés, `BAL/JOBB` nyíl kategóriaváltás, görgő görgetés, scrollbar húzható.

Dungeonok ablakban: `FEL/LE` választás, `E` szerkesztés, `R` újraindítás, `C` zárás. Szerkesztéskor: `Tab` következő mező, `Enter` mentés, `Esc` mégse.

Piacon: `Tab` lista váltás (hátizsák / piac), `FEL/LE` választás, `V` vétel, `E` eladás, `C` csere; a gombok egérrel is működnek.

Kasztok ablakban: egérrel tallózás, `FEL/LE` választás, `/` keresés, `BAL/JOBB` nyíl archetípus-váltás, `ENTER` vagy a **KASZT KIVÁLASZTÁSA** gomb a kiválasztáshoz.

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
| `DungeonScript.h` | Régi turtle-script motor (legacy, a felület már nem használja) |
| `anime_archive.tsv` | Adatbázis (tabbal elválasztott, 7 oszlop; 51 bejegyzés) |
| `players.tsv` | Játékosok (8 oszlop: kategória, név, rang, szint, bounty, státusz, leírás, képességek) |
| `users.tsv` | Felhasználók (`felhasználónév<TAB>jelszó-hash`) |
| `anime_manga_1000.txt` | 1000 tételes anime + manga lista (az eredeti `/home/mart/anime_manga_1000.txt` másolata) |
| `gate.scr` | Régi kapu térkép script (legacy) |
| `dungeons.tsv` | Dungeonok / kapuk (7 oszlop: kód, név, rang, nyitás percekben, időtartam perc, ellenfelek, leírás) |
| `items.tsv` | Tárgyak és piac (8 oszlop: kód, név, típus, ritkaság, ár, darab, leírás, hatás) |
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

A `dungeons.tsv` sorai tabulátorral elválasztott 7 mezőt tartalmaznak:

```
kód<TAB>név<TAB>rang<TAB>nyitás_perccel_ezelőtt<TAB>időtartam_perc<TAB>ellenfelek<TAB>leírás
```

- A `nyitás_perccel_ezelőtt` értelmezése: pozitív szám = már ennyi perce nyitva van; negatív szám = ennyi perc múlva fog nyílni; `0` = most nyílik.
- Az időzítők induláskor az aktuális időhöz igazodnak, és valós időben ketyegnek (NYITVA / KÖZELGŐ / ZÁRVA állapot, megnyílás és zárás órája, eltelt és hátralévő idő).
- Az `ellenfelek` mezőt pontosvessző választja el, például: `Goblin felderítő (E) x10; Goblin harcos (E) x4; Hobgoblin (E) x1`.
- Szerkesztéskor a program visszaírja a `dungeons.tsv` fájlt.

## Inventory és piac (`items.tsv`)

Az `items.tsv` sorai 8 mezőt tartalmaznak:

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
