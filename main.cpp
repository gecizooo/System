#include "raylib.h"
#include "AnimeData.h"
#include "AnimeUI.h"
#include "Auth.h"
#include "EmbeddedServer.h"

#include <iostream>
#include <string>
#if !defined(PLATFORM_ANDROID)
#include <unistd.h>
#include <limits.h>
#endif

#if !defined(PLATFORM_ANDROID)
static void UseExecutableDirectory() {
    char buf[PATH_MAX];
    ssize_t n = readlink("/proc/self/exe", buf, sizeof(buf) - 1);
    if (n <= 0) return;
    buf[n] = '\0';
    std::string path(buf);
    size_t slash = path.find_last_of('/');
    if (slash != std::string::npos && slash > 0) {
        path.resize(slash);
        if (chdir(path.c_str()) != 0) {
            // Marad az aktuális munkakönyvtár.
        }
    }
}
#endif

static int RunSelfTest() {
    SystemState state;
    if (!state.LoadEntries("anime_archive.tsv")) {
        std::cerr << "HIBA: nem található az anime_archive.tsv\n";
        return 1;
    }
    bool listOk = state.LoadAnimeMangaList("anime_manga_1000.txt");
    std::cout << "Adatbázis bejegyzések: " << state.entries.size() << "\n";
    if (state.entries.empty()) return 1;

    std::cout << "Kezdő szint: " << state.level << " (" << state.RankTitle() << ")\n";
    int completed = 0;
    for (int i = 0; i < (int)state.gates.size(); i++) {
        GateResult r = state.CompleteGate(i);
        if (r.ok) completed++;
    }
    std::cout << "Teljesített kapuk: " << completed << "/" << state.gates.size() << "\n";
    std::cout << "Végső szint: " << state.level << " (" << state.RankTitle() << ") | XP: "
              << state.xp << "/" << state.XpToNext() << " | pontok: " << state.statPoints << "\n";
    std::cout << "Életerő: " << state.MaxHp() << " | Mana: " << state.MaxMp()
              << " | Támadás: " << state.Attack() << "\n";

    SystemState playerState;
    bool playersOk = playerState.LoadPlayers("players.tsv");
    int friends = 0, enemies = 0, nemeses = 0, bots = 0;
    for (const auto& p : playerState.players) {
        if (p.category == "FRIEND") friends++;
        else if (p.category == "ENEMY") enemies++;
        else if (p.category == "NEMESIS") nemeses++;
        else if (p.category == "BOT") bots++;
    }
    std::cout << "Játékosok: " << playerState.players.size()
              << " (FRIEND: " << friends << ", ENEMY: " << enemies
              << ", NEMESIS: " << nemeses << ", BOT: " << bots << ")"
              << " | kitűzött bounty: " << playerState.TotalBounty() << "\n";
    playersOk = playersOk && friends > 0 && enemies > 0 && nemeses > 0 && bots > 0
             && playerState.TotalBounty() > 0;

    bool dungeonsOk = state.LoadDungeons("dungeons.tsv");
    std::cout << "Dungeonok: " << state.dungeons.size() << "\n";
    dungeonsOk = dungeonsOk && state.dungeons.size() >= 30;

    bool itemsOk = state.LoadItems("items.tsv");
    std::cout << "Tárgyak: " << state.items.size() << " | egyenleg: " << state.gold << "\n";
    itemsOk = itemsOk && state.items.size() >= 1111;
    if (itemsOk) {
        int startGold = state.gold;
        std::string msg;
        int cheap = (int)state.items.size() - 1;
        int oldQty = state.items[cheap].quantity;
        itemsOk = itemsOk && state.BuyItem(cheap, msg) && state.items[cheap].quantity == oldQty + 1
               && state.gold == startGold - state.items[cheap].price;
        itemsOk = itemsOk && state.SellItem(cheap, msg) && state.items[cheap].quantity == oldQty
               && state.gold == startGold;
        int invIdx = -1;
        for (int i = 0; i < (int)state.items.size(); i++) {
            if (state.items[i].quantity > 0) { invIdx = i; break; }
        }
        if (invIdx >= 0) {
            int giveQty = state.items[invIdx].quantity;
            int getIdx = state.items.size() - 1;
            int getQty = state.items[getIdx].quantity;
            int diff = state.items[getIdx].price - state.items[invIdx].price;
            itemsOk = itemsOk && state.TradeItem(invIdx, getIdx, msg)
                   && state.items[invIdx].quantity == giveQty - 1
                   && state.items[getIdx].quantity == getQty + 1
                   && state.gold == startGold - diff;
        }
        std::cout << "Piac / csere teszt: " << (itemsOk ? "OK" : "HIBA") << "\n";
    }

    bool classesOk = state.LoadClasses("classes.tsv");
    std::cout << "Kasztok: " << state.classes.size() << "\n";
    classesOk = classesOk && state.classes.size() >= 1000
             && state.SelectClassName("Árnyék Kardmester – Kezdő")
             && state.ActiveClass() != nullptr
             && state.SelectClass((int)state.classes.size() - 1)
             && state.ActiveClass() != nullptr
             && state.ActiveClass()->bonus[0] > 0;
    std::cout << "Kaszt teszt: " << (classesOk ? "OK" : "HIBA") << "\n";

    UserStore users;
    bool authOk = users.Register("sungjinwoo", "shadow123")
               && users.Authenticate("sungjinwoo", "shadow123")
               && !users.Authenticate("sungjinwoo", "rossz")
               && !users.Register("sungjinwoo", "masik")
               && !users.Register("ab", "jelszo")
               && users.Register("teszt", "teszt123");
    std::cout << "Hitelesítés teszt: " << (authOk ? "OK" : "HIBA") << "\n";
    return (completed == (int)state.gates.size() && state.level == 12 && authOk && playersOk
            && listOk && state.entries.size() >= 1051 && dungeonsOk && itemsOk && classesOk) ? 0 : 1;
}

int main(int argc, char** argv) {
#if !defined(PLATFORM_ANDROID)
    UseExecutableDirectory();
#endif

    if (argc > 1 && std::string(argv[1]) == "--selftest") {
        return RunSelfTest();
    }

    // Beépített Online Piac / Lobbi szerver indítása (weboldal + API)
    EmbeddedServer embeddedServer;
    int embeddedPort = 0;
    if (embeddedServer.Start(8080)) {
        embeddedPort = embeddedServer.port;
    } else {
        std::cerr << "FIGYELEM: a beépített szerver nem indult el (foglalt port?).\n";
    }

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(1200, 900, "Solo Leveling // Rendszer Interfész");
    SetWindowMinSize(480, 360);
    SetTargetFPS(60);

    {
        SystemState systemState;
        if (!systemState.LoadEntries("anime_archive.tsv")) {
            std::cerr << "FIGYELEM: az anime_archive.tsv nem tölthető be.\n";
        }
        if (!systemState.LoadAnimeMangaList("anime_manga_1000.txt")) {
            std::cerr << "FIGYELEM: az anime_manga_1000.txt nem tölthető be.\n";
        }
        if (!systemState.LoadPlayers("players.tsv")) {
            std::cerr << "FIGYELEM: a players.tsv nem tölthető be.\n";
        }
        if (!systemState.LoadDungeons("dungeons.tsv")) {
            std::cerr << "FIGYELEM: a dungeons.tsv nem tölthető be.\n";
        }
        if (!systemState.LoadItems("items.tsv")) {
            std::cerr << "FIGYELEM: az items.tsv nem tölthető be.\n";
        }
        if (!systemState.LoadClasses("classes.tsv")) {
            std::cerr << "FIGYELEM: a classes.tsv nem tölthető be.\n";
        } else if (systemState.activeClass < 0) {
            if (!systemState.SelectClassName("Árnyék Kardmester – Kezdő")) {
                systemState.SelectClassName(systemState.classes[0].name);
            }
        }
        systemState.LoadGame("save.txt");

        UserStore users;
        users.Load("users.tsv");
        if (users.Empty()) {
            users.Register("sungjinwoo", "shadow123");
            users.Save("users.tsv");
        }

        systemState.embeddedServerRunning = (embeddedPort > 0);
        systemState.embeddedServerPort = embeddedPort;

        AnimeUI animeUI;
        if (embeddedPort > 0 &&
            (animeUI.onlineServer.find("127.0.0.1") != std::string::npos ||
             animeUI.onlineServer.find("localhost") != std::string::npos)) {
            animeUI.onlineServer = "http://127.0.0.1:" + std::to_string(embeddedPort);
        }

        double lastAutoSave = GetTime();
        while (!WindowShouldClose()) {
            // Statisztika pontok elosztása (Q, W, E, R, T)
            if (animeUI.loggedIn && !animeUI.CapturesKeyboard()) {
                if (IsKeyPressed(KEY_Q)) systemState.AllocateStat(0);
                if (IsKeyPressed(KEY_W)) systemState.AllocateStat(1);
                if (IsKeyPressed(KEY_E)) systemState.AllocateStat(2);
                if (IsKeyPressed(KEY_R)) systemState.AllocateStat(3);
                if (IsKeyPressed(KEY_T)) systemState.AllocateStat(4);
            }

            // Bejelentkezés, ablakok, gombok és a "+" kezelése
            animeUI.Update(systemState, users);

            // Automatikus mentés 10 másodpercenként
            if (GetTime() - lastAutoSave >= 10.0) {
                systemState.SaveGame("save.txt");
                lastAutoSave = GetTime();
            }

            BeginDrawing();
                animeUI.Draw(systemState);
            EndDrawing();
        }
        systemState.SaveGame("save.txt");
    }

    embeddedServer.Stop();
    CloseWindow();
    return 0;
}
