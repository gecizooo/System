#pragma once
#include "raylib.h"
#include "AnimeData.h"
#include "DungeonScript.h"
#include "Auth.h"
#include "TradeClient.h"
#include "RouteGenerator.h"
#include <string>
#include <sstream>
#include <fstream>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <ctime>

struct AnimeUI {
    enum class Window { None, Players, Quests, Database, Dungeons, Inventory, Market, Online, Lobby, Pets, Shadows, Duel, Route, Classes, Display };
    Window activeWindow = Window::None;

    // Pálya generátor (Google Maps polyline)
    std::string routeInput;
    bool routeInputFocused = false;
    std::vector<GeoPoint> routePoints;
    std::string routeMessage;
    bool routeMessageGood = true;
    double routeDistanceKm = 0.0;

    // Párbaj
    std::string duelTargetName;
    bool duelTargetFocused = false;
    bool duelConnected = false;
    std::string duelStatusText = "NINCS KAPCSOLAT";
    int duelFocus = 0; // 0 = játékos lista, 1 = kihívások listája
    int selectedDuelPlayer = 0;
    int duelPlayerScroll = 0;
    int selectedDuel = 0;
    int duelScroll = 0;
    std::vector<DuelInfo> duels;
    std::vector<DuelInfo> duelResults;
    std::string duelMessage;
    bool duelMessageGood = true;

    // Árnyéksereg
    int shadowFocus = 0; // 0 = kinyerhető jelöltek, 1 = árnyéksereg
    int selectedShadowCandidate = 0;
    int shadowCandidateScroll = 0;
    int selectedShadowUnit = 0;
    int shadowUnitScroll = 0;
    std::string shadowMessage;
    bool shadowMessageGood = true;

    // Pet / bot / farm
    int petNewType = 2; // 0 = PET, 1 = BOT, 2 = FARM BOT, 3 = SPECKÓ
    std::string petNameInput;
    bool petNameFocused = false;
    int petFocus = 0; // 0 = pet/bot lista, 1 = feladat lista
    int selectedPet = 0;
    int petScroll = 0;
    int selectedPetTask = 0;
    std::string petMessage;
    bool petMessageGood = true;

    // Barátlista
    std::vector<std::string> friends;

    // Lobbi / klán
    std::string lobbyNameInput;
    bool lobbyNameFocused = false;
    bool lobbyConnected = false;
    std::string lobbyStatusText = "NINCS KAPCSOLAT";
    int lobbyFocus = 0; // 0 = lobbik, 1 = játékosok, 2 = meghívások
    int selectedLobby = 0;
    int lobbyScroll = 0;
    int selectedLobbyPlayer = 0;
    int lobbyPlayerScroll = 0;
    int selectedLobbyInvite = 0;
    int lobbyInviteScroll = 0;
    std::vector<LobbyInfo> lobbies;
    std::vector<LobbyInvite> lobbyInvites;
    std::string lobbyMessage;
    bool lobbyMessageGood = true;

    // Online piac / csere
    std::string onlineServer = "http://127.0.0.1:8080";
    bool onlineUrlFocused = false;
    bool onlineConnected = false;
    std::string onlineStatusText = "NINCS KAPCSOLAT";
    int onlineFocus = 0; // 0 = hátizsák, 1 = kívánt tárgy, 2 = ajánlatok
    int onlineSelectedInv = 0;
    int onlineScrollInv = 0;
    int onlineSelectedWant = 0;
    int onlineScrollWant = 0;
    int onlineSelectedListing = 0;
    int onlineScrollListing = 0;
    std::vector<TradeListing> onlineListings;
    std::string onlineMessage;
    bool onlineMessageGood = true;

    // Kasztok ablak
    int selectedClassEntry = 0;
    int classScroll = 0;
    int classCategory = 0;
    bool classCategoriesBuilt = false;
    bool classSearchFocused = false;
    std::string classSearch;
    std::vector<std::string> classCategories;
    std::vector<int> classFiltered;

    // Dungeonok / kapuk ablak
    int selectedDungeon = 0;
    int dungeonScroll = 0;
    bool dungeonEditing = false;
    int dungeonEditFocus = 0;
    std::string dungeonEditFields[5];
    int dungeonEditIndex = -1;
    std::string dungeonEditMessage;

    // Inventory / Piac ablak
    int selectedInventory = 0;
    int inventoryScroll = 0;
    int selectedMarket = 0;
    int marketScroll = 0;
    int marketSide = 0; // 0 = hátizsák, 1 = piac
    std::string marketMessage;
    bool marketMessageGood = true;
    std::string marketSearch;
    bool marketSearchFocused = false;
    bool marketFilterDirty = true;
    std::vector<int> marketFiltered;

    // Játékosok ablak
    int selectedPlayer = 0;
    int playerScroll = 0;
    int playerCategory = 0;
    bool playerCategoriesBuilt = false;
    bool playerSearchFocused = false;
    bool playerScrollbarDragging = false;
    std::string playerSearch;
    std::vector<std::string> playerCategories;
    std::vector<int> playerFiltered;

    // Adatbázis ablak
    int selectedEntry = 0;
    int entryScroll = 0;
    int entryCategory = 0;
    bool categoriesBuilt = false;
    bool searchFocused = false;
    bool scrollbarDragging = false;
    std::string search;
    std::vector<std::string> categories;
    std::vector<int> filtered;

    // Képernyő mód / virtuális 800x600 UI 2x rendereléssel
    int displayMode = 0;
    static constexpr int RENDER_SCALE = 2;
    RenderTexture2D target{};
    Camera2D virtualCamera{};
    bool targetReady = false;

    // Quest ablak
    int questScroll = 0;

    // Dungeon ablak
    dscript::DungeonMap dungeonMap;
    std::string dungeonScript;
    std::string dungeonMessage;
    bool dungeonOk = true;
    int dungeonCursor = 0;
    int dungeonScrollLine = 0;

    Font font{};
    Font boldFont{};
    bool fontLoaded = false;
    bool boldLoaded = false;

    // Solo Leveling stílusú rendszerüzenet (toast)
    std::string toastMessage;
    float toastTimer = 0.0f;
    bool toastGood = true;

    // Bejelentkezés
    bool loggedIn = false;
    std::string loginUser;
    std::string loginPass;
    int loginFocus = 0; // 0 = felhasználónév, 1 = jelszó
    std::string loginMessage;
    bool loginMessageGood = false;

    void ShowToast(const std::string& msg, bool good = true, float seconds = 4.0f) {
        toastMessage = msg;
        toastGood = good;
        toastTimer = seconds;
    }

    void SubmitLogin(UserStore& users) {
        if (loginUser.empty() || loginPass.empty()) {
            loginMessage = "ADD MEG A FELHASZNÁLÓNEVET ÉS A JELSZÓT!";
            loginMessageGood = false;
            return;
        }
        if (users.Authenticate(loginUser, loginPass)) {
            loggedIn = true;
            loginMessage.clear();
            loginPass.clear();
            activeWindow = Window::None;
            searchFocused = false;
            ShowToast("SIKERES BELÉPÉS! ÜDV, " + loginUser + "!", true, 4.0f);
        } else {
            loginMessage = "HIBÁS FELHASZNÁLÓNÉV VAGY JELSZÓ!";
            loginMessageGood = false;
            loginPass.clear();
            loginFocus = 1;
        }
    }

    void SubmitRegister(UserStore& users) {
        if (!IsValidUsername(loginUser)) {
            loginMessage = "A NÉV 3-24 KARAKTER: BETŰ, SZÁM, _ - .";
            loginMessageGood = false;
            loginFocus = 0;
            return;
        }
        if (loginPass.size() < 4) {
            loginMessage = "A JELSZÓ LEGALÁBB 4 KARAKTER LEGYEN!";
            loginMessageGood = false;
            loginFocus = 1;
            return;
        }
        if (!users.Register(loginUser, loginPass)) {
            loginMessage = "EZ A FELHASZNÁLÓNÉV MÁR LÉTEZIK!";
            loginMessageGood = false;
            loginFocus = 0;
            return;
        }
        users.Save("users.tsv");
        loggedIn = true;
        loginMessage.clear();
        std::string name = loginUser;
        loginPass.clear();
        activeWindow = Window::None;
        searchFocused = false;
        ShowToast("ÚJ FIÓK LÉTREHOZVA! ÜDV, " + name + "!", true, 4.0f);
    }

    void Logout() {
        loggedIn = false;
        loginUser.clear();
        loginPass.clear();
        loginFocus = 0;
        loginMessage.clear();
        loginMessageGood = false;
        dungeonEditing = false;
        onlineUrlFocused = false;
        onlineConnected = false;
        onlineStatusText = "NINCS KAPCSOLAT";
        onlineListings.clear();
        onlineMessage.clear();
        onlineFocus = 0;
        lobbyNameFocused = false;
        lobbyConnected = false;
        lobbyStatusText = "NINCS KAPCSOLAT";
        lobbies.clear();
        lobbyInvites.clear();
        lobbyMessage.clear();
        lobbyFocus = 0;
        petNameFocused = false;
        petMessage.clear();
        petFocus = 0;
        shadowMessage.clear();
        shadowFocus = 0;
        duelTargetFocused = false;
        duelConnected = false;
        duelStatusText = "NINCS KAPCSOLAT";
        duels.clear();
        duelResults.clear();
        duelMessage.clear();
        duelFocus = 0;
        toastTimer = 0.0f;
        activeWindow = Window::None;
        searchFocused = false;
        playerSearchFocused = false;
    }

    void HandleLoginInput(UserStore& users) {
        int ch;
        while ((ch = GetCharPressed()) > 0) {
            if (ch >= 32 && ch < 127) {
                std::string& target = (loginFocus == 0) ? loginUser : loginPass;
                size_t maxLen = (loginFocus == 0) ? 24 : 64;
                if (target.size() < maxLen) {
                    target.push_back((char)ch);
                    loginMessage.clear();
                }
            }
        }
        if (IsKeyPressed(KEY_BACKSPACE)) {
            std::string& target = (loginFocus == 0) ? loginUser : loginPass;
            if (!target.empty()) {
                target.pop_back();
                loginMessage.clear();
            }
        }
        if (IsKeyPressed(KEY_TAB)) {
            loginFocus = 1 - loginFocus;
            loginMessage.clear();
        }
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
            SubmitLogin(users);
            return;
        }

        if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) return;
        Vector2 mouse = GetUIMouse();
        if (CheckCollisionPointRec(mouse, LoginUserRect())) {
            loginFocus = 0;
            loginMessage.clear();
            return;
        }
        if (CheckCollisionPointRec(mouse, LoginPassRect())) {
            loginFocus = 1;
            loginMessage.clear();
            return;
        }
        if (CheckCollisionPointRec(mouse, LoginSubmitRect())) {
            SubmitLogin(users);
            return;
        }
        if (CheckCollisionPointRec(mouse, LoginRegisterRect())) {
            SubmitRegister(users);
            return;
        }
        if (CheckCollisionPointRec(mouse, LoginQuickRect())) {
            loginUser = "sungjinwoo";
            loginPass = "shadow123";
            SubmitLogin(users);
            return;
        }
    }

    bool CapturesKeyboard() const {
        return activeWindow == Window::Dungeons
            || activeWindow == Window::Market
            || activeWindow == Window::Inventory
            || activeWindow == Window::Online
            || activeWindow == Window::Lobby
            || activeWindow == Window::Pets
            || activeWindow == Window::Shadows
            || activeWindow == Window::Duel
            || activeWindow == Window::Route
            || activeWindow == Window::Classes
            || (activeWindow == Window::Database && searchFocused)
            || (activeWindow == Window::Players && playerSearchFocused);
    }

    AnimeUI() {
        std::vector<int> codepoints;
        for (int c = 32; c < 0x180; c++) codepoints.push_back(c);
        const int extra[] = {0x2013, 0x2014, 0x2018, 0x2019, 0x201C, 0x201D, 0x2022, 0x2026, 0x2192, 0x20A9};
        for (int c : extra) codepoints.push_back(c);

        const char* regularPath = nullptr;
        const char* boldPath = nullptr;

        if (FileExists("DejaVuSans.ttf")) regularPath = "DejaVuSans.ttf";
        else if (FileExists("/usr/share/fonts/TTF/DejaVuSans.ttf")) regularPath = "/usr/share/fonts/TTF/DejaVuSans.ttf";
        else if (FileExists("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf")) regularPath = "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf";

        if (FileExists("DejaVuSans-Bold.ttf")) boldPath = "DejaVuSans-Bold.ttf";
        else if (FileExists("/usr/share/fonts/TTF/DejaVuSans-Bold.ttf")) boldPath = "/usr/share/fonts/TTF/DejaVuSans-Bold.ttf";
        else if (FileExists("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf")) boldPath = "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf";

        if (regularPath) {
            font = LoadFontEx(regularPath, 40, codepoints.data(), (int)codepoints.size());
            fontLoaded = font.texture.id != 0;
        }
        if (!fontLoaded) font = GetFontDefault();

        if (boldPath) {
            boldFont = LoadFontEx(boldPath, 40, codepoints.data(), (int)codepoints.size());
            boldLoaded = boldFont.texture.id != 0;
        }
        if (!boldLoaded) boldFont = font;

        target = LoadRenderTexture(800 * RENDER_SCALE, 600 * RENDER_SCALE);
        targetReady = target.id != 0;
        if (targetReady) SetTextureFilter(target.texture, TEXTURE_FILTER_BILINEAR);
        virtualCamera.offset = Vector2{0.0f, 0.0f};
        virtualCamera.target = Vector2{0.0f, 0.0f};
        virtualCamera.rotation = 0.0f;
        virtualCamera.zoom = (float)RENDER_SCALE;

        InitDungeon();
        LoadServerConfig();
        LoadFriends();
        routeInput = DefaultRoutePolyline();
        GenerateRoute();
    }

    ~AnimeUI() {
        if (targetReady) UnloadRenderTexture(target);
        if (boldLoaded) UnloadFont(boldFont);
        if (fontLoaded) UnloadFont(font);
    }

    Vector2 GetUIMouse() const {
        float sw = (float)GetScreenWidth();
        float sh = (float)GetScreenHeight();
        float scale = std::min(sw / 800.0f, sh / 600.0f);
        float ox = (sw - 800.0f * scale) * 0.5f;
        float oy = (sh - 600.0f * scale) * 0.5f;
        Vector2 m = GetMousePosition();
        return Vector2{(m.x - ox) / scale, (m.y - oy) / scale};
    }

    static void BeginUIScissor(int x, int y, int w, int h) {
        BeginScissorMode(x * RENDER_SCALE, y * RENDER_SCALE, w * RENDER_SCALE, h * RENDER_SCALE);
    }

    float TextWidth(const char* text, int size, bool bold = false) const {
        return MeasureTextEx(bold ? boldFont : font, text, (float)size, 0.5f).x;
    }

    void DrawUIText(const char* text, int x, int y, int size, Color color, bool bold = false) const {
        DrawTextEx(bold ? boldFont : font, text, Vector2{(float)x, (float)y}, (float)size, 0.5f, color);
    }

    std::string FitText(const std::string& text, int fontSize, float maxWidth, bool bold = false) const {
        if (TextWidth(text.c_str(), fontSize, bold) <= maxWidth) return text;
        const std::string ellipsis = "...";
        std::string out = text;
        while (!out.empty() &&
               TextWidth((out + ellipsis).c_str(), fontSize, bold) > maxWidth) {
            size_t i = out.size() - 1;
            while (i > 0 && ((unsigned char)out[i] & 0xC0) == 0x80) i--;
            out.erase(i);
        }
        return out + ellipsis;
    }

    // ---------------------------------------------------------------- rects
    static Rectangle PlayersButtonRect() { return Rectangle{308, 62, 100, 30}; }
    static Rectangle QuestButtonRect()   { return Rectangle{414, 62, 104, 30}; }
    static Rectangle DbButtonRect()      { return Rectangle{524, 62, 98, 30}; }
    static Rectangle DungeonButtonRect() { return Rectangle{628, 62, 92, 30}; }
    static Rectangle InventoryButtonRect() { return Rectangle{430, 539, 96, 27}; }
    static Rectangle MarketButtonRect()    { return Rectangle{532, 539, 88, 27}; }
    static Rectangle ClassSelectRect()     { return Rectangle{45, 143, 355, 26}; }
    static Rectangle ClassSelectButtonRect() { return Rectangle{372, 500, 220, 28}; }
    static Rectangle PlusButtonRect(int index) { return Rectangle{350, (float)(index * 42 + 176), 28, 26}; }

    static Rectangle QuestPanelRect()    { return Rectangle{70, 115, 660, 400}; }
    static Rectangle QuestListRect()     { return Rectangle{86, 165, 628, 330}; }
    static constexpr int QuestRowHeight = 55;
    static constexpr int QuestVisibleRows = 6;
    static Rectangle QuestCompleteRect(int row) {
        return Rectangle{588, (float)(165 + row * QuestRowHeight + 13), 110, 30};
    }

    static Rectangle DbPanelRect()      { return Rectangle{24, 24, 752, 552}; }
    static Rectangle DbListRect()       { return Rectangle{42, 118, 304, 420}; }
    static constexpr int ListRowHeight = 30;
    static constexpr int ListVisibleRows = 14;
    static Rectangle CatLeftRect()    { return Rectangle{136, 82, 28, 26}; }
    static Rectangle CatRightRect()   { return Rectangle{720, 82, 28, 26}; }
    static Rectangle SearchRect()     { return Rectangle{456, 36, 230, 28}; }
    static Rectangle SearchClearRect(){ return Rectangle{690, 36, 26, 28}; }

    static Rectangle DisplayButtonRect() { return Rectangle{632, 539, 123, 27}; }
    static Rectangle DisplayPanelRect()  { return Rectangle{200, 165, 400, 270}; }
    static Rectangle DisplayOptionRect(int index) {
        return Rectangle{230, (float)(228 + index * 48), 340, 36};
    }

    // Dungeon lista / szerkesztő
    static constexpr int DungeonRowHeight = 42;
    static constexpr int DungeonVisibleRows = 10;
    static Rectangle DungeonEditActionRect() { return Rectangle{372, 500, 118, 28}; }
    static Rectangle DungeonRestartRect()    { return Rectangle{496, 500, 120, 28}; }
    static Rectangle DungeonCloseNowRect()   { return Rectangle{622, 500, 84, 28}; }
    static Rectangle DungeonEditPanelRect()  { return Rectangle{100, 80, 600, 440}; }
    static Rectangle DungeonEditFieldRect(int index) {
        return Rectangle{124, (float)(150 + index * 54), 552, 30};
    }
    static Rectangle DungeonEditSaveRect()   { return Rectangle{124, 408, 170, 34}; }
    static Rectangle DungeonEditCancelRect() { return Rectangle{304, 408, 140, 34}; }

    // Piac / csere
    static constexpr int MarketRowHeight = 28;
    static constexpr int MarketVisibleRows = 13;
    static Rectangle MarketLeftListRect()  { return Rectangle{42, 104, 350, 364}; }
    static Rectangle MarketRightListRect() { return Rectangle{408, 104, 350, 364}; }
    static Rectangle MarketSellRect()      { return Rectangle{42, 490, 140, 30}; }
    static Rectangle MarketTradeRect()     { return Rectangle{190, 490, 190, 30}; }
    static Rectangle MarketBuyRect()       { return Rectangle{388, 490, 140, 30}; }
    static Rectangle MarketOnlineRect()    { return Rectangle{534, 490, 224, 30}; }
    static Rectangle MarketSearchRect()    { return Rectangle{256, 36, 196, 26}; }

    // Online piac / csere
    static constexpr int OnlineTopRowHeight = 24;
    static constexpr int OnlineTopVisibleRows = 7;
    static constexpr int OnlineListingRowHeight = 32;
    static constexpr int OnlineListingVisibleRows = 3;
    static Rectangle OnlineUrlRect()       { return Rectangle{118, 80, 340, 28}; }
    static Rectangle OnlineConnectRect()   { return Rectangle{466, 80, 142, 28}; }
    static Rectangle OnlineRefreshRect()   { return Rectangle{614, 80, 98, 28}; }
    static Rectangle OnlineInvListRect()   { return Rectangle{42, 146, 350, 170}; }
    static Rectangle OnlineWantListRect()  { return Rectangle{408, 146, 350, 170}; }
    static Rectangle OnlineOfferRect()     { return Rectangle{42, 324, 190, 28}; }
    static Rectangle OnlineListingsRect()  { return Rectangle{42, 380, 716, 96}; }
    static Rectangle OnlineAcceptRect()    { return Rectangle{42, 500, 150, 30}; }
    static Rectangle OnlineCancelRect()    { return Rectangle{200, 500, 120, 30}; }

    // Lobbi / klán
    static Rectangle PlayersLobbyRect()    { return Rectangle{594, 500, 130, 28}; }
    static Rectangle PlayersDuelRect()     { return Rectangle{594, 466, 130, 28}; }
    static Rectangle PlayersFriendRect()   { return Rectangle{372, 500, 212, 28}; }

    // Párbaj
    static Rectangle DuelTargetRect()      { return Rectangle{118, 134, 240, 28}; }
    static Rectangle DuelPlayerListRect()  { return Rectangle{42, 192, 350, 150}; }
    static constexpr int DuelPlayerRowHeight = 30;
    static constexpr int DuelPlayerVisibleRows = 5;
    static Rectangle DuelInviteRect()      { return Rectangle{42, 356, 190, 30}; }
    static Rectangle DuelConnectRect()     { return Rectangle{510, 76, 132, 28}; }
    static Rectangle DuelRefreshRect()     { return Rectangle{650, 76, 108, 28}; }
    static Rectangle DuelListRect()        { return Rectangle{408, 134, 350, 210}; }
    static constexpr int DuelRowHeight = 42;
    static constexpr int DuelVisibleRows = 5;
    static Rectangle DuelAcceptRect()      { return Rectangle{408, 356, 110, 30}; }
    static Rectangle DuelDeclineRect()     { return Rectangle{524, 356, 110, 30}; }
    static Rectangle DuelCancelRect()      { return Rectangle{640, 356, 118, 30}; }
    static Rectangle DuelResultBoxRect()   { return Rectangle{408, 398, 350, 76}; }

    // Pálya / Google Maps
    static Rectangle RouteInputRect()     { return Rectangle{42, 98, 600, 30}; }
    static Rectangle RouteGenerateRect()  { return Rectangle{650, 98, 108, 30}; }
    static Rectangle RouteCanvasRect()    { return Rectangle{42, 144, 480, 318}; }
    static Rectangle RouteInfoRect()      { return Rectangle{538, 144, 220, 318}; }
    static Rectangle RouteSampleRect()    { return Rectangle{42, 474, 150, 28}; }
    static Rectangle RouteSaveRect()      { return Rectangle{200, 474, 170, 28}; }
    static Rectangle DungeonsRouteRect()  { return Rectangle{332, 33, 96, 26}; }
    static Rectangle LobbyNameRect()       { return Rectangle{116, 80, 238, 28}; }
    static Rectangle LobbyCreateRect()     { return Rectangle{362, 80, 140, 28}; }
    static Rectangle LobbyConnectRect()    { return Rectangle{510, 80, 132, 28}; }
    static Rectangle LobbyRefreshRect()    { return Rectangle{650, 80, 108, 28}; }
    static Rectangle LobbyListRect()       { return Rectangle{42, 144, 350, 192}; }
    static constexpr int LobbyListRowHeight = 32;
    static constexpr int LobbyListVisibleRows = 6;
    static Rectangle LobbyPlayerListRect() { return Rectangle{42, 364, 350, 104}; }
    static constexpr int LobbyPlayerRowHeight = 26;
    static constexpr int LobbyPlayerVisibleRows = 4;
    static Rectangle LobbyInviteButtonRect() { return Rectangle{42, 474, 140, 28}; }
    static Rectangle LobbyInfoRect()       { return Rectangle{408, 146, 350, 128}; }
    static Rectangle LobbyInviteListRect() { return Rectangle{408, 304, 350, 102}; }
    static constexpr int LobbyInviteRowHeight = 34;
    static constexpr int LobbyInviteVisibleRows = 3;
    static Rectangle LobbyAcceptRect()     { return Rectangle{408, 412, 110, 28}; }
    static Rectangle LobbyDeclineRect()    { return Rectangle{524, 412, 110, 28}; }
    static Rectangle LobbyLeaveRect()      { return Rectangle{640, 412, 118, 28}; }

    // Pet / bot / farm
    static Rectangle PetNameRect()         { return Rectangle{480, 80, 152, 28}; }
    static Rectangle PetCreateRect()       { return Rectangle{638, 80, 120, 28}; }
    static Rectangle PetTypeRect(int index) {
        static const float xs[4] = {96, 166, 238, 340};
        static const float ws[4] = {64, 66, 96, 84};
        int i = std::max(0, std::min(index, 3));
        return Rectangle{xs[i], 80, ws[i], 28};
    }
    static Rectangle PetListRect()         { return Rectangle{42, 144, 350, 308}; }
    static constexpr int PetListRowHeight = 44;
    static constexpr int PetListVisibleRows = 7;
    static Rectangle PetInfoRect()         { return Rectangle{408, 144, 350, 62}; }
    static Rectangle PetTaskBoxRect()      { return Rectangle{408, 216, 350, 76}; }
    static Rectangle PetTaskListRect()     { return Rectangle{408, 320, 350, 84}; }
    static constexpr int PetTaskRowHeight = 28;
    static Rectangle PetStartRect()        { return Rectangle{408, 414, 110, 30}; }
    static Rectangle PetCollectRect()      { return Rectangle{524, 414, 110, 30}; }
    static Rectangle PetAbortRect()        { return Rectangle{640, 414, 118, 30}; }
    static Rectangle InventoryPetsRect()   { return Rectangle{594, 500, 130, 28}; }
    static Rectangle InventoryActionRect() { return Rectangle{372, 500, 212, 28}; }

    // Árnyéksereg
    static Rectangle ShadowCandidatesRect() { return Rectangle{42, 102, 350, 324}; }
    static constexpr int ShadowCandidateRowHeight = 36;
    static constexpr int ShadowCandidateVisibleRows = 9;
    static Rectangle ShadowExtractRect()   { return Rectangle{42, 438, 160, 30}; }
    static Rectangle ShadowArmyRect()      { return Rectangle{408, 102, 350, 180}; }
    static constexpr int ShadowArmyRowHeight = 36;
    static constexpr int ShadowArmyVisibleRows = 5;
    static Rectangle ShadowInfoRect()      { return Rectangle{408, 292, 350, 112}; }
    static Rectangle ShadowLevelUpRect()   { return Rectangle{408, 438, 170, 30}; }
    static Rectangle ShadowReleaseRect()   { return Rectangle{586, 438, 172, 30}; }

    static Rectangle DungeonPanelRect()  { return Rectangle{40, 100, 720, 440}; }
    static Rectangle DungeonEditorRect() { return Rectangle{462, 184, 280, 270}; }
    static Rectangle DungeonRunRect()    { return Rectangle{462, 486, 140, 30}; }
    static Rectangle DungeonResetRect()  { return Rectangle{610, 486, 130, 30}; }
    static constexpr int DungeonCellSize = 12;
    static constexpr int DungeonGridX = 60;
    static constexpr int DungeonGridY = 164;
    static constexpr int EditorLineHeight = 17;

    static Rectangle CloseRect(Rectangle panel) {
        return Rectangle{panel.x + panel.width - 42, panel.y + 12, 28, 24};
    }

    // Bejelentkező panel
    static Rectangle LoginPanelRect()    { return Rectangle{190, 110, 420, 380}; }
    static Rectangle LoginUserRect()     { return Rectangle{218, 216, 364, 34}; }
    static Rectangle LoginPassRect()     { return Rectangle{218, 282, 364, 34}; }
    static Rectangle LoginSubmitRect()   { return Rectangle{218, 340, 108, 36}; }
    static Rectangle LoginRegisterRect() { return Rectangle{332, 340, 138, 36}; }
    static Rectangle LoginQuickRect()    { return Rectangle{476, 340, 106, 36}; }

    // --------------------------------------------------- Adatbázis kategorizálás
    static std::string FoldSearch(const std::string& s) {
        std::string out;
        size_t i = 0;
        while (i < s.size()) {
            unsigned char c = (unsigned char)s[i];
            unsigned int cp = 0;
            size_t len = 1;
            if (c < 0x80) {
                cp = c;
            } else if ((c & 0xE0) == 0xC0 && i + 1 < s.size()) {
                cp = ((c & 0x1F) << 6) | ((unsigned char)s[i + 1] & 0x3F);
                len = 2;
            } else if ((c & 0xF0) == 0xE0 && i + 2 < s.size()) {
                cp = ((c & 0x0F) << 12) | (((unsigned char)s[i + 1] & 0x3F) << 6) | ((unsigned char)s[i + 2] & 0x3F);
                len = 3;
            } else {
                i++;
                continue;
            }
            if (cp >= 'A' && cp <= 'Z') out.push_back((char)(cp - 'A' + 'a'));
            else if ((cp >= 'a' && cp <= 'z') || (cp >= '0' && cp <= '9')) out.push_back((char)cp);
            else if (cp == ' ') out.push_back(' ');
            else {
                switch (cp) {
                    case 0xC1: case 0xE1: out.push_back('a'); break;
                    case 0xC9: case 0xE9: out.push_back('e'); break;
                    case 0xCD: case 0xED: out.push_back('i'); break;
                    case 0xD3: case 0xF3: case 0xD6: case 0xF6: case 0xD5: case 0xF5:
                    case 0xD2: case 0xF2: out.push_back('o'); break;
                    case 0xDA: case 0xFA: case 0xDC: case 0xFC:
                    case 0x170: case 0x171: case 0xDB: case 0xFB: out.push_back('u'); break;
                    default: out.push_back(' '); break;
                }
            }
            i += len;
        }
        return out;
    }

    static void AppendUtf8(std::string& out, unsigned int cp) {
        if (cp < 0x80) {
            out.push_back((char)cp);
        } else if (cp < 0x800) {
            out.push_back((char)(0xC0 | (cp >> 6)));
            out.push_back((char)(0x80 | (cp & 0x3F)));
        } else {
            out.push_back((char)(0xE0 | (cp >> 12)));
            out.push_back((char)(0x80 | ((cp >> 6) & 0x3F)));
            out.push_back((char)(0x80 | (cp & 0x3F)));
        }
    }

    static void PopUtf8(std::string& text) {
        if (text.empty()) return;
        size_t i = text.size() - 1;
        while (i > 0 && ((unsigned char)text[i] & 0xC0) == 0x80) i--;
        text.erase(i);
    }

    void RebuildFilter(const SystemState& state) {
        filtered.clear();
        std::string needle = FoldSearch(search);
        for (int i = 0; i < (int)state.entries.size(); i++) {
            const AnimeEntry& entry = state.entries[i];
            if (entryCategory != 0 && entry.category != categories[entryCategory]) continue;
            if (!needle.empty()) {
                std::string hay = FoldSearch(entry.code + " " + entry.title + " " + entry.category + " " +
                                             entry.rank + " " + entry.status + " " + entry.description + " " +
                                             entry.abilities);
                if (hay.find(needle) == std::string::npos) continue;
            }
            filtered.push_back(i);
        }
        int maxScroll = std::max(0, (int)filtered.size() - ListVisibleRows);
        entryScroll = std::max(0, std::min(entryScroll, maxScroll));
        if (selectedEntry < 0) selectedEntry = 0;
        if (selectedEntry >= (int)filtered.size()) selectedEntry = std::max(0, (int)filtered.size() - 1);
    }

    void EnsureCategories(const SystemState& state) {
        if (categoriesBuilt) return;
        categories.clear();
        categories.push_back("MINDEN KATEGÓRIA");
        for (const auto& s : state.entries) {
            if (std::find(categories.begin() + 1, categories.end(), s.category) == categories.end()) {
                categories.push_back(s.category);
            }
        }
        if (entryCategory >= (int)categories.size()) entryCategory = 0;
        categoriesBuilt = true;
        RebuildFilter(state);
    }

    void ChangeCategory(const SystemState& state, int delta) {
        EnsureCategories(state);
        int count = (int)categories.size();
        entryCategory = (entryCategory + delta + count) % count;
        selectedEntry = 0;
        entryScroll = 0;
        RebuildFilter(state);
    }

    void ClampQuestScroll(const SystemState& state) {
        int maxScroll = std::max(0, (int)state.gates.size() - QuestVisibleRows);
        questScroll = std::max(0, std::min(questScroll, maxScroll));
    }

    void SelectEntry(const SystemState& state, int index) {
        EnsureCategories(state);
        if (filtered.empty()) return;
        if (index < 0 || index >= (int)filtered.size()) return;
        selectedEntry = index;
        if (selectedEntry < entryScroll) entryScroll = selectedEntry;
        if (selectedEntry >= entryScroll + ListVisibleRows) entryScroll = selectedEntry - ListVisibleRows + 1;
        int maxScroll = std::max(0, (int)filtered.size() - ListVisibleRows);
        entryScroll = std::max(0, std::min(entryScroll, maxScroll));
    }

    // --------------------------------------------------- Játékosok szűrése
    void RebuildPlayerFilter(const SystemState& state) {
        playerFiltered.clear();
        std::string needle = FoldSearch(playerSearch);
        for (int i = 0; i < (int)state.players.size(); i++) {
            const PlayerEntry& p = state.players[i];
            if (playerCategory == 1) {
                if (!IsFriend(p.name)) continue;
            } else if (playerCategory > 1 && p.category != playerCategories[playerCategory]) {
                continue;
            }
            if (!needle.empty()) {
                std::string hay = FoldSearch(p.name + " " + p.category + " " + p.rank + " " +
                                             p.status + " " + p.description + " " + std::to_string(p.bounty));
                if (hay.find(needle) == std::string::npos) continue;
            }
            playerFiltered.push_back(i);
        }
        int maxScroll = std::max(0, (int)playerFiltered.size() - ListVisibleRows);
        playerScroll = std::max(0, std::min(playerScroll, maxScroll));
        if (selectedPlayer < 0) selectedPlayer = 0;
        if (selectedPlayer >= (int)playerFiltered.size()) selectedPlayer = std::max(0, (int)playerFiltered.size() - 1);
    }

    void EnsurePlayerCategories(const SystemState& state) {
        if (playerCategoriesBuilt) return;
        playerCategories.clear();
        playerCategories.push_back("MINDEN KATEGÓRIA");
        playerCategories.push_back("BARÁTAIM");
        for (const auto& p : state.players) {
            if (std::find(playerCategories.begin() + 2, playerCategories.end(), p.category) == playerCategories.end()) {
                playerCategories.push_back(p.category);
            }
        }
        if (playerCategory >= (int)playerCategories.size()) playerCategory = 0;
        playerCategoriesBuilt = true;
        RebuildPlayerFilter(state);
    }

    void ChangePlayerCategory(const SystemState& state, int delta) {
        EnsurePlayerCategories(state);
        int count = (int)playerCategories.size();
        if (count <= 0) return;
        playerCategory = (playerCategory + delta + count) % count;
        selectedPlayer = 0;
        playerScroll = 0;
        RebuildPlayerFilter(state);
    }

    void SelectPlayer(const SystemState& state, int index) {
        EnsurePlayerCategories(state);
        if (playerFiltered.empty()) return;
        if (index < 0 || index >= (int)playerFiltered.size()) return;
        selectedPlayer = index;
        if (selectedPlayer < playerScroll) playerScroll = selectedPlayer;
        if (selectedPlayer >= playerScroll + ListVisibleRows) playerScroll = selectedPlayer - ListVisibleRows + 1;
        int maxScroll = std::max(0, (int)playerFiltered.size() - ListVisibleRows);
        playerScroll = std::max(0, std::min(playerScroll, maxScroll));
    }

    // --------------------------------------------------------------- Barátok
    void LoadFriends() {
        friends.clear();
        std::string data = ReadTextFile("friends.txt");
        std::istringstream in(data);
        std::string line;
        while (std::getline(in, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            line = SystemState::TrimCopy(line);
            if (!line.empty() && !IsFriend(line)) friends.push_back(line);
        }
    }

    void SaveFriends() const {
        std::ostringstream out;
        for (const auto& f : friends) out << f << '\n';
        WriteTextFile("friends.txt", out.str());
    }

    bool IsFriend(const std::string& name) const {
        return std::find(friends.begin(), friends.end(), name) != friends.end();
    }

    void ToggleFriend(SystemState& state) {
        EnsurePlayerCategories(state);
        if (playerFiltered.empty()) return;
        int idx = playerFiltered[std::max(0, std::min(selectedPlayer, (int)playerFiltered.size() - 1))];
        std::string name = state.players[idx].name;
        auto it = std::find(friends.begin(), friends.end(), name);
        if (it == friends.end()) {
            friends.push_back(name);
            ShowToast("BARÁT HOZZÁADVA: " + name, true, 3.0f);
        } else {
            friends.erase(it);
            ShowToast("BARÁT ELTÁVOLÍTVA: " + name, true, 3.0f);
        }
        SaveFriends();
        if (playerCategory == 1) {
            selectedPlayer = 0;
            playerScroll = 0;
        }
        RebuildPlayerFilter(state);
    }

    // ------------------------------------------------------- Kasztok szűrése
    void RebuildClassFilter(const SystemState& state) {
        classFiltered.clear();
        std::string needle = FoldSearch(classSearch);
        for (int i = 0; i < (int)state.classes.size(); i++) {
            const ClassEntry& c = state.classes[i];
            if (classCategory != 0 && c.archetype != classCategories[classCategory]) continue;
            if (!needle.empty()) {
                std::string hay = FoldSearch(c.code + " " + c.name + " " + c.archetype + " " + c.element + " " +
                                             c.rarity + " " + c.description);
                if (hay.find(needle) == std::string::npos) continue;
            }
            classFiltered.push_back(i);
        }
        int maxScroll = std::max(0, (int)classFiltered.size() - ListVisibleRows);
        classScroll = std::max(0, std::min(classScroll, maxScroll));
        if (selectedClassEntry < 0) selectedClassEntry = 0;
        if (selectedClassEntry >= (int)classFiltered.size())
            selectedClassEntry = std::max(0, (int)classFiltered.size() - 1);
    }

    void EnsureClassCategories(const SystemState& state) {
        if (classCategoriesBuilt) return;
        classCategories.clear();
        classCategories.push_back("MINDEN KASZT");
        for (const auto& c : state.classes) {
            if (std::find(classCategories.begin() + 1, classCategories.end(), c.archetype) == classCategories.end())
                classCategories.push_back(c.archetype);
        }
        if (classCategory >= (int)classCategories.size()) classCategory = 0;
        classCategoriesBuilt = true;
        RebuildClassFilter(state);
    }

    void ChangeClassCategory(const SystemState& state, int delta) {
        EnsureClassCategories(state);
        int count = (int)classCategories.size();
        if (count <= 0) return;
        classCategory = (classCategory + delta + count) % count;
        selectedClassEntry = 0;
        classScroll = 0;
        RebuildClassFilter(state);
    }

    void SelectClassEntry(const SystemState& state, int index) {
        EnsureClassCategories(state);
        if (classFiltered.empty()) return;
        if (index < 0 || index >= (int)classFiltered.size()) return;
        selectedClassEntry = index;
        if (selectedClassEntry < classScroll) classScroll = selectedClassEntry;
        if (selectedClassEntry >= classScroll + ListVisibleRows)
            classScroll = selectedClassEntry - ListVisibleRows + 1;
        int maxScroll = std::max(0, (int)classFiltered.size() - ListVisibleRows);
        classScroll = std::max(0, std::min(classScroll, maxScroll));
    }

    void TrySelectActiveClass(SystemState& state) {
        if (classFiltered.empty()) return;
        int idx = classFiltered[std::max(0, std::min(selectedClassEntry, (int)classFiltered.size() - 1))];
        const ClassEntry& c = state.classes[idx];
        if (state.level < c.requiredLevel) {
            ShowToast("MÉG NEM ÉRHETŐ EL: SZÜKSÉGES SZINT " + std::to_string(c.requiredLevel), false, 3.5f);
            return;
        }
        if (state.activeClass == idx) {
            ShowToast("MÁR EZ AZ AKTÍV KASZT: " + c.name, true, 2.5f);
            return;
        }
        state.activeClass = idx;
        ShowToast("ÚJ KASZT: " + c.name, true, 4.0f);
    }

    // --------------------------------------------------------------- Dungeon
    void RunDungeonFromUI() {
        auto res = dscript::RunDungeonScript(dungeonScript, dungeonMap);
        dungeonOk = res.ok;
        if (!res.ok) {
            dungeonMessage = "HIBA (" + std::to_string(res.line) + ". sor): " + res.message;
        } else {
            dungeonMessage = res.message.empty() ? "KÉSZ" : res.message;
            std::ofstream out("gate.scr");
            if (out) out << dungeonScript;
        }
    }

    void InitDungeon() {
        std::ifstream in("gate.scr");
        if (in) {
            std::ostringstream ss;
            ss << in.rdbuf();
            dungeonScript = ss.str();
        }
        if (dungeonScript.empty()) {
            dungeonScript = dscript::DefaultScript();
            std::ofstream out("gate.scr");
            if (out) out << dungeonScript;
        }
        dungeonCursor = (int)dungeonScript.size();
        RunDungeonFromUI();
    }

    int LineStart(int line) const {
        if (line <= 0) return 0;
        int cur = 0;
        for (int i = 0; i < (int)dungeonScript.size(); i++) {
            if (dungeonScript[i] == '\n') {
                cur++;
                if (cur == line) return i + 1;
            }
        }
        return (int)dungeonScript.size();
    }

    int LineEnd(int line) const {
        int s = LineStart(line);
        int e = s;
        while (e < (int)dungeonScript.size() && dungeonScript[e] != '\n') e++;
        return e;
    }

    int CursorLine() const {
        int line = 0;
        for (int i = 0; i < dungeonCursor && i < (int)dungeonScript.size(); i++) {
            if (dungeonScript[i] == '\n') line++;
        }
        return line;
    }

    int TotalLines() const {
        int lines = 1;
        for (char c : dungeonScript) if (c == '\n') lines++;
        return lines;
    }

    void InsertDungeonText(const std::string& text) {
        if (dungeonScript.size() + text.size() > 8000) return;
        dungeonScript.insert(dungeonCursor, text);
        dungeonCursor += (int)text.size();
    }

    void MoveCursorVertical(int delta) {
        int line = CursorLine();
        int col = dungeonCursor - LineStart(line);
        int target = line + delta;
        int total = TotalLines();
        if (target < 0) target = 0;
        if (target >= total) target = total - 1;
        int s = LineStart(target);
        int e = LineEnd(target);
        dungeonCursor = s + std::min(col, e - s);
    }

    void ApplyDisplayMode(int mode) {
        if (IsWindowFullscreen()) ToggleFullscreen();
        if (mode == 0) {
            SetWindowSize(1200, 900);
        } else if (mode == 1) {
            SetWindowSize(1920, 1080);
        } else if (mode == 2) {
            SetWindowSize(1920, 1080);
            ToggleFullscreen();
        }
        displayMode = mode;
    }

    void HandleDungeonEditorInput() {
        int ch;
        while ((ch = GetCharPressed()) > 0) {
            if (ch >= 32 && ch <= 126) {
                InsertDungeonText(std::string(1, (char)ch));
            }
        }
        if (IsKeyPressed(KEY_BACKSPACE) && dungeonCursor > 0) {
            dungeonScript.erase(dungeonCursor - 1, 1);
            dungeonCursor--;
        }
        if (IsKeyPressed(KEY_DELETE) && dungeonCursor < (int)dungeonScript.size()) {
            dungeonScript.erase(dungeonCursor, 1);
        }
        if (IsKeyPressed(KEY_ENTER)) InsertDungeonText("\n");
        if (IsKeyPressed(KEY_TAB)) InsertDungeonText("  ");
        if (IsKeyPressed(KEY_LEFT) && dungeonCursor > 0) dungeonCursor--;
        if (IsKeyPressed(KEY_RIGHT) && dungeonCursor < (int)dungeonScript.size()) dungeonCursor++;
        if (IsKeyPressed(KEY_UP)) MoveCursorVertical(-1);
        if (IsKeyPressed(KEY_DOWN)) MoveCursorVertical(1);
        if (IsKeyPressed(KEY_F5) || (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_ENTER))) {
            RunDungeonFromUI();
        }
    }

    // ------------------------------------------------ Dungeonok / kapuk logika
    enum class DungeonPhase { Upcoming, Open, Closed };

    static DungeonPhase PhaseOf(const DungeonEntry& d, long long now) {
        if (now < d.openEpoch) return DungeonPhase::Upcoming;
        if (now < d.closeEpoch) return DungeonPhase::Open;
        return DungeonPhase::Closed;
    }

    static Color PhaseColor(DungeonPhase phase) {
        switch (phase) {
            case DungeonPhase::Open:     return Color{0, 228, 48, 255};
            case DungeonPhase::Upcoming: return Color{255, 203, 0, 255};
            default:                     return Color{255, 95, 95, 255};
        }
    }

    static const char* PhaseLabel(DungeonPhase phase) {
        switch (phase) {
            case DungeonPhase::Open:     return "NYITVA";
            case DungeonPhase::Upcoming: return "KÖZELGŐ";
            default:                     return "ZÁRVA";
        }
    }

    static std::string FormatClock(long long epoch) {
        std::time_t t = (std::time_t)epoch;
        std::tm* tm = std::localtime(&t);
        if (!tm) return "--:--:--";
        char buf[32];
        std::strftime(buf, sizeof(buf), "%H:%M:%S", tm);
        return std::string(buf);
    }

    static std::string FormatDuration(long long seconds) {
        if (seconds < 0) seconds = 0;
        long long h = seconds / 3600;
        long long m = (seconds % 3600) / 60;
        long long s = seconds % 60;
        char buf[32];
        std::snprintf(buf, sizeof(buf), "%02lld:%02lld:%02lld", h, m, s);
        return std::string(buf);
    }

    static std::vector<std::string> SplitEnemies(const std::string& raw) {
        std::vector<std::string> out;
        size_t start = 0;
        while (start <= raw.size()) {
            size_t pos = raw.find(';', start);
            std::string part = (pos == std::string::npos) ? raw.substr(start) : raw.substr(start, pos - start);
            part = SystemState::TrimCopy(part);
            if (!part.empty()) out.push_back(part);
            if (pos == std::string::npos) break;
            start = pos + 1;
        }
        return out;
    }

    void SelectDungeon(const SystemState& state, int index) {
        int n = (int)state.dungeons.size();
        if (n <= 0) { selectedDungeon = 0; dungeonScroll = 0; return; }
        selectedDungeon = std::max(0, std::min(index, n - 1));
        if (selectedDungeon < dungeonScroll) dungeonScroll = selectedDungeon;
        if (selectedDungeon >= dungeonScroll + DungeonVisibleRows)
            dungeonScroll = selectedDungeon - DungeonVisibleRows + 1;
        int maxScroll = std::max(0, n - DungeonVisibleRows);
        dungeonScroll = std::max(0, std::min(dungeonScroll, maxScroll));
    }

    void BeginDungeonEdit(const SystemState& state) {
        if (selectedDungeon < 0 || selectedDungeon >= (int)state.dungeons.size()) return;
        const DungeonEntry& d = state.dungeons[selectedDungeon];
        dungeonEditing = true;
        dungeonEditFocus = 0;
        dungeonEditFields[0] = d.name;
        dungeonEditFields[1] = d.rank;
        dungeonEditFields[2] = std::to_string(d.openOffsetMin);
        dungeonEditFields[3] = std::to_string(d.durationMin);
        dungeonEditFields[4] = d.enemies;
        dungeonEditIndex = selectedDungeon;
        dungeonEditMessage.clear();
    }

    void SaveDungeonEdit(SystemState& state) {
        if (dungeonEditIndex < 0 || dungeonEditIndex >= (int)state.dungeons.size()) {
            dungeonEditing = false;
            return;
        }
        std::string f[5];
        for (int i = 0; i < 5; i++) f[i] = SystemState::TrimCopy(dungeonEditFields[i]);
        auto parseWhole = [](const std::string& s, int& out) -> bool {
            if (s.empty()) return false;
            size_t i = 0;
            if (s[0] == '-' || s[0] == '+') i = 1;
            if (i >= s.size()) return false;
            for (size_t j = i; j < s.size(); j++) {
                if (s[j] < '0' || s[j] > '9') return false;
            }
            try { out = std::stoi(s); } catch (...) { return false; }
            return true;
        };

        if (f[0].empty() || f[1].empty()) {
            dungeonEditMessage = "A NÉV ÉS A RANG NEM LEHET ÜRES!";
            return;
        }
        int openOffset = 0, duration = 0;
        if (!parseWhole(f[2], openOffset) || !parseWhole(f[3], duration) ||
            duration < 1 || duration > 10000 || openOffset < -10000 || openOffset > 10000) {
            dungeonEditMessage = "HIBÁS IDŐ: nyitás -10000..10000 perc, időtartam 1..10000 perc!";
            return;
        }
        if (f[4].empty()) f[4] = "Nincs ellenfél";

        DungeonEntry& d = state.dungeons[dungeonEditIndex];
        d.name = f[0];
        d.rank = f[1];
        d.openOffsetMin = openOffset;
        d.durationMin = duration;
        d.enemies = f[4];
        long long now = (long long)std::time(nullptr);
        d.openEpoch = now - (long long)openOffset * 60;
        d.closeEpoch = d.openEpoch + (long long)duration * 60;
        state.SaveDungeons("dungeons.tsv");
        dungeonEditing = false;
        ShowToast("DUNGEON MENTVE: " + d.code, true, 3.5f);
    }

    void HandleDungeonEditInput(SystemState& state) {
        int ch;
        while ((ch = GetCharPressed()) > 0) {
            if (ch >= 32 && ch <= 0x17F) {
                std::string& field = dungeonEditFields[dungeonEditFocus];
                size_t maxLen = (dungeonEditFocus == 4) ? 220 : 70;
                if (field.size() + 2 <= maxLen) AppendUtf8(field, (unsigned int)ch);
            }
        }
        if (IsKeyPressed(KEY_BACKSPACE)) {
            PopUtf8(dungeonEditFields[dungeonEditFocus]);
        }
        if (IsKeyPressed(KEY_TAB)) {
            dungeonEditFocus = (dungeonEditFocus + 1) % 5;
        }
        if (IsKeyPressed(KEY_ESCAPE)) {
            dungeonEditing = false;
            return;
        }
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
            SaveDungeonEdit(state);
            return;
        }
        if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) return;
        Vector2 mouse = GetUIMouse();
        for (int i = 0; i < 5; i++) {
            if (CheckCollisionPointRec(mouse, DungeonEditFieldRect(i))) {
                dungeonEditFocus = i;
                return;
            }
        }
        if (CheckCollisionPointRec(mouse, DungeonEditSaveRect())) {
            SaveDungeonEdit(state);
            return;
        }
        if (CheckCollisionPointRec(mouse, DungeonEditCancelRect())) {
            dungeonEditing = false;
        }
    }

    void RestartDungeon(SystemState& state) {
        if (selectedDungeon < 0 || selectedDungeon >= (int)state.dungeons.size()) return;
        DungeonEntry& d = state.dungeons[selectedDungeon];
        long long now = (long long)std::time(nullptr);
        d.openOffsetMin = 0;
        d.openEpoch = now;
        d.closeEpoch = now + (long long)d.durationMin * 60;
        ShowToast("DUNGEON ÚJRAINDÍTVA: " + d.code, true, 3.0f);
    }

    void CloseDungeonNow(SystemState& state) {
        if (selectedDungeon < 0 || selectedDungeon >= (int)state.dungeons.size()) return;
        DungeonEntry& d = state.dungeons[selectedDungeon];
        long long now = (long long)std::time(nullptr);
        if (now >= d.openEpoch && now < d.closeEpoch) {
            d.openOffsetMin = d.durationMin;
            d.openEpoch = now - (long long)d.durationMin * 60;
            d.closeEpoch = now;
            ShowToast("DUNGEON LEZÁRVA: " + d.code, true, 3.0f);
        } else if (now < d.openEpoch) {
            d.openOffsetMin = d.durationMin + 1;
            d.openEpoch = now - (long long)(d.durationMin + 1) * 60;
            d.closeEpoch = d.openEpoch + (long long)d.durationMin * 60;
            ShowToast("DUNGEON LEZÁRVA: " + d.code, true, 3.0f);
        } else {
            ShowToast("A DUNGEON MÁR ZÁRVA VAN", false, 2.0f);
        }
    }

    // --------------------------------------------------- Inventory / piac logika
    std::vector<int> InventoryIndices(const SystemState& state) const {
        std::vector<int> out;
        for (int i = 0; i < (int)state.items.size(); i++) {
            if (state.items[i].quantity > 0) out.push_back(i);
        }
        return out;
    }

    static int EquipSlotIndex(const std::string& type) {
        if (type == "Fegyver") return 0;
        if (type == "Páncél") return 1;
        if (type == "Kiegészítő" || type == "Ékszer" || type == "Relikvia") return 2;
        return -1;
    }

    static bool IsEquippedItem(const SystemState& state, const std::string& code) {
        return (!code.empty() && (state.equipWeapon == code || state.equipArmor == code ||
                                  state.equipAccessory == code));
    }

    void ToggleEquipSelected(SystemState& state) {
        auto inv = InventoryIndices(state);
        if (inv.empty() || selectedInventory < 0 || selectedInventory >= (int)inv.size()) {
            ShowToast("NINCS KIVÁLASZTOTT TÁRGY!", false, 2.5f);
            return;
        }
        int itemIdx = inv[selectedInventory];
        const ItemEntry& it = state.items[itemIdx];
        int slot = EquipSlotIndex(it.type);
        if (slot < 0) {
            ShowToast("EZ A TÁRGY NEM FELSZERELHETŐ!", false, 2.5f);
            return;
        }
        std::string& slotRef = (slot == 0) ? state.equipWeapon
                              : (slot == 1) ? state.equipArmor
                                            : state.equipAccessory;
        if (slotRef == it.code) {
            slotRef.clear();
            ShowToast("LEVÉVE: " + it.name, true, 2.5f);
        } else {
            slotRef = it.code;
            ShowToast("FELSZERELVE: " + it.name, true, 2.5f);
        }
    }

    static Color RarityColor(const std::string& rarity) {
        if (rarity.find("S-rang") != std::string::npos) return Color{255, 203, 0, 255};
        if (rarity.find("A-rang") != std::string::npos) return Color{205, 110, 255, 255};
        if (rarity.find("B-rang") != std::string::npos) return Color{92, 190, 255, 255};
        if (rarity.find("C-rang") != std::string::npos) return Color{0, 228, 48, 255};
        return Color{160, 180, 205, 255};
    }

    void ClampInventorySelection(const SystemState& state) {
        auto inv = InventoryIndices(state);
        int n = (int)inv.size();
        if (n == 0) { selectedInventory = 0; inventoryScroll = 0; return; }
        selectedInventory = std::max(0, std::min(selectedInventory, n - 1));
        int maxScroll = std::max(0, n - MarketVisibleRows);
        inventoryScroll = std::max(0, std::min(inventoryScroll, maxScroll));
        if (selectedInventory < inventoryScroll) inventoryScroll = selectedInventory;
        if (selectedInventory >= inventoryScroll + MarketVisibleRows)
            inventoryScroll = selectedInventory - MarketVisibleRows + 1;
        inventoryScroll = std::max(0, std::min(inventoryScroll, maxScroll));
    }

    void SelectInventory(const SystemState& state, int index) {
        auto inv = InventoryIndices(state);
        if (inv.empty()) return;
        selectedInventory = std::max(0, std::min(index, (int)inv.size() - 1));
        ClampInventorySelection(state);
    }

    void RebuildMarketFilter(const SystemState& state) {
        marketFiltered.clear();
        std::string needle = FoldSearch(marketSearch);
        for (int i = 0; i < (int)state.items.size(); i++) {
            const ItemEntry& it = state.items[i];
            if (!needle.empty()) {
                std::string hay = FoldSearch(it.code + " " + it.name + " " + it.type + " " + it.rarity + " " + it.effect);
                if (hay.find(needle) == std::string::npos) continue;
            }
            marketFiltered.push_back(i);
        }
        marketFilterDirty = false;
        ClampMarketSelection(state);
    }

    void EnsureMarketFilter(const SystemState& state) {
        if (marketFilterDirty || marketFiltered.empty()) {
            if (marketFilterDirty || state.items.empty()) RebuildMarketFilter(state);
        }
    }

    void ClampMarketSelection(const SystemState& state) {
        (void)state;
        int n = (int)marketFiltered.size();
        if (n == 0) { selectedMarket = 0; marketScroll = 0; return; }
        selectedMarket = std::max(0, std::min(selectedMarket, n - 1));
        int maxScroll = std::max(0, n - MarketVisibleRows);
        marketScroll = std::max(0, std::min(marketScroll, maxScroll));
        if (selectedMarket < marketScroll) marketScroll = selectedMarket;
        if (selectedMarket >= marketScroll + MarketVisibleRows)
            marketScroll = selectedMarket - MarketVisibleRows + 1;
        marketScroll = std::max(0, std::min(marketScroll, maxScroll));
    }

    void SelectMarket(const SystemState& state, int index) {
        if (marketFiltered.empty()) return;
        selectedMarket = std::max(0, std::min(index, (int)marketFiltered.size() - 1));
        ClampMarketSelection(state);
    }

    int MarketItemIndex(const SystemState& state) const {
        (void)state;
        if (marketFiltered.empty()) return -1;
        int pos = std::max(0, std::min(selectedMarket, (int)marketFiltered.size() - 1));
        return marketFiltered[pos];
    }

    void DoBuy(SystemState& state) {
        EnsureMarketFilter(state);
        int itemIdx = MarketItemIndex(state);
        if (itemIdx < 0) {
            marketMessage = "NINCS KIVÁLASZTOTT PIACI TÁRGY!";
            marketMessageGood = false;
            return;
        }
        std::string msg;
        bool ok = state.BuyItem(itemIdx, msg);
        marketMessage = msg;
        marketMessageGood = ok;
    }

    void DoSell(SystemState& state) {
        auto inv = InventoryIndices(state);
        if (inv.empty() || selectedInventory < 0 || selectedInventory >= (int)inv.size()) {
            marketMessage = "NINCS ELADHATÓ TÁRGY A HÁTIZSÁKBAN!";
            marketMessageGood = false;
            return;
        }
        std::string msg;
        int idx = inv[selectedInventory];
        bool ok = state.SellItem(idx, msg);
        marketMessage = msg;
        marketMessageGood = ok;
        ClampInventorySelection(state);
    }

    void DoTrade(SystemState& state) {
        auto inv = InventoryIndices(state);
        if (inv.empty() || selectedInventory < 0 || selectedInventory >= (int)inv.size()) {
            marketMessage = "NINCS CSERÉLHETŐ TÁRGY A HÁTIZSÁKBAN!";
            marketMessageGood = false;
            return;
        }
        EnsureMarketFilter(state);
        int invIdx = inv[selectedInventory];
        int mktIdx = MarketItemIndex(state);
        if (mktIdx < 0) {
            marketMessage = "NINCS KIVÁLASZTOTT PIACI TÁRGY!";
            marketMessageGood = false;
            return;
        }
        std::string msg;
        bool ok = state.TradeItem(invIdx, mktIdx, msg);
        marketMessage = msg;
        marketMessageGood = ok;
        ClampInventorySelection(state);
        ClampMarketSelection(state);
    }

    // --------------------------------------------------- Online piac logika
    void LoadServerConfig() {
        std::string s = SystemState::TrimCopy(ReadTextFile("server_url.txt"));
        if (s.empty()) s = SystemState::TrimCopy(ReadTextFile("server.txt"));
        if (!s.empty()) onlineServer = s;
    }

    void SaveServerConfig() {
        WriteTextFile("server_url.txt", onlineServer + "\n");
    }

    static int FindItemByCode(const SystemState& state, const std::string& code) {
        for (int i = 0; i < (int)state.items.size(); i++) {
            if (state.items[i].code == code) return i;
        }
        return -1;
    }

    void ClampOnlineSelections(const SystemState& state) {
        auto inv = InventoryIndices(state);
        int invN = (int)inv.size();
        if (invN <= 0) {
            onlineSelectedInv = 0;
            onlineScrollInv = 0;
        } else {
            onlineSelectedInv = std::max(0, std::min(onlineSelectedInv, invN - 1));
            int maxScroll = std::max(0, invN - OnlineTopVisibleRows);
            onlineScrollInv = std::max(0, std::min(onlineScrollInv, maxScroll));
            if (onlineSelectedInv < onlineScrollInv) onlineScrollInv = onlineSelectedInv;
            if (onlineSelectedInv >= onlineScrollInv + OnlineTopVisibleRows)
                onlineScrollInv = onlineSelectedInv - OnlineTopVisibleRows + 1;
            onlineScrollInv = std::max(0, std::min(onlineScrollInv, maxScroll));
        }
        int wantN = (int)state.items.size();
        if (wantN <= 0) {
            onlineSelectedWant = 0;
            onlineScrollWant = 0;
        } else {
            onlineSelectedWant = std::max(0, std::min(onlineSelectedWant, wantN - 1));
            int maxScroll = std::max(0, wantN - OnlineTopVisibleRows);
            onlineScrollWant = std::max(0, std::min(onlineScrollWant, maxScroll));
            if (onlineSelectedWant < onlineScrollWant) onlineScrollWant = onlineSelectedWant;
            if (onlineSelectedWant >= onlineScrollWant + OnlineTopVisibleRows)
                onlineScrollWant = onlineSelectedWant - OnlineTopVisibleRows + 1;
            onlineScrollWant = std::max(0, std::min(onlineScrollWant, maxScroll));
        }
        int listN = (int)onlineListings.size();
        if (listN <= 0) {
            onlineSelectedListing = 0;
            onlineScrollListing = 0;
        } else {
            onlineSelectedListing = std::max(0, std::min(onlineSelectedListing, listN - 1));
            int maxScroll = std::max(0, listN - OnlineListingVisibleRows);
            onlineScrollListing = std::max(0, std::min(onlineScrollListing, maxScroll));
            if (onlineSelectedListing < onlineScrollListing) onlineScrollListing = onlineSelectedListing;
            if (onlineSelectedListing >= onlineScrollListing + OnlineListingVisibleRows)
                onlineScrollListing = onlineSelectedListing - OnlineListingVisibleRows + 1;
            onlineScrollListing = std::max(0, std::min(onlineScrollListing, maxScroll));
        }
    }

    void OnlineSelectInv(const SystemState& state, int index) {
        auto inv = InventoryIndices(state);
        if (inv.empty()) return;
        onlineSelectedInv = std::max(0, std::min(index, (int)inv.size() - 1));
        ClampOnlineSelections(state);
    }

    void OnlineSelectWant(const SystemState& state, int index) {
        if (state.items.empty()) return;
        onlineSelectedWant = std::max(0, std::min(index, (int)state.items.size() - 1));
        ClampOnlineSelections(state);
    }

    void OnlineSelectListing(const SystemState& state, int index) {
        if (onlineListings.empty()) return;
        onlineSelectedListing = std::max(0, std::min(index, (int)onlineListings.size() - 1));
        ClampOnlineSelections(state);
    }

    void OpenOnline(SystemState& state) {
        activeWindow = Window::Online;
        onlineUrlFocused = false;
        onlineFocus = 0;
        onlineMessage.clear();
        ClampOnlineSelections(state);
        bool local = onlineServer.find("127.0.0.1") != std::string::npos ||
                     onlineServer.find("localhost") != std::string::npos;
        if (state.embeddedServerRunning && local) OnlineFetch(state);
    }

    void OnlineFetch(SystemState& state) {
        onlineServer = SystemState::TrimCopy(onlineServer);
        SaveServerConfig();
        std::string msg;
        std::vector<TradeListing> fresh;
        bool ok = TradeFetchListings(onlineServer, fresh, msg);
        if (!ok) {
            onlineConnected = false;
            onlineStatusText = "NINCS KAPCSOLAT";
            onlineMessage = msg;
            onlineMessageGood = false;
            return;
        }

        onlineListings = std::move(fresh);
        onlineConnected = true;

        std::string collectedInfo;
        std::string user = loginUser.empty() ? "jatekos" : loginUser;
        std::vector<TradeClaim> claims;
        std::string claimMsg;
        if (TradeCollectClaims(onlineServer, user, claims, claimMsg)) {
            for (const auto& c : claims) {
                int idx = FindItemByCode(state, c.itemCode);
                if (idx >= 0) {
                    state.items[idx].quantity += c.qty;
                    if (!collectedInfo.empty()) collectedInfo += ", ";
                    collectedInfo += "+" + std::to_string(c.qty) + " " +
                                     (c.itemName.empty() ? state.items[idx].name : c.itemName);
                }
            }
        }

        onlineStatusText = "KAPCSOLATBAN · " + std::to_string(onlineListings.size()) + " aktív ajánlat";
        onlineMessage = "SZERVER ELÉRVE";
        if (!collectedInfo.empty()) onlineMessage += " · JÓVÁÍRÁS: " + collectedInfo;
        onlineMessageGood = true;
        ClampOnlineSelections(state);
    }

    void OnlineOffer(SystemState& state) {
        if (onlineServer.empty()) {
            onlineMessage = "NINCS MEGADVA SZERVER URL!";
            onlineMessageGood = false;
            return;
        }
        auto inv = InventoryIndices(state);
        if (inv.empty() || onlineSelectedInv < 0 || onlineSelectedInv >= (int)inv.size()) {
            onlineMessage = "NINCS FELAJÁNLHATÓ TÁRGY A HÁTIZSÁKBAN!";
            onlineMessageGood = false;
            return;
        }
        if (state.items.empty()) return;
        int haveIdx = inv[std::max(0, std::min(onlineSelectedInv, (int)inv.size() - 1))];
        int wantIdx = std::max(0, std::min(onlineSelectedWant, (int)state.items.size() - 1));
        if (haveIdx == wantIdx) {
            onlineMessage = "UGYANAZT A TÁRGYAT NEM AJÁNLHATOD FEL!";
            onlineMessageGood = false;
            return;
        }
        std::string user = loginUser.empty() ? "jatekos" : loginUser;
        TradeListing created;
        std::string msg;
        bool ok = TradeCreateListing(onlineServer, user, state.items[haveIdx].code, 1,
                                     state.items[wantIdx].code, 1, created, msg);
        if (!ok) {
            onlineMessage = msg;
            onlineMessageGood = false;
            return;
        }
        state.items[haveIdx].quantity--; // a felajánlott tárgy a csere idejére zárolva
        onlineListings.push_back(created);
        onlineConnected = true;
        onlineSelectedListing = (int)onlineListings.size() - 1;
        onlineFocus = 2;
        onlineStatusText = "KAPCSOLATBAN · " + std::to_string(onlineListings.size()) + " aktív ajánlat";
        onlineMessage = "AJÁNLAT FELADVA #" + std::to_string(created.id) + ": " +
                        created.haveName + " -> " + created.wantName + " (tárgy zárolva)";
        onlineMessageGood = true;
        ClampOnlineSelections(state);
    }

    void OnlineAccept(SystemState& state) {
        if (onlineListings.empty() || onlineSelectedListing < 0 ||
            onlineSelectedListing >= (int)onlineListings.size()) {
            onlineMessage = "NINCS KIVÁLASZTOTT AJÁNLAT!";
            onlineMessageGood = false;
            return;
        }
        const TradeListing listing = onlineListings[onlineSelectedListing];
        std::string user = loginUser.empty() ? "jatekos" : loginUser;
        if (listing.seller == user) {
            onlineMessage = "A SAJÁT AJÁNLATODAT NEM FOGADHATOD EL!";
            onlineMessageGood = false;
            return;
        }
        int wantIdx = FindItemByCode(state, listing.wantCode);
        int haveIdx = FindItemByCode(state, listing.haveCode);
        if (wantIdx < 0 || haveIdx < 0) {
            onlineMessage = "ISMERETLEN TÁRGY AZ AJÁNLATBAN!";
            onlineMessageGood = false;
            return;
        }
        if (state.items[wantIdx].quantity < listing.wantQty) {
            onlineMessage = "NINCS ELÉG TÁRGYAD: " + state.items[wantIdx].name + " x" +
                            std::to_string(listing.wantQty) + " KELL!";
            onlineMessageGood = false;
            return;
        }
        TradeListing accepted;
        std::string msg;
        bool ok = TradeAcceptListing(onlineServer, listing.id, user, accepted, msg);
        if (!ok) {
            onlineMessage = msg;
            onlineMessageGood = false;
            return;
        }
        state.items[wantIdx].quantity -= listing.wantQty;
        state.items[haveIdx].quantity += listing.haveQty;
        onlineListings.erase(onlineListings.begin() + onlineSelectedListing);
        onlineMessage = "SIKERES CSERE #" + std::to_string(listing.id) + ": -" +
                        std::to_string(listing.wantQty) + " " + listing.wantName + "  +" +
                        std::to_string(listing.haveQty) + " " + listing.haveName;
        onlineMessageGood = true;
        onlineStatusText = "KAPCSOLATBAN · " + std::to_string(onlineListings.size()) + " aktív ajánlat";
        ClampOnlineSelections(state);
    }

    void OnlineCancel(SystemState& state) {
        if (onlineListings.empty() || onlineSelectedListing < 0 ||
            onlineSelectedListing >= (int)onlineListings.size()) {
            onlineMessage = "NINCS KIVÁLASZTOTT AJÁNLAT!";
            onlineMessageGood = false;
            return;
        }
        const TradeListing listing = onlineListings[onlineSelectedListing];
        std::string user = loginUser.empty() ? "jatekos" : loginUser;
        if (listing.seller != user) {
            onlineMessage = "CSAK A SAJÁT AJÁNLATODAT TÖRÖLHETED!";
            onlineMessageGood = false;
            return;
        }
        std::string msg;
        if (!TradeCancelListing(onlineServer, listing.id, user, msg)) {
            onlineMessage = msg;
            onlineMessageGood = false;
            return;
        }
        int haveIdx = FindItemByCode(state, listing.haveCode);
        if (haveIdx >= 0) state.items[haveIdx].quantity += listing.haveQty; // zárolt tárgy visszaadása
        onlineListings.erase(onlineListings.begin() + onlineSelectedListing);
        onlineMessage = "AJÁNLAT TÖRÖLVE #" + std::to_string(listing.id) + " (tárgy visszakapva)";
        onlineMessageGood = true;
        onlineStatusText = "KAPCSOLATBAN · " + std::to_string(onlineListings.size()) + " aktív ajánlat";
        ClampOnlineSelections(state);
    }

    // ------------------------------------------------------- Lobbi / klán logika
    void ClampLobbySelections(const SystemState& state) {
        int lobN = (int)lobbies.size();
        if (lobN <= 0) {
            selectedLobby = 0;
            lobbyScroll = 0;
        } else {
            selectedLobby = std::max(0, std::min(selectedLobby, lobN - 1));
            int maxScroll = std::max(0, lobN - LobbyListVisibleRows);
            lobbyScroll = std::max(0, std::min(lobbyScroll, maxScroll));
            if (selectedLobby < lobbyScroll) lobbyScroll = selectedLobby;
            if (selectedLobby >= lobbyScroll + LobbyListVisibleRows)
                lobbyScroll = selectedLobby - LobbyListVisibleRows + 1;
            lobbyScroll = std::max(0, std::min(lobbyScroll, maxScroll));
        }

        int plN = (int)state.players.size();
        if (plN <= 0) {
            selectedLobbyPlayer = 0;
            lobbyPlayerScroll = 0;
        } else {
            selectedLobbyPlayer = std::max(0, std::min(selectedLobbyPlayer, plN - 1));
            int maxScroll = std::max(0, plN - LobbyPlayerVisibleRows);
            lobbyPlayerScroll = std::max(0, std::min(lobbyPlayerScroll, maxScroll));
            if (selectedLobbyPlayer < lobbyPlayerScroll) lobbyPlayerScroll = selectedLobbyPlayer;
            if (selectedLobbyPlayer >= lobbyPlayerScroll + LobbyPlayerVisibleRows)
                lobbyPlayerScroll = selectedLobbyPlayer - LobbyPlayerVisibleRows + 1;
            lobbyPlayerScroll = std::max(0, std::min(lobbyPlayerScroll, maxScroll));
        }

        int invN = (int)lobbyInvites.size();
        if (invN <= 0) {
            selectedLobbyInvite = 0;
            lobbyInviteScroll = 0;
        } else {
            selectedLobbyInvite = std::max(0, std::min(selectedLobbyInvite, invN - 1));
            int maxScroll = std::max(0, invN - LobbyInviteVisibleRows);
            lobbyInviteScroll = std::max(0, std::min(lobbyInviteScroll, maxScroll));
            if (selectedLobbyInvite < lobbyInviteScroll) lobbyInviteScroll = selectedLobbyInvite;
            if (selectedLobbyInvite >= lobbyInviteScroll + LobbyInviteVisibleRows)
                lobbyInviteScroll = selectedLobbyInvite - LobbyInviteVisibleRows + 1;
            lobbyInviteScroll = std::max(0, std::min(lobbyInviteScroll, maxScroll));
        }
    }

    void LobbySelectLobby(const SystemState& state, int index) {
        if (lobbies.empty()) return;
        selectedLobby = std::max(0, std::min(index, (int)lobbies.size() - 1));
        ClampLobbySelections(state);
    }

    void LobbySelectPlayer(const SystemState& state, int index) {
        if (state.players.empty()) return;
        selectedLobbyPlayer = std::max(0, std::min(index, (int)state.players.size() - 1));
        ClampLobbySelections(state);
    }

    void LobbySelectInvite(const SystemState& state, int index) {
        if (lobbyInvites.empty()) return;
        selectedLobbyInvite = std::max(0, std::min(index, (int)lobbyInvites.size() - 1));
        ClampLobbySelections(state);
    }

    void OpenLobby(SystemState& state) {
        activeWindow = Window::Lobby;
        lobbyNameFocused = false;
        lobbyFocus = 0;
        lobbyMessage.clear();
        ClampLobbySelections(state);
        bool local = onlineServer.find("127.0.0.1") != std::string::npos ||
                     onlineServer.find("localhost") != std::string::npos;
        if (state.embeddedServerRunning && local) LobbyRefresh(state);
    }

    void LobbyRefresh(SystemState& state) {
        onlineServer = SystemState::TrimCopy(onlineServer);
        SaveServerConfig();
        std::string user = loginUser.empty() ? "jatekos" : loginUser;
        std::vector<LobbyInfo> fresh;
        std::string msg;
        if (!TradeFetchLobbies(onlineServer, fresh, msg)) {
            lobbyConnected = false;
            lobbyStatusText = "NINCS KAPCSOLAT";
            lobbyMessage = msg;
            lobbyMessageGood = false;
            return;
        }
        lobbies = std::move(fresh);
        std::vector<LobbyInvite> freshInvites;
        std::string invMsg;
        if (TradeFetchInvites(onlineServer, user, freshInvites, invMsg)) {
            lobbyInvites = std::move(freshInvites);
        } else {
            lobbyInvites.clear();
        }
        lobbyConnected = true;
        lobbyStatusText = "KAPCSOLATBAN · " + std::to_string(lobbies.size()) + " lobbi · " +
                          std::to_string(lobbyInvites.size()) + " meghívás";
        lobbyMessage = "LOBBIK ÉS MEGHÍVÁSOK FRISSÍTVE";
        lobbyMessageGood = true;
        ClampLobbySelections(state);
    }

    void LobbyCreate(SystemState& state) {
        std::string name = SystemState::TrimCopy(lobbyNameInput);
        if (name.empty()) {
            lobbyMessage = "ADD MEG A KLÁN / LOBBI NEVÉT!";
            lobbyMessageGood = false;
            return;
        }
        std::string user = loginUser.empty() ? "jatekos" : loginUser;
        LobbyInfo created;
        std::string msg;
        if (!TradeCreateLobby(onlineServer, name, user, created, msg)) {
            lobbyMessage = msg;
            lobbyMessageGood = false;
            return;
        }
        lobbyNameInput.clear();
        lobbyFocus = 0;
        LobbyRefresh(state);
        for (int i = 0; i < (int)lobbies.size(); i++) {
            if (lobbies[i].id == created.id) {
                selectedLobby = i;
                break;
            }
        }
        lobbyMessage = "LOBBI / KLÁN LÉTREHOZVA: " + created.name;
        lobbyMessageGood = true;
        ClampLobbySelections(state);
    }

    void LobbyInviteSelectedPlayer(SystemState& state) {
        if (lobbies.empty() || selectedLobby < 0 || selectedLobby >= (int)lobbies.size()) {
            lobbyMessage = "NINCS KIVÁLASZTOTT LOBBI / KLÁN!";
            lobbyMessageGood = false;
            return;
        }
        if (state.players.empty() || selectedLobbyPlayer < 0 || selectedLobbyPlayer >= (int)state.players.size()) {
            lobbyMessage = "NINCS KIVÁLASZTOTT JÁTÉKOS!";
            lobbyMessageGood = false;
            return;
        }
        const LobbyInfo& lob = lobbies[selectedLobby];
        std::string user = loginUser.empty() ? "jatekos" : loginUser;
        std::string target = state.players[selectedLobbyPlayer].name;
        LobbyInvite inv;
        std::string msg;
        if (!TradeInviteToLobby(onlineServer, lob.id, user, target, inv, msg)) {
            lobbyMessage = msg;
            lobbyMessageGood = false;
            return;
        }
        lobbyMessage = "MEGHÍVÁS ELKÜLDVE: " + target + " -> " + lob.name;
        lobbyMessageGood = true;
    }

    void LobbyAcceptSelectedInvite(SystemState& state) {
        if (lobbyInvites.empty() || selectedLobbyInvite < 0 ||
            selectedLobbyInvite >= (int)lobbyInvites.size()) {
            lobbyMessage = "NINCS KIVÁLASZTOTT MEGHÍVÁS!";
            lobbyMessageGood = false;
            return;
        }
        LobbyInvite inv = lobbyInvites[selectedLobbyInvite];
        std::string user = loginUser.empty() ? "jatekos" : loginUser;
        LobbyInfo joined;
        std::string msg;
        if (!TradeAcceptInvite(onlineServer, inv.id, user, joined, msg)) {
            lobbyMessage = msg;
            lobbyMessageGood = false;
            return;
        }
        std::string done = "CSATLAKOZTÁL: " + joined.name + " (" + std::to_string(joined.members.size()) + " tag)";
        LobbyRefresh(state);
        for (int i = 0; i < (int)lobbies.size(); i++) {
            if (lobbies[i].id == joined.id) {
                selectedLobby = i;
                lobbyFocus = 0;
                break;
            }
        }
        lobbyMessage = done;
        lobbyMessageGood = true;
        ClampLobbySelections(state);
    }

    void LobbyDeclineSelectedInvite(SystemState& state) {
        if (lobbyInvites.empty() || selectedLobbyInvite < 0 ||
            selectedLobbyInvite >= (int)lobbyInvites.size()) {
            lobbyMessage = "NINCS KIVÁLASZTOTT MEGHÍVÁS!";
            lobbyMessageGood = false;
            return;
        }
        LobbyInvite inv = lobbyInvites[selectedLobbyInvite];
        std::string user = loginUser.empty() ? "jatekos" : loginUser;
        std::string msg;
        if (!TradeDeclineInvite(onlineServer, inv.id, user, msg)) {
            lobbyMessage = msg;
            lobbyMessageGood = false;
            return;
        }
        LobbyRefresh(state);
        lobbyMessage = "MEGHÍVÁS ELUTASÍTVA: " + inv.lobbyName;
        lobbyMessageGood = true;
        ClampLobbySelections(state);
    }

    void LobbyLeaveSelected(SystemState& state) {
        if (lobbies.empty() || selectedLobby < 0 || selectedLobby >= (int)lobbies.size()) {
            lobbyMessage = "NINCS KIVÁLASZTOTT LOBBI / KLÁN!";
            lobbyMessageGood = false;
            return;
        }
        LobbyInfo lob = lobbies[selectedLobby];
        std::string user = loginUser.empty() ? "jatekos" : loginUser;
        if (std::find(lob.members.begin(), lob.members.end(), user) == lob.members.end()) {
            lobbyMessage = "NEM VAGY TAGJA ENNEK A LOBBINAK!";
            lobbyMessageGood = false;
            return;
        }
        bool deleted = false;
        std::string msg;
        if (!TradeLeaveLobby(onlineServer, lob.id, user, deleted, msg)) {
            lobbyMessage = msg;
            lobbyMessageGood = false;
            return;
        }
        LobbyRefresh(state);
        lobbyMessage = deleted ? ("LOBBI / KLÁN TÖRÖLVE: " + lob.name) : ("KILÉPTÉL A LOBBYBÓL: " + lob.name);
        lobbyMessageGood = true;
        ClampLobbySelections(state);
    }

    // ---------------------------------------------------- Pet / bot / farm logika
    struct PetTaskDef {
        const char* name;
        const char* type;
        int duration;
        const char* rewardText;
        int gold;
        int xp;
        const char* itemCode;
        int itemQty;
    };

    static const std::vector<PetTaskDef>& PetTasks() {
        static const std::vector<PetTaskDef> tasks = {
            {"Őrjárat", "PET", 30, "2 500 ₩ + 40 XP", 2500, 40, "", 0},
            {"Kincs keresés", "PET", 40, "2× Gyógyfőzet", 0, 0, "IT-014", 2},
            {"Piaci figyelő", "BOT", 35, "3 500 ₩", 3500, 0, "", 0},
            {"XP gyűjtés", "BOT", 40, "80 XP", 0, 80, "", 0},
            {"Arany farm", "FARM BOT", 25, "6 000 ₩", 6000, 0, "", 0},
            {"Tárgy farm", "FARM BOT", 35, "2× Mana ital", 0, 0, "IT-008", 2},
            {"XP farm", "FARM BOT", 40, "120 XP", 0, 120, "", 0},
            {"Bounty vadászat", "SPECKÓ", 45, "30 000 ₩", 30000, 0, "", 0},
            {"Boss farm", "SPECKÓ", 60, "1× Sárkány pikkely + 150 XP", 0, 150, "IT-011", 1},
            {"Klán erősítés", "SPECKÓ", 50, "5 000 ₩ + 100 XP", 5000, 100, "", 0}
        };
        return tasks;
    }

    static std::vector<int> AllowedPetTasks(const std::string& type) {
        std::vector<int> out;
        const auto& tasks = PetTasks();
        for (int i = 0; i < (int)tasks.size(); i++) {
            if (type == tasks[i].type) out.push_back(i);
        }
        return out;
    }

    static const char* PetTypeName(int type) {
        static const char* names[4] = {"PET", "BOT", "FARM BOT", "SPECKÓ"};
        return names[std::max(0, std::min(type, 3))];
    }

    static Color PetTypeColor(const std::string& type) {
        if (type == "PET") return Color{0, 228, 48, 255};
        if (type == "BOT") return Color{92, 190, 255, 255};
        if (type == "FARM BOT") return Color{255, 203, 0, 255};
        if (type == "SPECKÓ") return Color{205, 110, 255, 255};
        return Color{180, 195, 215, 255};
    }

    void ClampPetSelections(const SystemState& state) {
        int n = (int)state.pets.size();
        if (n <= 0) { selectedPet = 0; petScroll = 0; selectedPetTask = 0; return; }
        selectedPet = std::max(0, std::min(selectedPet, n - 1));
        int maxScroll = std::max(0, n - PetListVisibleRows);
        petScroll = std::max(0, std::min(petScroll, maxScroll));
        if (selectedPet < petScroll) petScroll = selectedPet;
        if (selectedPet >= petScroll + PetListVisibleRows) petScroll = selectedPet - PetListVisibleRows + 1;
        petScroll = std::max(0, std::min(petScroll, maxScroll));
        auto allowed = AllowedPetTasks(state.pets[selectedPet].type);
        if (allowed.empty()) selectedPetTask = 0;
        else selectedPetTask = std::max(0, std::min(selectedPetTask, (int)allowed.size() - 1));
    }

    void PetSelectEntity(const SystemState& state, int index) {
        if (state.pets.empty()) return;
        if (index < 0 || index >= (int)state.pets.size()) return;
        if (selectedPet != index) selectedPetTask = 0;
        selectedPet = index;
        ClampPetSelections(state);
    }

    void OpenPets(SystemState& state) {
        activeWindow = Window::Pets;
        petNameFocused = false;
        petFocus = 0;
        petMessage.clear();
        ClampPetSelections(state);
    }

    void CreatePet(SystemState& state) {
        std::string name = SystemState::TrimCopy(petNameInput);
        if (name.empty()) { petMessage = "ADD MEG A PET / BOT NEVÉT!"; petMessageGood = false; return; }
        if (state.pets.size() >= 12) { petMessage = "MAX 12 PET / BOT LEHET!"; petMessageGood = false; return; }
        for (const auto& p : state.pets) {
            if (p.name == name) { petMessage = "MÁR VAN ILYEN NEVŰ PET / BOT!"; petMessageGood = false; return; }
        }
        PetBot pb;
        pb.name = name;
        pb.type = PetTypeName(petNewType);
        state.pets.push_back(pb);
        selectedPet = (int)state.pets.size() - 1;
        selectedPetTask = 0;
        petFocus = 0;
        petNameInput.clear();
        petMessage = "LÉTREHOZVA: " + name + " (" + pb.type + ")";
        petMessageGood = true;
        ClampPetSelections(state);
    }

    void StartPetTask(SystemState& state) {
        if (state.pets.empty()) return;
        int idx = std::max(0, std::min(selectedPet, (int)state.pets.size() - 1));
        PetBot& pet = state.pets[idx];
        if (pet.taskId >= 0) {
            petMessage = "ELŐBB SZEDD BE A JUTALMAT, VAGY SZAKÍTSD MEG A FELADATOT!";
            petMessageGood = false;
            return;
        }
        auto allowed = AllowedPetTasks(pet.type);
        if (allowed.empty()) { petMessage = "NINCS ELÉRHETŐ FELADAT EHHEZ A TÍPUSHOZ!"; petMessageGood = false; return; }
        int taskIndex = allowed[std::max(0, std::min(selectedPetTask, (int)allowed.size() - 1))];
        const PetTaskDef& def = PetTasks()[taskIndex];
        long long now = (long long)std::time(nullptr);
        pet.taskId = taskIndex;
        pet.taskStarted = now;
        pet.taskEnds = now + def.duration;
        petMessage = "FELADAT ELINDÍTVA: " + pet.name + " -> " + def.name + " (" + std::to_string(def.duration) + " mp)";
        petMessageGood = true;
    }

    void CollectPetTask(SystemState& state) {
        if (state.pets.empty()) return;
        int idx = std::max(0, std::min(selectedPet, (int)state.pets.size() - 1));
        PetBot& pet = state.pets[idx];
        if (pet.taskId < 0) { petMessage = "NINCS FOLYAMATBAN LÉVŐ FELADAT!"; petMessageGood = false; return; }
        long long now = (long long)std::time(nullptr);
        if (now < pet.taskEnds) {
            long long rem = pet.taskEnds - now;
            petMessage = "A FELADAT MÉG FOLYAMATBAN VAN! HÁTRALÉVŐ: " + std::to_string(rem) + " mp";
            petMessageGood = false;
            return;
        }
        const PetTaskDef& def = PetTasks()[pet.taskId];
        state.gold += def.gold;
        std::string extra;
        if (def.xp > 0) {
            int levels = state.AddXp(def.xp);
            if (levels > 0) extra = " | SZINTLÉPÉS! ÚJ SZINT: " + std::to_string(state.level);
        }
        if (def.itemCode && def.itemCode[0] != '\0' && def.itemQty > 0) {
            int itemIdx = FindItemByCode(state, def.itemCode);
            if (itemIdx >= 0) state.items[itemIdx].quantity += def.itemQty;
        }
        petMessage = "JUTALOM BESZEDVE (" + pet.name + "): " + def.rewardText + extra;
        petMessageGood = true;
        pet.taskId = -1;
        pet.taskStarted = 0;
        pet.taskEnds = 0;
        pet.cycles++;
        ClampInventorySelection(state);
        ClampOnlineSelections(state);
    }

    void AbortPetTask(SystemState& state) {
        if (state.pets.empty()) return;
        int idx = std::max(0, std::min(selectedPet, (int)state.pets.size() - 1));
        PetBot& pet = state.pets[idx];
        if (pet.taskId < 0) { petMessage = "NINCS MEGSZAKÍTHATÓ FELADAT!"; petMessageGood = false; return; }
        pet.taskId = -1;
        pet.taskStarted = 0;
        pet.taskEnds = 0;
        petMessage = "FELADAT MEGSZAKÍTVA: " + pet.name;
        petMessageGood = true;
    }

    // ------------------------------------------------------- Árnyéksereg logika
    struct ShadowCandidateDef {
        std::string gateCode, gateName, shadowName, grade;
        int cost = 0;
    };

    static std::vector<ShadowCandidateDef> ShadowCandidates(const SystemState& state) {
        static const char* names[12] = {
            "Goblin Árnyék", "Vérfarkas Árnyék", "Kőgólem Árnyék", "Ork Árnyék",
            "Démon Őr Árnyék", "Kamish Árnyék", "Jégtündér Árnyék", "Igris",
            "Kőszobor Árnyék", "Démon Király Árnyék", "Beru", "Antares Árnyék"
        };
        static const char* grades[12] = {
            "E-rang", "D-rang", "C-rang", "B-rang", "A-rang", "S-rang",
            "B-rang", "B-rang", "E-rang", "A-rang", "S-rang", "MONARCHA"
        };
        static const int costs[12] = {
            500, 1000, 2500, 5000, 12000, 30000, 5000, 8000, 700, 15000, 35000, 80000
        };
        std::vector<ShadowCandidateDef> out;
        for (int i = 0; i < (int)state.gates.size() && i < 12; i++) {
            ShadowCandidateDef c;
            c.gateCode = state.gates[i].code;
            c.gateName = state.gates[i].name;
            c.shadowName = names[i];
            c.grade = grades[i];
            c.cost = costs[i];
            out.push_back(c);
        }
        return out;
    }

    static bool HasShadow(const SystemState& state, const std::string& name) {
        for (const auto& s : state.shadows) {
            if (s.name == name) return true;
        }
        return false;
    }

    static int ShadowUpgradeCost(const ShadowUnit& s) {
        return SystemState::ShadowGradePower(s.grade) * (s.level + 1) * 50;
    }

    static Color ShadowGradeColor(const std::string& grade) {
        if (grade == "MONARCHA") return Color{255, 90, 90, 255};
        if (grade == "S-rang") return Color{255, 203, 0, 255};
        if (grade == "A-rang") return Color{205, 110, 255, 255};
        if (grade == "B-rang") return Color{92, 190, 255, 255};
        if (grade == "C-rang") return Color{0, 228, 48, 255};
        if (grade == "D-rang") return Color{170, 230, 180, 255};
        return Color{170, 185, 205, 255};
    }

    void ClampShadowSelections(const SystemState& state) {
        int cn = std::min(12, (int)state.gates.size());
        if (cn <= 0) {
            selectedShadowCandidate = 0;
            shadowCandidateScroll = 0;
        } else {
            selectedShadowCandidate = std::max(0, std::min(selectedShadowCandidate, cn - 1));
            int maxScroll = std::max(0, cn - ShadowCandidateVisibleRows);
            shadowCandidateScroll = std::max(0, std::min(shadowCandidateScroll, maxScroll));
            if (selectedShadowCandidate < shadowCandidateScroll)
                shadowCandidateScroll = selectedShadowCandidate;
            if (selectedShadowCandidate >= shadowCandidateScroll + ShadowCandidateVisibleRows)
                shadowCandidateScroll = selectedShadowCandidate - ShadowCandidateVisibleRows + 1;
            shadowCandidateScroll = std::max(0, std::min(shadowCandidateScroll, maxScroll));
        }
        int sn = (int)state.shadows.size();
        if (sn <= 0) {
            selectedShadowUnit = 0;
            shadowUnitScroll = 0;
        } else {
            selectedShadowUnit = std::max(0, std::min(selectedShadowUnit, sn - 1));
            int maxScroll = std::max(0, sn - ShadowArmyVisibleRows);
            shadowUnitScroll = std::max(0, std::min(shadowUnitScroll, maxScroll));
            if (selectedShadowUnit < shadowUnitScroll) shadowUnitScroll = selectedShadowUnit;
            if (selectedShadowUnit >= shadowUnitScroll + ShadowArmyVisibleRows)
                shadowUnitScroll = selectedShadowUnit - ShadowArmyVisibleRows + 1;
            shadowUnitScroll = std::max(0, std::min(shadowUnitScroll, maxScroll));
        }
    }

    void ShadowSelectCandidate(const SystemState& state, int index) {
        int cn = std::min(12, (int)state.gates.size());
        if (cn <= 0) return;
        selectedShadowCandidate = std::max(0, std::min(index, cn - 1));
        ClampShadowSelections(state);
    }

    void ShadowSelectUnit(const SystemState& state, int index) {
        if (state.shadows.empty()) return;
        selectedShadowUnit = std::max(0, std::min(index, (int)state.shadows.size() - 1));
        ClampShadowSelections(state);
    }

    void OpenShadows(SystemState& state) {
        activeWindow = Window::Shadows;
        shadowFocus = 0;
        shadowMessage.clear();
        ClampShadowSelections(state);
    }

    void ExtractSelectedShadow(SystemState& state) {
        auto cands = ShadowCandidates(state);
        if (cands.empty()) return;
        int idx = std::max(0, std::min(selectedShadowCandidate, (int)cands.size() - 1));
        const ShadowCandidateDef& c = cands[idx];
        if (!state.gates[idx].completed) {
            shadowMessage = "A KAPU MÉG NEM TELJESÍTVE – ELŐBB TELJESÍTSD A KÜLDETÉSEKNÉL!";
            shadowMessageGood = false;
            return;
        }
        if (HasShadow(state, c.shadowName)) {
            shadowMessage = "EZT AZ ÁRNYÉKOT MÁR KINYERTED!";
            shadowMessageGood = false;
            return;
        }
        if (state.gold < c.cost) {
            shadowMessage = "NINCS ELÉG ARANY: " + FormatMoney(c.cost) + " KELL!";
            shadowMessageGood = false;
            return;
        }
        state.gold -= c.cost;
        ShadowUnit u;
        u.name = c.shadowName;
        u.grade = c.grade;
        u.level = 1;
        u.source = c.gateCode;
        state.shadows.push_back(u);
        selectedShadowUnit = (int)state.shadows.size() - 1;
        shadowMessage = "ÁRNYÉK KINYERVE: " + c.shadowName + " (" + c.grade + ")";
        shadowMessageGood = true;
        ClampShadowSelections(state);
    }

    void LevelUpSelectedShadow(SystemState& state) {
        if (state.shadows.empty()) {
            shadowMessage = "NINCS KIVÁLASZTOTT ÁRNYÉK!";
            shadowMessageGood = false;
            return;
        }
        int idx = std::max(0, std::min(selectedShadowUnit, (int)state.shadows.size() - 1));
        ShadowUnit& s = state.shadows[idx];
        if (s.level >= 10) {
            shadowMessage = "MAX SZINT (10) ELÉRVE!";
            shadowMessageGood = false;
            return;
        }
        int cost = ShadowUpgradeCost(s);
        if (state.gold < cost) {
            shadowMessage = "NINCS ELÉG ARANY: " + FormatMoney(cost) + " KELL!";
            shadowMessageGood = false;
            return;
        }
        state.gold -= cost;
        s.level++;
        shadowMessage = "ÁRNYÉK SZINTLÉPÉS: " + s.name + " -> Lv." + std::to_string(s.level);
        shadowMessageGood = true;
        ClampShadowSelections(state);
    }

    void ReleaseSelectedShadow(SystemState& state) {
        if (state.shadows.empty()) {
            shadowMessage = "NINCS ELENGEDHETŐ ÁRNYÉK!";
            shadowMessageGood = false;
            return;
        }
        int idx = std::max(0, std::min(selectedShadowUnit, (int)state.shadows.size() - 1));
        std::string name = state.shadows[idx].name;
        state.shadows.erase(state.shadows.begin() + idx);
        shadowMessage = "ÁRNYÉK ELENGEDVE: " + name;
        shadowMessageGood = true;
        ClampShadowSelections(state);
    }

    // --------------------------------------------------------------- Párbaj logika
    static int DuelPowerScore(int level, int atk, int def, int hp, int speed, int crit) {
        return atk * 2 + def + hp / 5 + speed + crit * 3 + level * 10;
    }

    void ClampDuelSelections(const SystemState& state) {
        int pn = (int)state.players.size();
        if (pn <= 0) {
            selectedDuelPlayer = 0;
            duelPlayerScroll = 0;
        } else {
            selectedDuelPlayer = std::max(0, std::min(selectedDuelPlayer, pn - 1));
            int maxScroll = std::max(0, pn - DuelPlayerVisibleRows);
            duelPlayerScroll = std::max(0, std::min(duelPlayerScroll, maxScroll));
            if (selectedDuelPlayer < duelPlayerScroll) duelPlayerScroll = selectedDuelPlayer;
            if (selectedDuelPlayer >= duelPlayerScroll + DuelPlayerVisibleRows)
                duelPlayerScroll = selectedDuelPlayer - DuelPlayerVisibleRows + 1;
            duelPlayerScroll = std::max(0, std::min(duelPlayerScroll, maxScroll));
        }
        int dn = (int)duels.size();
        if (dn <= 0) {
            selectedDuel = 0;
            duelScroll = 0;
        } else {
            selectedDuel = std::max(0, std::min(selectedDuel, dn - 1));
            int maxScroll = std::max(0, dn - DuelVisibleRows);
            duelScroll = std::max(0, std::min(duelScroll, maxScroll));
            if (selectedDuel < duelScroll) duelScroll = selectedDuel;
            if (selectedDuel >= duelScroll + DuelVisibleRows)
                duelScroll = selectedDuel - DuelVisibleRows + 1;
            duelScroll = std::max(0, std::min(duelScroll, maxScroll));
        }
    }

    void DuelSelectPlayer(const SystemState& state, int index) {
        if (state.players.empty()) return;
        selectedDuelPlayer = std::max(0, std::min(index, (int)state.players.size() - 1));
        duelTargetName = state.players[selectedDuelPlayer].name;
        ClampDuelSelections(state);
    }

    void DuelSelectDuel(const SystemState& state, int index) {
        if (duels.empty()) return;
        selectedDuel = std::max(0, std::min(index, (int)duels.size() - 1));
        ClampDuelSelections(state);
    }

    void OpenDuel(SystemState& state, const std::string& presetTarget = "") {
        activeWindow = Window::Duel;
        duelTargetFocused = false;
        duelFocus = 0;
        duelMessage.clear();
        if (!presetTarget.empty()) {
            duelTargetName = presetTarget;
            for (int i = 0; i < (int)state.players.size(); i++) {
                if (state.players[i].name == presetTarget) {
                    selectedDuelPlayer = i;
                    break;
                }
            }
        }
        ClampDuelSelections(state);
        bool local = onlineServer.find("127.0.0.1") != std::string::npos ||
                     onlineServer.find("localhost") != std::string::npos;
        if (state.embeddedServerRunning && local) DuelRefresh(state);
    }

    void DuelRefresh(SystemState& state) {
        onlineServer = SystemState::TrimCopy(onlineServer);
        SaveServerConfig();
        std::string user = loginUser.empty() ? "jatekos" : loginUser;
        std::vector<DuelInfo> fresh;
        std::string msg;
        if (!TradeFetchDuels(onlineServer, user, fresh, msg)) {
            duelConnected = false;
            duelStatusText = "NINCS KAPCSOLAT";
            duelMessage = msg;
            duelMessageGood = false;
            return;
        }
        duels = std::move(fresh);
        std::vector<DuelInfo> results;
        std::string rmsg;
        if (TradeFetchDuelResults(onlineServer, user, results, rmsg)) {
            duelResults = std::move(results);
        } else {
            duelResults.clear();
        }
        duelConnected = true;
        duelStatusText = "KAPCSOLATBAN · " + std::to_string(duels.size()) + " kihívás";
        duelMessage = "PÁRBAJOK FRISSÍTVE";
        duelMessageGood = true;
        ClampDuelSelections(state);
    }

    void DuelInvite(SystemState& state) {
        std::string target = SystemState::TrimCopy(duelTargetName);
        std::string user = loginUser.empty() ? "jatekos" : loginUser;
        if (target.empty()) {
            duelMessage = "ADD MEG A KIHÍVOTT JÁTÉKOS NEVÉT!";
            duelMessageGood = false;
            return;
        }
        if (target == user) {
            duelMessage = "SAJÁT MAGADAT NEM HÍVHATOD KI PÁRBAJRA!";
            duelMessageGood = false;
            return;
        }
        DuelInfo snap;
        snap.from = user;
        snap.to = target;
        snap.fromLevel = state.level;
        const ClassEntry* ac = state.ActiveClass();
        snap.fromClass = ac ? ac->name : state.RankTitle();
        snap.fromAttack = state.Attack();
        snap.fromDefense = state.Defense();
        snap.fromHp = state.MaxHp();
        snap.fromSpeed = state.Speed();
        snap.fromCrit = state.CritChance();
        DuelInfo created;
        std::string msg;
        if (!TradeCreateDuel(onlineServer, snap, created, msg)) {
            duelMessage = msg;
            duelMessageGood = false;
            return;
        }
        DuelRefresh(state);
        duelMessage = "PÁRBAJRA HÍVTAD: " + target + " (#" + std::to_string(created.id) + ")";
        duelMessageGood = true;
        for (int i = 0; i < (int)duels.size(); i++) {
            if (duels[i].id == created.id) {
                selectedDuel = i;
                duelFocus = 1;
                break;
            }
        }
        ClampDuelSelections(state);
    }

    void DuelAcceptSelected(SystemState& state) {
        if (duels.empty() || selectedDuel < 0 || selectedDuel >= (int)duels.size()) {
            duelMessage = "NINCS KIVÁLASZTOTT PÁRBAJKIHÍVÁS!";
            duelMessageGood = false;
            return;
        }
        DuelInfo d = duels[selectedDuel];
        std::string user = loginUser.empty() ? "jatekos" : loginUser;
        if (d.to != user) {
            duelMessage = "EZ A KIHÍVÁS NEM NEKED SZÓL!";
            duelMessageGood = false;
            return;
        }
        DuelInfo result;
        std::string msg;
        const ClassEntry* ac = state.ActiveClass();
        std::string cls = ac ? ac->name : state.RankTitle();
        bool ok = TradeAcceptDuel(onlineServer, d.id, user, state.level, cls, state.Attack(),
                                  state.Defense(), state.MaxHp(), state.Speed(), state.CritChance(), result, msg);
        if (!ok) {
            duelMessage = msg;
            duelMessageGood = false;
            return;
        }
        bool won = (result.winner == user);
        duelMessage = std::string("PÁRBAJ LEFOLYT: ") + (won ? "GYŐZTÉL!" : "VESZTETTÉL!") +
                      " Győztes: " + result.winner + " (" + std::to_string(result.fromScore) + " : " +
                      std::to_string(result.toScore) + ")";
        duelMessageGood = won;
        DuelRefresh(state);
        duelMessage = std::string("PÁRBAJ LEFOLYT: ") + (won ? "GYŐZTÉL!" : "VESZTETTÉL!") +
                      " Győztes: " + result.winner + " (" + std::to_string(result.fromScore) + " : " +
                      std::to_string(result.toScore) + ")";
        duelMessageGood = won;
        ClampDuelSelections(state);
    }

    void DuelDeclineSelected(SystemState& state) {
        if (duels.empty() || selectedDuel < 0 || selectedDuel >= (int)duels.size()) {
            duelMessage = "NINCS KIVÁLASZTOTT PÁRBAJKIHÍVÁS!";
            duelMessageGood = false;
            return;
        }
        DuelInfo d = duels[selectedDuel];
        std::string user = loginUser.empty() ? "jatekos" : loginUser;
        if (d.to != user) {
            duelMessage = "EZT A KIHÍVÁST CSAK A KIHÍVOTT UTASÍTHATJA EL!";
            duelMessageGood = false;
            return;
        }
        std::string msg;
        if (!TradeDeclineDuel(onlineServer, d.id, user, msg)) {
            duelMessage = msg;
            duelMessageGood = false;
            return;
        }
        DuelRefresh(state);
        duelMessage = "PÁRBAJ ELUTASÍTVA: " + d.from;
        duelMessageGood = true;
        ClampDuelSelections(state);
    }

    void DuelCancelSelected(SystemState& state) {
        if (duels.empty() || selectedDuel < 0 || selectedDuel >= (int)duels.size()) {
            duelMessage = "NINCS KIVÁLASZTOTT PÁRBAJKIHÍVÁS!";
            duelMessageGood = false;
            return;
        }
        DuelInfo d = duels[selectedDuel];
        std::string user = loginUser.empty() ? "jatekos" : loginUser;
        if (d.from != user) {
            duelMessage = "CSAK A KIHÍVÓ VONHATJA VISSZA A KIHÍVÁST!";
            duelMessageGood = false;
            return;
        }
        std::string msg;
        if (!TradeCancelDuel(onlineServer, d.id, user, msg)) {
            duelMessage = msg;
            duelMessageGood = false;
            return;
        }
        DuelRefresh(state);
        duelMessage = "PÁRBAJKIHÍVÁS VISSZAVONVA: " + d.to;
        duelMessageGood = true;
        ClampDuelSelections(state);
    }

    // ------------------------------------------------- Pálya / Google Maps logika
    void GenerateRoute() {
        std::string trimmed = SystemState::TrimCopy(routeInput);
        bool ok = false;
        auto pts = DecodeGooglePolyline(trimmed, ok);
        if (!ok || pts.empty()) {
            routePoints.clear();
            routeDistanceKm = 0.0;
            routeMessage = "HIBÁS ENCODED POLYLINE! Ellenőrizd a Google Maps kódot.";
            routeMessageGood = false;
            return;
        }
        routePoints = std::move(pts);
        routeDistanceKm = RouteDistanceKm(routePoints);
        char buf[64];
        std::snprintf(buf, sizeof(buf), "%.2f", routeDistanceKm);
        routeMessage = "PÁLYA GENERÁLVA: " + std::to_string(routePoints.size()) + " vertex, " + buf + " km";
        routeMessageGood = true;
    }

    void OpenRoute() {
        activeWindow = Window::Route;
        routeInputFocused = false;
        if (routePoints.empty()) GenerateRoute();
    }

    void SaveRoute() {
        if (routePoints.empty()) {
            routeMessage = "NINCS MENTHETŐ PÁLYA!";
            routeMessageGood = false;
            return;
        }
        std::ostringstream out;
        for (size_t i = 0; i < routePoints.size(); i++) {
            char buf[128];
            std::snprintf(buf, sizeof(buf), "%zu\t%.5f\t%.5f\n", i, routePoints[i].lat, routePoints[i].lng);
            out << buf;
        }
        if (WriteTextFile("route.tsv", out.str())) {
            routeMessage = "PÁLYA MENTVE: route.tsv (" + std::to_string(routePoints.size()) + " vertex)";
            routeMessageGood = true;
        } else {
            routeMessage = "NEM SIKERÜLT MENTENI A route.tsv FÁJLT!";
            routeMessageGood = false;
        }
    }

    // ----------------------------------------------------------- Update input
    void Update(SystemState& state, UserStore& users) {
        if (toastTimer > 0.0f) {
            toastTimer = std::max(0.0f, toastTimer - GetFrameTime());
        }

        if (!loggedIn) {
            HandleLoginInput(users);
            return;
        }

        if (IsKeyPressed(KEY_F10)) {
            Logout();
            return;
        }

        if (IsKeyPressed(KEY_F11)) {
            if (IsWindowFullscreen()) {
                ToggleFullscreen();
                SetWindowSize(1200, 900);
                displayMode = 0;
            } else {
                SetWindowSize(1920, 1080);
                ToggleFullscreen();
                displayMode = 2;
            }
        }

        if (scrollbarDragging) {
            if (activeWindow == Window::Database && IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
                EnsureCategories(state);
                SetEntryScrollFromMouse(state, GetUIMouse());
            } else {
                scrollbarDragging = false;
            }
        }
        if (playerScrollbarDragging) {
            if (activeWindow == Window::Players && IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
                EnsurePlayerCategories(state);
                SetPlayerScrollFromMouse(GetUIMouse());
            } else {
                playerScrollbarDragging = false;
            }
        }

        if (activeWindow == Window::None && IsKeyPressed(KEY_K)) {
            activeWindow = Window::Classes;
            EnsureClassCategories(state);
        }
        if (activeWindow == Window::None && IsKeyPressed(KEY_O)) {
            OpenOnline(state);
        }
        if (activeWindow == Window::None && IsKeyPressed(KEY_L)) {
            OpenLobby(state);
        }
        if (activeWindow == Window::None && IsKeyPressed(KEY_P)) {
            OpenPets(state);
        }
        if (activeWindow == Window::None && IsKeyPressed(KEY_H)) {
            OpenShadows(state);
        }
        if (activeWindow == Window::None && IsKeyPressed(KEY_D)) {
            OpenDuel(state);
        }
        if (activeWindow == Window::None && IsKeyPressed(KEY_G)) {
            OpenRoute();
        }

        if (activeWindow == Window::Dungeons) {
            if (dungeonEditing) {
                HandleDungeonEditInput(state);
                return;
            }
            int n = (int)state.dungeons.size();
            if (IsKeyPressed(KEY_UP)) SelectDungeon(state, selectedDungeon - 1);
            if (IsKeyPressed(KEY_DOWN)) SelectDungeon(state, selectedDungeon + 1);
            if (IsKeyPressed(KEY_PAGE_UP)) SelectDungeon(state, selectedDungeon - DungeonVisibleRows);
            if (IsKeyPressed(KEY_PAGE_DOWN)) SelectDungeon(state, selectedDungeon + DungeonVisibleRows);
            if (IsKeyPressed(KEY_HOME)) SelectDungeon(state, 0);
            if (IsKeyPressed(KEY_END)) SelectDungeon(state, n - 1);
            if (IsKeyPressed(KEY_E)) BeginDungeonEdit(state);
            if (IsKeyPressed(KEY_R)) RestartDungeon(state);
            if (IsKeyPressed(KEY_C)) CloseDungeonNow(state);
            float wheel = GetMouseWheelMove();
            if (wheel != 0.0f) {
                int maxScroll = std::max(0, n - DungeonVisibleRows);
                dungeonScroll = std::max(0, std::min(dungeonScroll - (int)wheel, maxScroll));
            }
        } else if (activeWindow == Window::Inventory) {
            ClampInventorySelection(state);
            if (IsKeyPressed(KEY_E)) ToggleEquipSelected(state);
            if (IsKeyPressed(KEY_UP)) SelectInventory(state, selectedInventory - 1);
            if (IsKeyPressed(KEY_DOWN)) SelectInventory(state, selectedInventory + 1);
            if (IsKeyPressed(KEY_PAGE_UP)) SelectInventory(state, selectedInventory - MarketVisibleRows);
            if (IsKeyPressed(KEY_PAGE_DOWN)) SelectInventory(state, selectedInventory + MarketVisibleRows);
            if (IsKeyPressed(KEY_HOME)) SelectInventory(state, 0);
            int invN = (int)InventoryIndices(state).size();
            if (IsKeyPressed(KEY_END)) SelectInventory(state, invN - 1);
            float wheel = GetMouseWheelMove();
            if (wheel != 0.0f) {
                int maxScroll = std::max(0, invN - MarketVisibleRows);
                inventoryScroll = std::max(0, std::min(inventoryScroll - (int)wheel * 3, maxScroll));
                ClampInventorySelection(state);
            }
        } else if (activeWindow == Window::Market) {
            EnsureMarketFilter(state);
            if (marketSearchFocused) {
                int ch;
                while ((ch = GetCharPressed()) > 0) {
                    if (ch >= 32 && ch <= 0x17F && marketSearch.size() < 60) {
                        AppendUtf8(marketSearch, (unsigned int)ch);
                        RebuildMarketFilter(state);
                        selectedMarket = 0;
                        marketScroll = 0;
                    }
                }
                if (IsKeyPressed(KEY_BACKSPACE) && !marketSearch.empty()) {
                    PopUtf8(marketSearch);
                    RebuildMarketFilter(state);
                    selectedMarket = 0;
                    marketScroll = 0;
                }
                if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_ESCAPE)) marketSearchFocused = false;
                float wheel = GetMouseWheelMove();
                if (wheel != 0.0f && marketSide == 1) {
                    int maxScroll = std::max(0, (int)marketFiltered.size() - MarketVisibleRows);
                    marketScroll = std::max(0, std::min(marketScroll - (int)wheel, maxScroll));
                    ClampMarketSelection(state);
                }
            } else {
                if (IsKeyPressed(KEY_O)) {
                    OpenOnline(state);
                    return;
                }
                if (IsKeyPressed(KEY_SLASH)) marketSearchFocused = true;
                if (IsKeyPressed(KEY_TAB)) marketSide = 1 - marketSide;
                auto inv = InventoryIndices(state);
                if (IsKeyPressed(KEY_UP)) {
                    if (marketSide == 0) SelectInventory(state, selectedInventory - 1);
                    else SelectMarket(state, selectedMarket - 1);
                }
                if (IsKeyPressed(KEY_DOWN)) {
                    if (marketSide == 0) SelectInventory(state, selectedInventory + 1);
                    else SelectMarket(state, selectedMarket + 1);
                }
                if (IsKeyPressed(KEY_PAGE_UP)) {
                    if (marketSide == 0) SelectInventory(state, selectedInventory - MarketVisibleRows);
                    else SelectMarket(state, selectedMarket - MarketVisibleRows);
                }
                if (IsKeyPressed(KEY_PAGE_DOWN)) {
                    if (marketSide == 0) SelectInventory(state, selectedInventory + MarketVisibleRows);
                    else SelectMarket(state, selectedMarket + MarketVisibleRows);
                }
                if (IsKeyPressed(KEY_HOME)) {
                    if (marketSide == 0) SelectInventory(state, 0);
                    else SelectMarket(state, 0);
                }
                if (IsKeyPressed(KEY_END)) {
                    if (marketSide == 0) SelectInventory(state, (int)inv.size() - 1);
                    else SelectMarket(state, (int)marketFiltered.size() - 1);
                }
                if (IsKeyPressed(KEY_V)) DoBuy(state);
                if (IsKeyPressed(KEY_E)) DoSell(state);
                if (IsKeyPressed(KEY_C)) DoTrade(state);
                float wheel = GetMouseWheelMove();
                if (wheel != 0.0f) {
                    if (marketSide == 0) {
                        int maxScroll = std::max(0, (int)inv.size() - MarketVisibleRows);
                        inventoryScroll = std::max(0, std::min(inventoryScroll - (int)wheel, maxScroll));
                        ClampInventorySelection(state);
                    } else {
                        int maxScroll = std::max(0, (int)marketFiltered.size() - MarketVisibleRows);
                        marketScroll = std::max(0, std::min(marketScroll - (int)wheel, maxScroll));
                        ClampMarketSelection(state);
                    }
                }
            }
        } else if (activeWindow == Window::Online) {
            if (onlineUrlFocused) {
                int ch;
                while ((ch = GetCharPressed()) > 0) {
                    if (ch >= 33 && ch <= 126 && onlineServer.size() < 120) {
                        onlineServer.push_back((char)ch);
                    }
                }
                if (IsKeyPressed(KEY_BACKSPACE) && !onlineServer.empty()) {
                    onlineServer.pop_back();
                }
                if (IsKeyPressed(KEY_TAB)) {
                    onlineUrlFocused = false;
                    onlineFocus = 0;
                }
                if (IsKeyPressed(KEY_ESCAPE)) onlineUrlFocused = false;
                if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
                    onlineUrlFocused = false;
                    OnlineFetch(state);
                }
            } else {
                if (IsKeyPressed(KEY_TAB)) onlineFocus = (onlineFocus + 1) % 3;
                if (IsKeyPressed(KEY_F5)) OnlineFetch(state);
                auto inv = InventoryIndices(state);
                if (IsKeyPressed(KEY_UP)) {
                    if (onlineFocus == 0) OnlineSelectInv(state, onlineSelectedInv - 1);
                    else if (onlineFocus == 1) OnlineSelectWant(state, onlineSelectedWant - 1);
                    else OnlineSelectListing(state, onlineSelectedListing - 1);
                }
                if (IsKeyPressed(KEY_DOWN)) {
                    if (onlineFocus == 0) OnlineSelectInv(state, onlineSelectedInv + 1);
                    else if (onlineFocus == 1) OnlineSelectWant(state, onlineSelectedWant + 1);
                    else OnlineSelectListing(state, onlineSelectedListing + 1);
                }
                if (IsKeyPressed(KEY_PAGE_UP)) {
                    if (onlineFocus == 0) OnlineSelectInv(state, onlineSelectedInv - OnlineTopVisibleRows);
                    else if (onlineFocus == 1) OnlineSelectWant(state, onlineSelectedWant - OnlineTopVisibleRows);
                }
                if (IsKeyPressed(KEY_PAGE_DOWN)) {
                    if (onlineFocus == 0) OnlineSelectInv(state, onlineSelectedInv + OnlineTopVisibleRows);
                    else if (onlineFocus == 1) OnlineSelectWant(state, onlineSelectedWant + OnlineTopVisibleRows);
                }
                if (IsKeyPressed(KEY_HOME)) {
                    if (onlineFocus == 0) OnlineSelectInv(state, 0);
                    else if (onlineFocus == 1) OnlineSelectWant(state, 0);
                    else OnlineSelectListing(state, 0);
                }
                if (IsKeyPressed(KEY_END)) {
                    if (onlineFocus == 0) OnlineSelectInv(state, (int)inv.size() - 1);
                    else if (onlineFocus == 1) OnlineSelectWant(state, (int)state.items.size() - 1);
                    else OnlineSelectListing(state, (int)onlineListings.size() - 1);
                }
                if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
                    if (onlineFocus == 2) OnlineAccept(state);
                    else OnlineOffer(state);
                }
                if (IsKeyPressed(KEY_DELETE)) OnlineCancel(state);
                float wheel = GetMouseWheelMove();
                if (wheel != 0.0f) {
                    if (onlineFocus == 0) onlineScrollInv -= (int)wheel;
                    else if (onlineFocus == 1) onlineScrollWant -= (int)wheel;
                    else onlineScrollListing -= (int)wheel;
                    ClampOnlineSelections(state);
                }
            }
        } else if (activeWindow == Window::Database) {
            EnsureCategories(state);
            if (searchFocused) {
                int ch;
                while ((ch = GetCharPressed()) > 0) {
                    if (ch >= 32 && ch <= 0x17F && search.size() < 60) {
                        AppendUtf8(search, (unsigned int)ch);
                        selectedEntry = 0;
                        entryScroll = 0;
                        RebuildFilter(state);
                    }
                }
                if (IsKeyPressed(KEY_BACKSPACE) && !search.empty()) {
                    PopUtf8(search);
                    selectedEntry = 0;
                    entryScroll = 0;
                    RebuildFilter(state);
                }
                if (IsKeyPressed(KEY_ENTER)) searchFocused = false;
            } else {
                if (IsKeyPressed(KEY_LEFT)) ChangeCategory(state, -1);
                if (IsKeyPressed(KEY_RIGHT)) ChangeCategory(state, 1);
                if (IsKeyPressed(KEY_SLASH)) searchFocused = true;
            }
            if (IsKeyPressed(KEY_UP)) SelectEntry(state, selectedEntry - 1);
            if (IsKeyPressed(KEY_DOWN)) SelectEntry(state, selectedEntry + 1);
            if (IsKeyPressed(KEY_PAGE_UP)) SelectEntry(state, selectedEntry - ListVisibleRows);
            if (IsKeyPressed(KEY_PAGE_DOWN)) SelectEntry(state, selectedEntry + ListVisibleRows);
            if (IsKeyPressed(KEY_HOME)) SelectEntry(state, 0);
            if (IsKeyPressed(KEY_END)) SelectEntry(state, (int)filtered.size() - 1);
            float wheel = GetMouseWheelMove();
            if (wheel != 0.0f) {
                int maxScroll = std::max(0, (int)filtered.size() - ListVisibleRows);
                entryScroll = std::max(0, std::min(entryScroll - (int)wheel * 3, maxScroll));
            }
        } else if (activeWindow == Window::Lobby) {
            if (lobbyNameFocused) {
                int ch;
                while ((ch = GetCharPressed()) > 0) {
                    if (ch >= 32 && ch <= 0x17F && lobbyNameInput.size() < 80) {
                        AppendUtf8(lobbyNameInput, (unsigned int)ch);
                    }
                }
                if (IsKeyPressed(KEY_BACKSPACE)) PopUtf8(lobbyNameInput);
                if (IsKeyPressed(KEY_TAB)) {
                    lobbyNameFocused = false;
                    lobbyFocus = 0;
                }
                if (IsKeyPressed(KEY_ESCAPE)) lobbyNameFocused = false;
                if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
                    lobbyNameFocused = false;
                    LobbyCreate(state);
                }
            } else {
                if (IsKeyPressed(KEY_TAB)) lobbyFocus = (lobbyFocus + 1) % 3;
                if (IsKeyPressed(KEY_F5)) LobbyRefresh(state);
                if (IsKeyPressed(KEY_UP)) {
                    if (lobbyFocus == 0) LobbySelectLobby(state, selectedLobby - 1);
                    else if (lobbyFocus == 1) LobbySelectPlayer(state, selectedLobbyPlayer - 1);
                    else LobbySelectInvite(state, selectedLobbyInvite - 1);
                }
                if (IsKeyPressed(KEY_DOWN)) {
                    if (lobbyFocus == 0) LobbySelectLobby(state, selectedLobby + 1);
                    else if (lobbyFocus == 1) LobbySelectPlayer(state, selectedLobbyPlayer + 1);
                    else LobbySelectInvite(state, selectedLobbyInvite + 1);
                }
                if (IsKeyPressed(KEY_PAGE_UP)) {
                    if (lobbyFocus == 0) LobbySelectLobby(state, selectedLobby - LobbyListVisibleRows);
                    else if (lobbyFocus == 1) LobbySelectPlayer(state, selectedLobbyPlayer - LobbyPlayerVisibleRows);
                    else LobbySelectInvite(state, selectedLobbyInvite - LobbyInviteVisibleRows);
                }
                if (IsKeyPressed(KEY_PAGE_DOWN)) {
                    if (lobbyFocus == 0) LobbySelectLobby(state, selectedLobby + LobbyListVisibleRows);
                    else if (lobbyFocus == 1) LobbySelectPlayer(state, selectedLobbyPlayer + LobbyPlayerVisibleRows);
                    else LobbySelectInvite(state, selectedLobbyInvite + LobbyInviteVisibleRows);
                }
                if (IsKeyPressed(KEY_HOME)) {
                    if (lobbyFocus == 0) LobbySelectLobby(state, 0);
                    else if (lobbyFocus == 1) LobbySelectPlayer(state, 0);
                    else LobbySelectInvite(state, 0);
                }
                if (IsKeyPressed(KEY_END)) {
                    if (lobbyFocus == 0) LobbySelectLobby(state, (int)lobbies.size() - 1);
                    else if (lobbyFocus == 1) LobbySelectPlayer(state, (int)state.players.size() - 1);
                    else LobbySelectInvite(state, (int)lobbyInvites.size() - 1);
                }
                if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
                    if (lobbyFocus == 2) LobbyAcceptSelectedInvite(state);
                    else if (lobbyFocus == 1) LobbyInviteSelectedPlayer(state);
                }
                if (IsKeyPressed(KEY_DELETE) && lobbyFocus == 2) LobbyDeclineSelectedInvite(state);
                float wheel = GetMouseWheelMove();
                if (wheel != 0.0f) {
                    if (lobbyFocus == 0) lobbyScroll -= (int)wheel;
                    else if (lobbyFocus == 1) lobbyPlayerScroll -= (int)wheel;
                    else lobbyInviteScroll -= (int)wheel;
                    ClampLobbySelections(state);
                }
            }
        } else if (activeWindow == Window::Pets) {
            if (petNameFocused) {
                int ch;
                while ((ch = GetCharPressed()) > 0) {
                    if (ch >= 32 && ch <= 0x17F && petNameInput.size() < 70) {
                        AppendUtf8(petNameInput, (unsigned int)ch);
                    }
                }
                if (IsKeyPressed(KEY_BACKSPACE)) PopUtf8(petNameInput);
                if (IsKeyPressed(KEY_TAB)) {
                    petNameFocused = false;
                    petFocus = 0;
                }
                if (IsKeyPressed(KEY_ESCAPE)) petNameFocused = false;
                if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
                    petNameFocused = false;
                    CreatePet(state);
                }
            } else {
                if (IsKeyPressed(KEY_TAB)) petFocus = 1 - petFocus;
                if (IsKeyPressed(KEY_UP)) {
                    if (petFocus == 0) PetSelectEntity(state, selectedPet - 1);
                    else selectedPetTask = std::max(0, selectedPetTask - 1);
                }
                if (IsKeyPressed(KEY_DOWN)) {
                    if (petFocus == 0) PetSelectEntity(state, selectedPet + 1);
                    else {
                        if (!state.pets.empty()) {
                            auto allowed = AllowedPetTasks(state.pets[std::max(0, std::min(selectedPet, (int)state.pets.size() - 1))].type);
                            selectedPetTask = std::min(selectedPetTask + 1, std::max(0, (int)allowed.size() - 1));
                        }
                    }
                }
                if (IsKeyPressed(KEY_PAGE_UP)) PetSelectEntity(state, selectedPet - PetListVisibleRows);
                if (IsKeyPressed(KEY_PAGE_DOWN)) PetSelectEntity(state, selectedPet + PetListVisibleRows);
                if (IsKeyPressed(KEY_HOME)) PetSelectEntity(state, 0);
                if (IsKeyPressed(KEY_END)) PetSelectEntity(state, (int)state.pets.size() - 1);
                if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
                    if (petFocus == 1) StartPetTask(state);
                }
                if (IsKeyPressed(KEY_SPACE)) CollectPetTask(state);
                float wheel = GetMouseWheelMove();
                if (wheel != 0.0f && petFocus == 0) {
                    petScroll -= (int)wheel;
                    ClampPetSelections(state);
                }
            }
        } else if (activeWindow == Window::Shadows) {
            if (IsKeyPressed(KEY_TAB)) shadowFocus = 1 - shadowFocus;
            if (IsKeyPressed(KEY_UP)) {
                if (shadowFocus == 0) ShadowSelectCandidate(state, selectedShadowCandidate - 1);
                else ShadowSelectUnit(state, selectedShadowUnit - 1);
            }
            if (IsKeyPressed(KEY_DOWN)) {
                if (shadowFocus == 0) ShadowSelectCandidate(state, selectedShadowCandidate + 1);
                else ShadowSelectUnit(state, selectedShadowUnit + 1);
            }
            if (IsKeyPressed(KEY_PAGE_UP)) {
                if (shadowFocus == 0) ShadowSelectCandidate(state, selectedShadowCandidate - ShadowCandidateVisibleRows);
                else ShadowSelectUnit(state, selectedShadowUnit - ShadowArmyVisibleRows);
            }
            if (IsKeyPressed(KEY_PAGE_DOWN)) {
                if (shadowFocus == 0) ShadowSelectCandidate(state, selectedShadowCandidate + ShadowCandidateVisibleRows);
                else ShadowSelectUnit(state, selectedShadowUnit + ShadowArmyVisibleRows);
            }
            if (IsKeyPressed(KEY_HOME)) {
                if (shadowFocus == 0) ShadowSelectCandidate(state, 0);
                else ShadowSelectUnit(state, 0);
            }
            if (IsKeyPressed(KEY_END)) {
                if (shadowFocus == 0) ShadowSelectCandidate(state, (int)ShadowCandidates(state).size() - 1);
                else ShadowSelectUnit(state, (int)state.shadows.size() - 1);
            }
            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
                if (shadowFocus == 0) ExtractSelectedShadow(state);
                else LevelUpSelectedShadow(state);
            }
            if (IsKeyPressed(KEY_DELETE)) ReleaseSelectedShadow(state);
            float wheel = GetMouseWheelMove();
            if (wheel != 0.0f) {
                if (shadowFocus == 0) shadowCandidateScroll -= (int)wheel;
                else shadowUnitScroll -= (int)wheel;
                ClampShadowSelections(state);
            }
        } else if (activeWindow == Window::Duel) {
            if (duelTargetFocused) {
                int ch;
                while ((ch = GetCharPressed()) > 0) {
                    if (ch >= 32 && ch <= 0x17F && duelTargetName.size() < 70) {
                        AppendUtf8(duelTargetName, (unsigned int)ch);
                    }
                }
                if (IsKeyPressed(KEY_BACKSPACE)) PopUtf8(duelTargetName);
                if (IsKeyPressed(KEY_TAB)) {
                    duelTargetFocused = false;
                    duelFocus = 0;
                }
                if (IsKeyPressed(KEY_ESCAPE)) duelTargetFocused = false;
                if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
                    duelTargetFocused = false;
                    DuelInvite(state);
                }
            } else {
                if (IsKeyPressed(KEY_TAB)) duelFocus = 1 - duelFocus;
                if (IsKeyPressed(KEY_F5)) DuelRefresh(state);
                if (IsKeyPressed(KEY_UP)) {
                    if (duelFocus == 0) {
                        if (selectedDuelPlayer > 0) DuelSelectPlayer(state, selectedDuelPlayer - 1);
                    } else DuelSelectDuel(state, selectedDuel - 1);
                }
                if (IsKeyPressed(KEY_DOWN)) {
                    if (duelFocus == 0) {
                        if (selectedDuelPlayer + 1 < (int)state.players.size()) DuelSelectPlayer(state, selectedDuelPlayer + 1);
                    } else DuelSelectDuel(state, selectedDuel + 1);
                }
                if (IsKeyPressed(KEY_PAGE_UP)) {
                    if (duelFocus == 0) DuelSelectPlayer(state, selectedDuelPlayer - DuelPlayerVisibleRows);
                    else DuelSelectDuel(state, selectedDuel - DuelVisibleRows);
                }
                if (IsKeyPressed(KEY_PAGE_DOWN)) {
                    if (duelFocus == 0) DuelSelectPlayer(state, selectedDuelPlayer + DuelPlayerVisibleRows);
                    else DuelSelectDuel(state, selectedDuel + DuelVisibleRows);
                }
                if (IsKeyPressed(KEY_HOME)) {
                    if (duelFocus == 0) DuelSelectPlayer(state, 0);
                    else DuelSelectDuel(state, 0);
                }
                if (IsKeyPressed(KEY_END)) {
                    if (duelFocus == 0) DuelSelectPlayer(state, (int)state.players.size() - 1);
                    else DuelSelectDuel(state, (int)duels.size() - 1);
                }
                if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
                    if (duelFocus == 0) DuelInvite(state);
                    else DuelAcceptSelected(state);
                }
                if (IsKeyPressed(KEY_DELETE) && duelFocus == 1 && !duels.empty()) {
                    std::string user = loginUser.empty() ? "jatekos" : loginUser;
                    const DuelInfo& d = duels[std::max(0, std::min(selectedDuel, (int)duels.size() - 1))];
                    if (d.to == user) DuelDeclineSelected(state);
                    else if (d.from == user) DuelCancelSelected(state);
                }
                float wheel = GetMouseWheelMove();
                if (wheel != 0.0f) {
                    if (duelFocus == 0) duelPlayerScroll -= (int)wheel;
                    else duelScroll -= (int)wheel;
                    ClampDuelSelections(state);
                }
            }
        } else if (activeWindow == Window::Route) {
            if (routeInputFocused) {
                int ch;
                while ((ch = GetCharPressed()) > 0) {
                    if (ch >= 33 && ch <= 126 && routeInput.size() < 600) {
                        routeInput.push_back((char)ch);
                    }
                }
                if (IsKeyPressed(KEY_BACKSPACE) && !routeInput.empty()) routeInput.pop_back();
                if (IsKeyPressed(KEY_TAB) || IsKeyPressed(KEY_ESCAPE)) routeInputFocused = false;
                if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) GenerateRoute();
            } else {
                if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) GenerateRoute();
                if (IsKeyPressed(KEY_F5)) SaveRoute();
            }
        } else if (activeWindow == Window::Players) {
            EnsurePlayerCategories(state);
            if (playerSearchFocused) {
                int ch;
                while ((ch = GetCharPressed()) > 0) {
                    if (ch >= 32 && ch <= 0x17F && playerSearch.size() < 60) {
                        AppendUtf8(playerSearch, (unsigned int)ch);
                        selectedPlayer = 0;
                        playerScroll = 0;
                        RebuildPlayerFilter(state);
                    }
                }
                if (IsKeyPressed(KEY_BACKSPACE) && !playerSearch.empty()) {
                    PopUtf8(playerSearch);
                    selectedPlayer = 0;
                    playerScroll = 0;
                    RebuildPlayerFilter(state);
                }
                if (IsKeyPressed(KEY_ENTER)) playerSearchFocused = false;
            } else {
                if (IsKeyPressed(KEY_LEFT)) ChangePlayerCategory(state, -1);
                if (IsKeyPressed(KEY_RIGHT)) ChangePlayerCategory(state, 1);
                if (IsKeyPressed(KEY_SLASH)) playerSearchFocused = true;
                if (IsKeyPressed(KEY_L)) { OpenLobby(state); return; }
                if (IsKeyPressed(KEY_F)) { ToggleFriend(state); return; }
                if (IsKeyPressed(KEY_D)) {
                    std::string target;
                    if (!playerFiltered.empty()) {
                        int idx = playerFiltered[std::max(0, std::min(selectedPlayer, (int)playerFiltered.size() - 1))];
                        target = state.players[idx].name;
                    }
                    OpenDuel(state, target);
                    return;
                }
            }
            if (IsKeyPressed(KEY_UP)) SelectPlayer(state, selectedPlayer - 1);
            if (IsKeyPressed(KEY_DOWN)) SelectPlayer(state, selectedPlayer + 1);
            if (IsKeyPressed(KEY_PAGE_UP)) SelectPlayer(state, selectedPlayer - ListVisibleRows);
            if (IsKeyPressed(KEY_PAGE_DOWN)) SelectPlayer(state, selectedPlayer + ListVisibleRows);
            if (IsKeyPressed(KEY_HOME)) SelectPlayer(state, 0);
            if (IsKeyPressed(KEY_END)) SelectPlayer(state, (int)playerFiltered.size() - 1);
            float wheel = GetMouseWheelMove();
            if (wheel != 0.0f) {
                int maxScroll = std::max(0, (int)playerFiltered.size() - ListVisibleRows);
                playerScroll = std::max(0, std::min(playerScroll - (int)wheel * 3, maxScroll));
            }
        } else if (activeWindow == Window::Classes) {
            EnsureClassCategories(state);
            if (classSearchFocused) {
                int ch;
                while ((ch = GetCharPressed()) > 0) {
                    if (ch >= 32 && ch <= 0x17F && classSearch.size() < 60) {
                        AppendUtf8(classSearch, (unsigned int)ch);
                        selectedClassEntry = 0;
                        classScroll = 0;
                        RebuildClassFilter(state);
                    }
                }
                if (IsKeyPressed(KEY_BACKSPACE) && !classSearch.empty()) {
                    PopUtf8(classSearch);
                    selectedClassEntry = 0;
                    classScroll = 0;
                    RebuildClassFilter(state);
                }
                if (IsKeyPressed(KEY_ENTER)) classSearchFocused = false;
            } else {
                if (IsKeyPressed(KEY_LEFT)) ChangeClassCategory(state, -1);
                if (IsKeyPressed(KEY_RIGHT)) ChangeClassCategory(state, 1);
                if (IsKeyPressed(KEY_SLASH)) classSearchFocused = true;
                if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) TrySelectActiveClass(state);
            }
            if (IsKeyPressed(KEY_UP)) SelectClassEntry(state, selectedClassEntry - 1);
            if (IsKeyPressed(KEY_DOWN)) SelectClassEntry(state, selectedClassEntry + 1);
            if (IsKeyPressed(KEY_PAGE_UP)) SelectClassEntry(state, selectedClassEntry - ListVisibleRows);
            if (IsKeyPressed(KEY_PAGE_DOWN)) SelectClassEntry(state, selectedClassEntry + ListVisibleRows);
            if (IsKeyPressed(KEY_HOME)) SelectClassEntry(state, 0);
            if (IsKeyPressed(KEY_END)) SelectClassEntry(state, (int)classFiltered.size() - 1);
            float wheel = GetMouseWheelMove();
            if (wheel != 0.0f) {
                int maxScroll = std::max(0, (int)classFiltered.size() - ListVisibleRows);
                classScroll = std::max(0, std::min(classScroll - (int)wheel * 3, maxScroll));
            }
        } else if (activeWindow == Window::Quests) {
            float wheel = GetMouseWheelMove();
            if (wheel != 0.0f) {
                questScroll -= (int)wheel;
                ClampQuestScroll(state);
            }
            if (IsKeyPressed(KEY_UP)) { questScroll--; ClampQuestScroll(state); }
            if (IsKeyPressed(KEY_DOWN)) { questScroll++; ClampQuestScroll(state); }
        }

        if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) return;
        Vector2 mouse = GetUIMouse();

        if (activeWindow == Window::None) {
            if (CheckCollisionPointRec(mouse, PlayersButtonRect())) {
                activeWindow = Window::Players;
                EnsurePlayerCategories(state);
            } else if (CheckCollisionPointRec(mouse, QuestButtonRect())) {
                activeWindow = Window::Quests;
                ClampQuestScroll(state);
            } else if (CheckCollisionPointRec(mouse, DbButtonRect())) {
                activeWindow = Window::Database;
                EnsureCategories(state);
            } else if (CheckCollisionPointRec(mouse, DungeonButtonRect())) {
                activeWindow = Window::Dungeons;
                dungeonScroll = 0;
                SelectDungeon(state, selectedDungeon);
            } else if (CheckCollisionPointRec(mouse, InventoryButtonRect())) {
                activeWindow = Window::Inventory;
                ClampInventorySelection(state);
            } else if (CheckCollisionPointRec(mouse, MarketButtonRect())) {
                activeWindow = Window::Market;
                marketMessage.clear();
                marketSide = 0;
                marketSearchFocused = false;
                selectedMarket = 0;
                marketScroll = 0;
                RebuildMarketFilter(state);
                ClampInventorySelection(state);
                ClampMarketSelection(state);
            } else if (CheckCollisionPointRec(mouse, DisplayButtonRect())) {
                activeWindow = Window::Display;
            } else if (CheckCollisionPointRec(mouse, ClassSelectRect())) {
                activeWindow = Window::Classes;
                EnsureClassCategories(state);
            } else {
                for (int i = 0; i < 5; i++) {
                    if (CheckCollisionPointRec(mouse, PlusButtonRect(i))) {
                        state.AllocateStat(i);
                    }
                }
            }
        } else if (activeWindow == Window::Quests) {
            if (CheckCollisionPointRec(mouse, CloseRect(QuestPanelRect()))) {
                activeWindow = Window::None;
                return;
            }
            for (int row = 0; row < QuestVisibleRows; row++) {
                int index = questScroll + row;
                if (index >= (int)state.gates.size()) break;
                if (CheckCollisionPointRec(mouse, QuestCompleteRect(row))) {
                    GateResult res = state.CompleteGate(index);
                    if (res.ok) {
                        std::string msg = "+" + std::to_string(res.xpGained) + " XP";
                        if (res.pointsGained > 0) msg += ", +" + std::to_string(res.pointsGained) + " PONT";
                        if (res.levelsGained > 0) msg += " | SZINTLÉPÉS! ÚJ SZINT: " + std::to_string(res.newLevel);
                        ShowToast("RENDSZER: " + msg, true, 4.0f);
                    }
                }
            }
        } else if (activeWindow == Window::Database) {
            EnsureCategories(state);
            if (CheckCollisionPointRec(mouse, CloseRect(DbPanelRect()))) {
                activeWindow = Window::None;
                searchFocused = false;
                return;
            }
            if (CheckCollisionPointRec(mouse, SearchRect())) {
                searchFocused = true;
                return;
            }
            if (CheckCollisionPointRec(mouse, SearchClearRect())) {
                search.clear();
                searchFocused = true;
                selectedEntry = 0;
                entryScroll = 0;
                RebuildFilter(state);
                return;
            }
            searchFocused = false;
            if (CheckCollisionPointRec(mouse, CatLeftRect())) {
                ChangeCategory(state, -1);
                return;
            }
            if (CheckCollisionPointRec(mouse, CatRightRect())) {
                ChangeCategory(state, 1);
                return;
            }
            Rectangle listRect = DbListRect();
            if (CheckCollisionPointRec(mouse, listRect) &&
                mouse.x >= listRect.x + listRect.width - 14.0f) {
                int n = (int)filtered.size();
                if (n > ListVisibleRows) {
                    scrollbarDragging = true;
                    SetEntryScrollFromMouse(state, mouse);
                }
                return;
            }
            if (CheckCollisionPointRec(mouse, DbListRect())) {
                int row = (int)((mouse.y - DbListRect().y) / ListRowHeight);
                int index = entryScroll + row;
                if (row >= 0 && row < ListVisibleRows && index < (int)filtered.size()) {
                    SelectEntry(state, index);
                }
            }
        } else if (activeWindow == Window::Players) {
            EnsurePlayerCategories(state);
            if (CheckCollisionPointRec(mouse, CloseRect(DbPanelRect()))) {
                activeWindow = Window::None;
                playerSearchFocused = false;
                return;
            }
            if (CheckCollisionPointRec(mouse, PlayersLobbyRect())) { OpenLobby(state); return; }
            if (CheckCollisionPointRec(mouse, PlayersDuelRect())) {
                std::string target;
                if (!playerFiltered.empty()) {
                    int idx = playerFiltered[std::max(0, std::min(selectedPlayer, (int)playerFiltered.size() - 1))];
                    target = state.players[idx].name;
                }
                OpenDuel(state, target);
                return;
            }
            if (CheckCollisionPointRec(mouse, PlayersFriendRect())) { ToggleFriend(state); return; }
            if (CheckCollisionPointRec(mouse, SearchRect())) {
                playerSearchFocused = true;
                return;
            }
            if (CheckCollisionPointRec(mouse, SearchClearRect())) {
                playerSearch.clear();
                playerSearchFocused = true;
                selectedPlayer = 0;
                playerScroll = 0;
                RebuildPlayerFilter(state);
                return;
            }
            playerSearchFocused = false;
            if (CheckCollisionPointRec(mouse, CatLeftRect())) {
                ChangePlayerCategory(state, -1);
                return;
            }
            if (CheckCollisionPointRec(mouse, CatRightRect())) {
                ChangePlayerCategory(state, 1);
                return;
            }
            Rectangle listRect = DbListRect();
            if (CheckCollisionPointRec(mouse, listRect) &&
                mouse.x >= listRect.x + listRect.width - 14.0f) {
                int n = (int)playerFiltered.size();
                if (n > ListVisibleRows) {
                    playerScrollbarDragging = true;
                    SetPlayerScrollFromMouse(mouse);
                }
                return;
            }
            if (CheckCollisionPointRec(mouse, DbListRect())) {
                int row = (int)((mouse.y - DbListRect().y) / ListRowHeight);
                int index = playerScroll + row;
                if (row >= 0 && row < ListVisibleRows && index < (int)playerFiltered.size()) {
                    SelectPlayer(state, index);
                }
            }
        } else if (activeWindow == Window::Classes) {
            EnsureClassCategories(state);
            if (CheckCollisionPointRec(mouse, CloseRect(DbPanelRect()))) {
                activeWindow = Window::None;
                classSearchFocused = false;
                return;
            }
            if (CheckCollisionPointRec(mouse, SearchRect())) {
                classSearchFocused = true;
                return;
            }
            if (CheckCollisionPointRec(mouse, SearchClearRect())) {
                classSearch.clear();
                classSearchFocused = true;
                selectedClassEntry = 0;
                classScroll = 0;
                RebuildClassFilter(state);
                return;
            }
            classSearchFocused = false;
            if (CheckCollisionPointRec(mouse, CatLeftRect())) {
                ChangeClassCategory(state, -1);
                return;
            }
            if (CheckCollisionPointRec(mouse, CatRightRect())) {
                ChangeClassCategory(state, 1);
                return;
            }
            Rectangle listRect = DbListRect();
            if (CheckCollisionPointRec(mouse, listRect)) {
                int row = (int)((mouse.y - listRect.y) / ListRowHeight);
                int index = classScroll + row;
                if (row >= 0 && row < ListVisibleRows && index < (int)classFiltered.size()) {
                    SelectClassEntry(state, index);
                }
                return;
            }
            if (CheckCollisionPointRec(mouse, ClassSelectButtonRect())) {
                TrySelectActiveClass(state);
                return;
            }
        } else if (activeWindow == Window::Display) {
            if (CheckCollisionPointRec(mouse, CloseRect(DisplayPanelRect()))) {
                activeWindow = Window::None;
                return;
            }
            for (int i = 0; i < 3; i++) {
                if (CheckCollisionPointRec(mouse, DisplayOptionRect(i))) {
                    ApplyDisplayMode(i);
                    return;
                }
            }
        } else if (activeWindow == Window::Dungeons) {
            if (CheckCollisionPointRec(mouse, CloseRect(DbPanelRect()))) {
                activeWindow = Window::None;
                return;
            }
            Rectangle listRect = DbListRect();
            if (CheckCollisionPointRec(mouse, listRect)) {
                int row = (int)((mouse.y - listRect.y) / DungeonRowHeight);
                int index = dungeonScroll + row;
                if (row >= 0 && row < DungeonVisibleRows && index < (int)state.dungeons.size()) {
                    SelectDungeon(state, index);
                }
                return;
            }
            if (CheckCollisionPointRec(mouse, DungeonsRouteRect())) { OpenRoute(); return; }
            if (CheckCollisionPointRec(mouse, DungeonEditActionRect())) { BeginDungeonEdit(state); return; }
            if (CheckCollisionPointRec(mouse, DungeonRestartRect())) { RestartDungeon(state); return; }
            if (CheckCollisionPointRec(mouse, DungeonCloseNowRect())) { CloseDungeonNow(state); return; }
        } else if (activeWindow == Window::Inventory) {
            if (CheckCollisionPointRec(mouse, CloseRect(DbPanelRect()))) {
                activeWindow = Window::None;
                return;
            }
            if (CheckCollisionPointRec(mouse, InventoryPetsRect())) { OpenPets(state); return; }
            if (CheckCollisionPointRec(mouse, InventoryActionRect())) { ToggleEquipSelected(state); return; }
            auto inv = InventoryIndices(state);
            Rectangle listRect = DbListRect();
            if (CheckCollisionPointRec(mouse, listRect)) {
                int row = (int)((mouse.y - listRect.y) / ListRowHeight);
                int index = inventoryScroll + row;
                if (row >= 0 && row < MarketVisibleRows && index < (int)inv.size()) {
                    SelectInventory(state, index);
                }
            }
        } else if (activeWindow == Window::Market) {
            EnsureMarketFilter(state);
            if (CheckCollisionPointRec(mouse, CloseRect(DbPanelRect()))) {
                activeWindow = Window::None;
                marketSearchFocused = false;
                return;
            }
            if (CheckCollisionPointRec(mouse, MarketSearchRect())) {
                marketSearchFocused = true;
                marketSide = 1;
                return;
            }
            marketSearchFocused = false;
            auto inv = InventoryIndices(state);
            Rectangle left = MarketLeftListRect();
            Rectangle right = MarketRightListRect();
            if (CheckCollisionPointRec(mouse, left)) {
                marketSide = 0;
                int row = (int)((mouse.y - left.y) / MarketRowHeight);
                int index = inventoryScroll + row;
                if (row >= 0 && row < MarketVisibleRows && index < (int)inv.size()) {
                    SelectInventory(state, index);
                }
                return;
            }
            if (CheckCollisionPointRec(mouse, right)) {
                marketSide = 1;
                int row = (int)((mouse.y - right.y) / MarketRowHeight);
                int index = marketScroll + row;
                if (row >= 0 && row < MarketVisibleRows && index < (int)marketFiltered.size()) {
                    SelectMarket(state, index);
                }
                return;
            }
            if (CheckCollisionPointRec(mouse, MarketBuyRect())) { DoBuy(state); return; }
            if (CheckCollisionPointRec(mouse, MarketSellRect())) { DoSell(state); return; }
            if (CheckCollisionPointRec(mouse, MarketTradeRect())) { DoTrade(state); return; }
            if (CheckCollisionPointRec(mouse, MarketOnlineRect())) { OpenOnline(state); return; }
        } else if (activeWindow == Window::Online) {
            if (CheckCollisionPointRec(mouse, CloseRect(DbPanelRect()))) {
                activeWindow = Window::None;
                onlineUrlFocused = false;
                return;
            }
            if (CheckCollisionPointRec(mouse, OnlineUrlRect())) {
                onlineUrlFocused = true;
                return;
            }
            onlineUrlFocused = false;
            if (CheckCollisionPointRec(mouse, OnlineConnectRect())) { OnlineFetch(state); return; }
            if (CheckCollisionPointRec(mouse, OnlineRefreshRect())) { OnlineFetch(state); return; }
            if (CheckCollisionPointRec(mouse, OnlineOfferRect())) { OnlineOffer(state); return; }
            if (CheckCollisionPointRec(mouse, OnlineAcceptRect())) { OnlineAccept(state); return; }
            if (CheckCollisionPointRec(mouse, OnlineCancelRect())) { OnlineCancel(state); return; }

            auto inv = InventoryIndices(state);
            Rectangle left = OnlineInvListRect();
            if (CheckCollisionPointRec(mouse, left)) {
                onlineFocus = 0;
                int row = (int)((mouse.y - left.y) / OnlineTopRowHeight);
                int index = onlineScrollInv + row;
                if (row >= 0 && row < OnlineTopVisibleRows && index < (int)inv.size()) {
                    OnlineSelectInv(state, index);
                }
                return;
            }
            Rectangle right = OnlineWantListRect();
            if (CheckCollisionPointRec(mouse, right)) {
                onlineFocus = 1;
                int row = (int)((mouse.y - right.y) / OnlineTopRowHeight);
                int index = onlineScrollWant + row;
                if (row >= 0 && row < OnlineTopVisibleRows && index < (int)state.items.size()) {
                    OnlineSelectWant(state, index);
                }
                return;
            }
            Rectangle listingsRect = OnlineListingsRect();
            if (CheckCollisionPointRec(mouse, listingsRect)) {
                onlineFocus = 2;
                int row = (int)((mouse.y - listingsRect.y) / OnlineListingRowHeight);
                int index = onlineScrollListing + row;
                if (row >= 0 && row < OnlineListingVisibleRows && index < (int)onlineListings.size()) {
                    OnlineSelectListing(state, index);
                }
                return;
            }
        } else if (activeWindow == Window::Lobby) {
            if (CheckCollisionPointRec(mouse, CloseRect(DbPanelRect()))) {
                activeWindow = Window::None;
                lobbyNameFocused = false;
                return;
            }
            if (CheckCollisionPointRec(mouse, LobbyNameRect())) {
                lobbyNameFocused = true;
                return;
            }
            lobbyNameFocused = false;
            if (CheckCollisionPointRec(mouse, LobbyCreateRect())) { LobbyCreate(state); return; }
            if (CheckCollisionPointRec(mouse, LobbyConnectRect())) { LobbyRefresh(state); return; }
            if (CheckCollisionPointRec(mouse, LobbyRefreshRect())) { LobbyRefresh(state); return; }
            if (CheckCollisionPointRec(mouse, LobbyInviteButtonRect())) { LobbyInviteSelectedPlayer(state); return; }
            if (CheckCollisionPointRec(mouse, LobbyAcceptRect())) { LobbyAcceptSelectedInvite(state); return; }
            if (CheckCollisionPointRec(mouse, LobbyDeclineRect())) { LobbyDeclineSelectedInvite(state); return; }
            if (CheckCollisionPointRec(mouse, LobbyLeaveRect())) { LobbyLeaveSelected(state); return; }

            Rectangle lr = LobbyListRect();
            if (CheckCollisionPointRec(mouse, lr)) {
                lobbyFocus = 0;
                int row = (int)((mouse.y - lr.y) / LobbyListRowHeight);
                int index = lobbyScroll + row;
                if (row >= 0 && row < LobbyListVisibleRows && index < (int)lobbies.size()) {
                    LobbySelectLobby(state, index);
                }
                return;
            }
            Rectangle pr = LobbyPlayerListRect();
            if (CheckCollisionPointRec(mouse, pr)) {
                lobbyFocus = 1;
                int row = (int)((mouse.y - pr.y) / LobbyPlayerRowHeight);
                int index = lobbyPlayerScroll + row;
                if (row >= 0 && row < LobbyPlayerVisibleRows && index < (int)state.players.size()) {
                    LobbySelectPlayer(state, index);
                }
                return;
            }
            Rectangle ir = LobbyInviteListRect();
            if (CheckCollisionPointRec(mouse, ir)) {
                lobbyFocus = 2;
                int row = (int)((mouse.y - ir.y) / LobbyInviteRowHeight);
                int index = lobbyInviteScroll + row;
                if (row >= 0 && row < LobbyInviteVisibleRows && index < (int)lobbyInvites.size()) {
                    LobbySelectInvite(state, index);
                }
                return;
            }
        } else if (activeWindow == Window::Pets) {
            if (CheckCollisionPointRec(mouse, CloseRect(DbPanelRect()))) {
                activeWindow = Window::None;
                petNameFocused = false;
                return;
            }
            if (CheckCollisionPointRec(mouse, PetNameRect())) {
                petNameFocused = true;
                return;
            }
            petNameFocused = false;
            for (int i = 0; i < 4; i++) {
                if (CheckCollisionPointRec(mouse, PetTypeRect(i))) {
                    petNewType = i;
                    return;
                }
            }
            if (CheckCollisionPointRec(mouse, PetCreateRect())) { CreatePet(state); return; }
            if (CheckCollisionPointRec(mouse, PetStartRect())) { StartPetTask(state); return; }
            if (CheckCollisionPointRec(mouse, PetCollectRect())) { CollectPetTask(state); return; }
            if (CheckCollisionPointRec(mouse, PetAbortRect())) { AbortPetTask(state); return; }

            Rectangle lr = PetListRect();
            if (CheckCollisionPointRec(mouse, lr)) {
                petFocus = 0;
                int row = (int)((mouse.y - lr.y) / PetListRowHeight);
                int index = petScroll + row;
                if (row >= 0 && row < PetListVisibleRows && index < (int)state.pets.size()) {
                    PetSelectEntity(state, index);
                }
                return;
            }
            Rectangle tr = PetTaskListRect();
            if (CheckCollisionPointRec(mouse, tr)) {
                petFocus = 1;
                int row = (int)((mouse.y - tr.y) / PetTaskRowHeight);
                if (!state.pets.empty()) {
                    auto allowed = AllowedPetTasks(state.pets[std::max(0, std::min(selectedPet, (int)state.pets.size() - 1))].type);
                    if (row >= 0 && row < (int)allowed.size()) selectedPetTask = row;
                }
                return;
            }
        } else if (activeWindow == Window::Shadows) {
            if (CheckCollisionPointRec(mouse, CloseRect(DbPanelRect()))) {
                activeWindow = Window::None;
                return;
            }
            if (CheckCollisionPointRec(mouse, ShadowExtractRect())) { ExtractSelectedShadow(state); return; }
            if (CheckCollisionPointRec(mouse, ShadowLevelUpRect())) { LevelUpSelectedShadow(state); return; }
            if (CheckCollisionPointRec(mouse, ShadowReleaseRect())) { ReleaseSelectedShadow(state); return; }

            Rectangle cr = ShadowCandidatesRect();
            if (CheckCollisionPointRec(mouse, cr)) {
                shadowFocus = 0;
                int row = (int)((mouse.y - cr.y) / ShadowCandidateRowHeight);
                int index = shadowCandidateScroll + row;
                int cn = std::min(12, (int)state.gates.size());
                if (row >= 0 && row < ShadowCandidateVisibleRows && index < cn) {
                    ShadowSelectCandidate(state, index);
                }
                return;
            }
            Rectangle ar = ShadowArmyRect();
            if (CheckCollisionPointRec(mouse, ar)) {
                shadowFocus = 1;
                int row = (int)((mouse.y - ar.y) / ShadowArmyRowHeight);
                int index = shadowUnitScroll + row;
                if (row >= 0 && row < ShadowArmyVisibleRows && index < (int)state.shadows.size()) {
                    ShadowSelectUnit(state, index);
                }
                return;
            }
        } else if (activeWindow == Window::Duel) {
            if (CheckCollisionPointRec(mouse, CloseRect(DbPanelRect()))) {
                activeWindow = Window::None;
                duelTargetFocused = false;
                return;
            }
            if (CheckCollisionPointRec(mouse, DuelTargetRect())) {
                duelTargetFocused = true;
                return;
            }
            duelTargetFocused = false;
            if (CheckCollisionPointRec(mouse, DuelConnectRect())) { DuelRefresh(state); return; }
            if (CheckCollisionPointRec(mouse, DuelRefreshRect())) { DuelRefresh(state); return; }
            if (CheckCollisionPointRec(mouse, DuelInviteRect())) { DuelInvite(state); return; }
            if (CheckCollisionPointRec(mouse, DuelAcceptRect())) { DuelAcceptSelected(state); return; }
            if (CheckCollisionPointRec(mouse, DuelDeclineRect())) { DuelDeclineSelected(state); return; }
            if (CheckCollisionPointRec(mouse, DuelCancelRect())) { DuelCancelSelected(state); return; }

            Rectangle pr = DuelPlayerListRect();
            if (CheckCollisionPointRec(mouse, pr)) {
                duelFocus = 0;
                int row = (int)((mouse.y - pr.y) / DuelPlayerRowHeight);
                int index = duelPlayerScroll + row;
                if (row >= 0 && row < DuelPlayerVisibleRows && index < (int)state.players.size()) {
                    DuelSelectPlayer(state, index);
                }
                return;
            }
            Rectangle dl = DuelListRect();
            if (CheckCollisionPointRec(mouse, dl)) {
                duelFocus = 1;
                int row = (int)((mouse.y - dl.y) / DuelRowHeight);
                int index = duelScroll + row;
                if (row >= 0 && row < DuelVisibleRows && index < (int)duels.size()) {
                    DuelSelectDuel(state, index);
                }
                return;
            }
        } else if (activeWindow == Window::Route) {
            if (CheckCollisionPointRec(mouse, CloseRect(DbPanelRect()))) {
                activeWindow = Window::None;
                routeInputFocused = false;
                return;
            }
            if (CheckCollisionPointRec(mouse, RouteInputRect())) {
                routeInputFocused = true;
                return;
            }
            routeInputFocused = false;
            if (CheckCollisionPointRec(mouse, RouteGenerateRect())) { GenerateRoute(); return; }
            if (CheckCollisionPointRec(mouse, RouteSampleRect())) {
                routeInput = DefaultRoutePolyline();
                GenerateRoute();
                return;
            }
            if (CheckCollisionPointRec(mouse, RouteSaveRect())) { SaveRoute(); return; }
        }
    }

    // ------------------------------------------------------------- rajzolás
    void DrawButton(Rectangle rect, const char* label, Color accent, bool active = false) const {
        Vector2 mouse = GetUIMouse();
        bool hovered = CheckCollisionPointRec(mouse, rect);
        Color fill = active ? Fade(accent, 0.30f) : (hovered ? Color{28, 44, 68, 255} : Color{16, 28, 46, 255});
        DrawRectangleRec(rect, fill);
        DrawRectangleLinesEx(rect, 1.0f, accent);
        int fontSize = 14;
        float tw = TextWidth(label, fontSize, true);
        DrawUIText(label,
                   (int)(rect.x + (rect.width - tw) / 2.0f),
                   (int)(rect.y + (rect.height - fontSize) / 2.0f) - 1,
                   fontSize, accent, true);
    }

    void DrawCloseButton(Rectangle panel, Color accent) const {
        Rectangle r = CloseRect(panel);
        Vector2 mouse = GetUIMouse();
        bool hovered = CheckCollisionPointRec(mouse, r);
        DrawRectangleRec(r, hovered ? Color{60, 20, 28, 255} : Color{25, 16, 26, 255});
        DrawRectangleLinesEx(r, 1.0f, accent);
        float tw = TextWidth("X", 15, true);
        DrawUIText("X",
                   (int)(r.x + (r.width - tw) / 2.0f),
                   (int)(r.y + (r.height - 15) / 2.0f) - 1,
                   15, accent, true);
    }

    void DrawPanel(Rectangle r, Color accent) const {
        DrawRectangleRec(r, Color{10, 18, 32, 248});
        DrawRectangleLinesEx(r, 2.0f, accent);
    }

    void DrawBar(int x, int y, int w, int h, float ratio, Color fill, Color border) const {
        DrawRectangleRec(Rectangle{(float)x, (float)y, (float)w, (float)h}, Color{8, 14, 26, 255});
        float clamped = std::max(0.0f, std::min(1.0f, ratio));
        int fillW = (int)std::lround((w - 2) * clamped);
        if (fillW > 0) {
            DrawRectangle(x + 1, y + 1, fillW, h - 2, fill);
        }
        DrawRectangleLinesEx(Rectangle{(float)x, (float)y, (float)w, (float)h}, 1.0f, border);
    }

    void DrawStatsPage(const SystemState& state, Color accent) {
        const Color textCol = {230, 236, 245, 255};
        const Color muted = {135, 155, 185, 255};
        const Color gold = {255, 203, 0, 255};

        DrawUIText("[JÁTÉKOS ÁLLAPOTLAP]", 45, 122, 19, accent, true);
        const ClassEntry* activeClass = state.ActiveClass();
        std::string classText = "OSZTÁLY: " + (activeClass ? activeClass->name : state.RankTitle());
        Color classCol = CheckCollisionPointRec(GetUIMouse(), ClassSelectRect())
            ? Color{255, 228, 130, 255} : gold;
        DrawUIText(FitText(classText, 15, 355.0f, true).c_str(), 45, 148, 15, classCol, true);
        DrawUIText(TextFormat("RANG: %s", state.RankTitle().c_str()), 45, 167, 11, muted);

        const char* statNames[5] = {
            "ERŐ (STR)", "ÜGYESSÉG (AGI)", "ÉRZÉKELÉS (SEN)", "VITALITÁS (VIT)", "INTELLIGENCIA (INT)"
        };
        int statValues[5] = {
            state.EffStr(), state.EffAgi(), state.EffSen(), state.EffVit(), state.EffInt()
        };

        for (int i = 0; i < 5; i++) {
            int y = i * 42 + 188;
            DrawUIText(TextFormat("%s: %d", statNames[i], statValues[i]),
                       55, y, 18, textCol);

            bool canAllocate = state.statPoints > 0;
            Color plusColor = canAllocate ? gold : Color{90, 100, 115, 255};
            Rectangle r = PlusButtonRect(i);

            if (canAllocate) {
                DrawRectangleRec(Rectangle{r.x + 2, r.y + 2, r.width - 4, r.height - 4}, Color{35, 48, 68, 255});
            }
            DrawRectangleLinesEx(r, 1.0f, plusColor);
            float plusWidth = TextWidth("+", 22, true);
            DrawUIText("+",
                       (int)(r.x + (r.width - plusWidth) / 2.0f),
                       (int)(r.y + 1),
                       22, plusColor, true);
        }

        DrawUIText("A pontokat a [+] gombokkal vagy a", 55, 404, 12, muted);
        DrawUIText("[Q/W/E/R/T] billentyűkkel oszthatod el.", 55, 418, 12, muted);
        DrawUIText("Kaszt:[K] | Lobbi:[L] | Pet:[P] | Árny:[H]", 55, 432, 12, muted);
        DrawUIText("Párbaj:[D] | Pálya (Google Maps):[G]", 55, 446, 12, muted);
        DrawUIText(("EGYENLEG: " + FormatMoney(state.gold)).c_str(), 55, 466, 15, gold, true);

        // Jobb oldali harci összegzés
        DrawLine(412, 122, 412, 504, Fade(accent, 0.28f));
        DrawUIText("[HARCI STATISZTIKÁK]", 432, 122, 19, accent, true);

        int hp = state.MaxHp();
        int mp = state.MaxMp();
        DrawUIText(TextFormat("ÉLETERŐ: %d / %d", hp, hp), 432, 158, 14, textCol, true);
        DrawBar(432, 177, 306, 12, 1.0f, Color{220, 60, 70, 255}, Fade(accent, 0.5f));
        DrawUIText(TextFormat("MANA: %d / %d", mp, mp), 432, 198, 14, textCol, true);
        DrawBar(432, 217, 306, 12, 1.0f, Color{60, 130, 255, 255}, Fade(accent, 0.5f));

        int need = state.XpToNext();
        DrawUIText(TextFormat("TAPASZTALAT: %d / %d XP", state.xp, need), 432, 238, 14, textCol, true);
        DrawBar(432, 257, 306, 12, need > 0 ? (float)state.xp / (float)need : 0.0f, gold, Fade(accent, 0.5f));

        int infoY = 286;
        DrawUIText(TextFormat("TÁMADÓERŐ:  %d", state.Attack()), 432, infoY, 15, textCol); infoY += 23;
        DrawUIText(TextFormat("VÉDELEM:     %d", state.Defense()), 432, infoY, 15, textCol); infoY += 23;
        DrawUIText(TextFormat("SEBESSÉG:    %d", state.Speed()), 432, infoY, 15, textCol); infoY += 23;
        DrawUIText(TextFormat("KRITIKUS:    %d%%", state.CritChance()), 432, infoY, 15, textCol); infoY += 23;
        DrawUIText(TextFormat("MANA REGEN:  %d", state.ManaRegen()), 432, infoY, 15, textCol); infoY += 28;

        DrawLine(432, infoY, 738, infoY, Fade(accent, 0.3f));
        infoY += 10;
        DrawUIText(TextFormat("TELJESÍTETT KAPUK: %d / %d", state.CompletedGates(), (int)state.gates.size()),
                   432, infoY, 14, muted); infoY += 20;
        DrawUIText(TextFormat("KÖVETKEZŐ SZINTIG: %d XP", std::max(0, need - state.xp)),
                   432, infoY, 14, muted); infoY += 20;
        std::string bountyLine = "KITŰZÖTT BOUNTY: " + FormatBounty(state.TotalBounty());
        DrawUIText(bountyLine.c_str(), 432, infoY, 14, gold, true);
    }

    int DrawWrappedText(const std::string& text, int x, int y, int fontSize,
                        int maxWidth, int lineHeight, Color color) {
        std::istringstream words(text);
        std::string word, line;
        while (words >> word) {
            std::string candidate = line.empty() ? word : line + " " + word;
            if (TextWidth(candidate.c_str(), fontSize) > maxWidth && !line.empty()) {
                DrawUIText(line.c_str(), x, y, fontSize, color);
                y += lineHeight;
                line = word;
            } else {
                line = candidate;
            }
        }
        if (!line.empty()) {
            DrawUIText(line.c_str(), x, y, fontSize, color);
            y += lineHeight;
        }
        return y;
    }

    static void ScrollbarMetrics(Rectangle area, int totalItems, int visibleItems, int scroll,
                                 Rectangle& track, Rectangle& thumb) {
        float x = area.x + area.width - 12.0f;
        track = Rectangle{x, area.y + 4.0f, 8.0f, area.height - 8.0f};
        int maxScroll = std::max(0, totalItems - visibleItems);
        float thumbH = track.height;
        if (totalItems > 0) {
            thumbH = std::max(24.0f, track.height * visibleItems / (float)totalItems);
            if (thumbH > track.height) thumbH = track.height;
        }
        float ratio = maxScroll > 0 ? (float)scroll / (float)maxScroll : 0.0f;
        thumb = Rectangle{x, track.y + (track.height - thumbH) * ratio, 8.0f, thumbH};
    }

    void SetEntryScrollFromMouse(const SystemState&, Vector2 mouse) {
        Rectangle list = DbListRect();
        int n = (int)filtered.size();
        int maxScroll = std::max(0, n - ListVisibleRows);
        if (maxScroll <= 0) return;
        Rectangle track, thumb;
        ScrollbarMetrics(list, n, ListVisibleRows, entryScroll, track, thumb);
        float denom = track.height - thumb.height;
        float ratio = denom > 0.0f ? (mouse.y - track.y - thumb.height * 0.5f) / denom : 0.0f;
        ratio = std::max(0.0f, std::min(1.0f, ratio));
        entryScroll = (int)std::lround(ratio * maxScroll);
    }

    void SetPlayerScrollFromMouse(Vector2 mouse) {
        Rectangle list = DbListRect();
        int n = (int)playerFiltered.size();
        int maxScroll = std::max(0, n - ListVisibleRows);
        if (maxScroll <= 0) return;
        Rectangle track, thumb;
        ScrollbarMetrics(list, n, ListVisibleRows, playerScroll, track, thumb);
        float denom = track.height - thumb.height;
        float ratio = denom > 0.0f ? (mouse.y - track.y - thumb.height * 0.5f) / denom : 0.0f;
        ratio = std::max(0.0f, std::min(1.0f, ratio));
        playerScroll = (int)std::lround(ratio * maxScroll);
    }

    void DrawScrollbar(Rectangle area, int totalItems, int visibleItems, int scroll) const {
        int maxScroll = std::max(0, totalItems - visibleItems);
        if (maxScroll <= 0) return;
        Rectangle track, thumb;
        ScrollbarMetrics(area, totalItems, visibleItems, scroll, track, thumb);
        DrawRectangleRec(track, Color{24, 36, 54, 255});
        DrawRectangleLinesEx(track, 1.0f, Color{45, 62, 88, 255});
        bool dragging = (activeWindow == Window::Database && scrollbarDragging)
                     || (activeWindow == Window::Players && playerScrollbarDragging);
        Color thumbColor = dragging ? Color{255, 203, 0, 255} : Color{102, 191, 255, 255};
        DrawRectangleRec(thumb, thumbColor);
    }

    // -------------------------------------------------------- Játékosok ablak
    static std::string FormatNumber(int value) {
        std::string s = std::to_string(value);
        std::string out;
        int count = 0;
        for (int i = (int)s.size() - 1; i >= 0; i--) {
            out.push_back(s[i]);
            if (++count % 3 == 0 && i > 0) out.push_back(' ');
        }
        std::reverse(out.begin(), out.end());
        return out;
    }

    static std::string FormatBounty(int value) {
        return FormatNumber(value) + " ₩";
    }

    static Color PlayerCategoryColor(const std::string& category) {
        if (category == "FRIEND") return Color{0, 228, 48, 255};
        if (category == "ENEMY") return Color{255, 95, 95, 255};
        if (category == "NEMESIS") return Color{205, 110, 255, 255};
        if (category == "BOT") return Color{255, 190, 60, 255};
        return Color{160, 180, 205, 255};
    }

    void DrawPlayersWindow(const SystemState& state, Color accent) {
        Rectangle panel = DbPanelRect();
        DrawPanel(panel, accent);

        DrawUIText(TextFormat("JÁTÉKOSOK (%d)", (int)state.players.size()),
                   (int)panel.x + 22, (int)panel.y + 10, 22, accent, true);

        DrawUIText("KERESÉS:", 368, 41, 13, accent, true);
        Rectangle sr = SearchRect();
        DrawRectangleRec(sr, Color{6, 11, 20, 255});
        DrawRectangleLinesEx(sr, 1.0f, playerSearchFocused ? Color{255, 203, 0, 255} : Fade(accent, 0.45f));
        const char* searchView = playerSearch.empty() ? "Név, kategória, rang..." : playerSearch.c_str();
        BeginUIScissor((int)sr.x + 2, (int)sr.y + 2, (int)sr.width - 4, (int)sr.height - 4);
        DrawUIText(searchView, (int)sr.x + 8, (int)sr.y + 6, 14,
                   playerSearch.empty() ? Color{100, 115, 135, 255} : Color{230, 236, 245, 255});
        if (playerSearchFocused) {
            float tw = TextWidth(playerSearch.c_str(), 14);
            DrawRectangle((int)(sr.x + 8 + tw), (int)sr.y + 5, 2, 17, Color{255, 203, 0, 255});
        }
        EndScissorMode();
        if (!playerSearch.empty()) DrawButton(SearchClearRect(), "X", accent);

        DrawCloseButton(panel, accent);
        DrawLine((int)panel.x + 20, (int)panel.y + 48, (int)(panel.x + panel.width) - 20, (int)panel.y + 48,
                 Fade(accent, 0.4f));

        int filteredCount = (int)playerFiltered.size();
        DrawUIText("KATEGÓRIA:", 48, 88, 14, accent, true);
        DrawButton(CatLeftRect(), "<", accent);
        const char* catLabel = "NINCS ADAT";
        if (!playerCategories.empty()) {
            std::string label = playerCategories[playerCategory] + "  (" + std::to_string(filteredCount) + ")";
            catLabel = TextFormat("%s", label.c_str());
        }
        DrawUIText(catLabel, 176, 84, 15, Color{230, 236, 245, 255}, true);
        DrawButton(CatRightRect(), ">", accent);

        int filteredBounty = 0;
        for (int idx : playerFiltered) filteredBounty += state.players[idx].bounty;
        std::string bountyText = "BOUNTY ÖSSZESEN: " + FormatBounty(filteredBounty);
        float bw = TextWidth(bountyText.c_str(), 13, true);
        DrawUIText(bountyText.c_str(), (int)(708.0f - bw), 88, 13, Color{255, 203, 0, 255}, true);

        Rectangle list = DbListRect();
        DrawRectangleRec(list, Color{7, 13, 24, 255});
        DrawRectangleLinesEx(list, 1.0f, Fade(accent, 0.35f));

        int n = (int)playerFiltered.size();
        BeginUIScissor((int)list.x + 1, (int)list.y + 1, (int)list.width - 14, (int)list.height - 2);
        for (int row = 0; row < ListVisibleRows && playerScroll + row < n; row++) {
            int filteredIndex = playerScroll + row;
            const PlayerEntry& p = state.players[playerFiltered[filteredIndex]];
            Rectangle rr = Rectangle{list.x, list.y + row * ListRowHeight, list.width, (float)ListRowHeight};
            bool selected = filteredIndex == selectedPlayer;
            bool hovered = CheckCollisionPointRec(GetUIMouse(), rr);

            if (selected) DrawRectangleRec(rr, Color{28, 46, 72, 255});
            else if (hovered) DrawRectangleRec(rr, Color{18, 30, 48, 255});

            Color catColor = PlayerCategoryColor(p.category);
            bool friendRow = IsFriend(p.name);
            Color nameColor = friendRow ? Color{0, 228, 48, 255}
                                        : (selected ? Color{245, 248, 255, 255} : Color{185, 198, 218, 255});
            DrawUIText(p.name.c_str(), (int)list.x + 10, (int)rr.y + 7, 13, nameColor);
            float cw = TextWidth(p.category.c_str(), 11, true);
            DrawUIText(p.category.c_str(), (int)(list.x + list.width - 18.0f - cw), (int)rr.y + 8, 11, catColor, true);
        }
        EndScissorMode();

        DrawScrollbar(list, n, ListVisibleRows, playerScroll);

        int detailX = 372;
        int detailWidth = (int)(panel.x + panel.width) - 28 - detailX;
        DrawLine(detailX - 12, (int)list.y, detailX - 12, (int)(list.y + list.height), Fade(accent, 0.3f));

        if (n > 0) {
            const PlayerEntry& p = state.players[playerFiltered[std::max(0, std::min(selectedPlayer, n - 1))]];
            int y = (int)list.y + 1;
            Color catColor = PlayerCategoryColor(p.category);
            DrawUIText(p.category.c_str(), detailX, y, 19, catColor, true);
            if (IsFriend(p.name)) {
                const char* tag = "BARÁT";
                float tw = TextWidth(tag, 12, true);
                DrawUIText(tag, (int)(detailX + detailWidth - tw), y + 4, 12,
                           Color{0, 228, 48, 255}, true);
            }
            y += 25;
            y = DrawWrappedText(p.name, detailX, y, 19, detailWidth, 23, Color{245, 248, 255, 255});
            y += 3;
            DrawUIText(TextFormat("RANG: %s   |   SZINT: %d", p.rank.c_str(), p.level),
                       detailX, y, 14, Color{150, 180, 215, 255});
            y += 20;
            DrawUIText(TextFormat("STÁTUSZ: %s", p.status.c_str()), detailX, y, 14, Color{180, 195, 215, 255});
            y += 22;

            Rectangle br = Rectangle{(float)detailX, (float)y, (float)detailWidth, 34};
            DrawRectangleRec(br, Color{16, 26, 44, 255});
            DrawRectangleLinesEx(br, 1.0f, Fade(catColor, 0.6f));
            DrawUIText("BOUNTY:", detailX + 10, y + 9, 14, catColor, true);
            std::string bountyStr = FormatBounty(p.bounty);
            float btw = TextWidth(bountyStr.c_str(), 17, true);
            DrawUIText(bountyStr.c_str(), (int)(detailX + detailWidth - 10.0f - btw), y + 7, 17,
                       Color{255, 203, 0, 255}, true);
            y += 46;

            DrawLine(detailX, y, (int)(panel.x + panel.width) - 28, y, Fade(accent, 0.3f));
            y += 9;
            DrawUIText("[LEÍRÁS]", detailX, y, 14, accent, true);
            y += 19;
            y = DrawWrappedText(p.description, detailX, y, 15, detailWidth, 20, Color{220, 225, 235, 255});
            y += 8;
            DrawUIText("[KÉPESSÉGEK]", detailX, y, 14, accent, true);
            y += 19;
            DrawWrappedText(p.abilities, detailX, y, 15, detailWidth, 20, Color{220, 225, 235, 255});
        } else {
            const char* emptyMsg = state.players.empty()
                ? "NINCS BETÖLTHETŐ JÁTÉKOS ADAT (players.tsv)"
                : "NINCS TALÁLAT A KERESÉSRE";
            DrawUIText(emptyMsg, detailX, 200, 16, Color{255, 120, 120, 255}, true);
        }

        bool selectedIsFriend = false;
        if (n > 0) {
            const PlayerEntry& p = state.players[playerFiltered[std::max(0, std::min(selectedPlayer, n - 1))]];
            selectedIsFriend = IsFriend(p.name);
        }
        DrawButton(PlayersFriendRect(), selectedIsFriend ? "BARÁT ELTÁVOLÍTÁSA" : "BARÁT HOZZÁADÁSA", accent);
        DrawButton(PlayersDuelRect(), "PÁRBAJ", accent);
        DrawButton(PlayersLobbyRect(), "LOBBI / KLÁN", accent);
        DrawUIText("[EGÉR/FEL-LE]: Választás  |  [/]: Keresés  |  [BAL-JOBB]: Kategória  |  [F]: Barát  |  [L]: Lobbi / Klán",
                   (int)panel.x + 22, (int)(panel.y + panel.height) - 21, 12, Color{120, 140, 165, 255});
    }

    // ------------------------------------------------------------- Quest ablak
    void DrawQuestWindow(const SystemState& state, Color accent) {
        Rectangle panel = QuestPanelRect();
        DrawPanel(panel, accent);

        DrawUIText("KAPUK / KÜLDETÉSEK", (int)panel.x + 22, (int)panel.y + 14, 20, accent, true);
        DrawUIText(TextFormat("SZINT: %d  |  PONTOK: %d  |  XP: %d/%d",
                              state.level, state.statPoints, state.xp, state.XpToNext()),
                   334, (int)panel.y + 17, 13, Color{180, 195, 215, 255});
        DrawCloseButton(panel, accent);
        DrawLine((int)panel.x + 20, (int)panel.y + 48, (int)(panel.x + panel.width) - 20, (int)panel.y + 48, Fade(accent, 0.4f));

        Rectangle list = QuestListRect();
        DrawRectangleRec(list, Color{7, 13, 24, 255});
        DrawRectangleLinesEx(list, 1.0f, Fade(accent, 0.35f));

        int n = (int)state.gates.size();
        for (int row = 0; row < QuestVisibleRows && questScroll + row < n; row++) {
            int index = questScroll + row;
            const GateQuest& g = state.gates[index];
            float rowY = list.y + row * QuestRowHeight;
            Rectangle rr = Rectangle{list.x, rowY, list.width - 8, (float)QuestRowHeight};
            bool hovered = CheckCollisionPointRec(GetUIMouse(), rr);

            if (g.completed) DrawRectangleRec(rr, Color{12, 34, 24, 255});
            else if (hovered) DrawRectangleRec(rr, Color{18, 30, 48, 255});

            Color headColor = g.completed ? Color{0, 228, 48, 255} : accent;
            int tx = (int)list.x + 14;
            DrawUIText(TextFormat("[%s] %s // %s", g.rank.c_str(), g.code.c_str(), g.name.c_str()),
                       tx, (int)rowY + 5, 15, headColor, true);

            DrawUIText(TextFormat("CÉL: %s", g.objective.c_str()),
                       tx, (int)rowY + 27, 13, Color{190, 203, 222, 255});

            const char* progress = TextFormat("%d / %d %s", g.current, g.target, g.unit.c_str());
            float pw = TextWidth(progress, 13, true);
            DrawUIText(progress, (int)(576 - pw), (int)rowY + 27, 13,
                       g.completed ? Color{0, 228, 48, 255} : Color{255, 203, 0, 255}, true);

            const char* reward = TextFormat("JUTALOM: +%d XP, +%d PONT", g.xpReward, g.statReward);
            DrawUIText(reward, tx, (int)rowY + 43, 11,
                       g.completed ? Color{90, 160, 110, 255} : Color{170, 150, 85, 255});

            Rectangle btn = QuestCompleteRect(row);
            if (g.completed) {
                float tw = TextWidth("KÉSZ", 15, true);
                DrawUIText("KÉSZ", (int)(btn.x + (btn.width - tw) / 2.0f), (int)btn.y + 6, 15, Color{0, 228, 48, 255}, true);
            } else {
                DrawButton(btn, "TELJESÍTÉS", accent);
            }
        }

        DrawScrollbar(list, n, QuestVisibleRows, questScroll);
        DrawUIText("[EGÉR / FEL-LE]: Tallózás   |   [TELJESÍTÉS]: Küldetés teljesítése",
                   (int)panel.x + 22, (int)(panel.y + panel.height) - 17, 12, Color{120, 140, 165, 255});
    }

    // ------------------------------------------------------------ Adatbázis ablak
    void DrawDbWindow(const SystemState& state, Color accent) {
        Rectangle panel = DbPanelRect();
        DrawPanel(panel, accent);

        DrawUIText(TextFormat("ANIME ADATBÁZIS (%d)", (int)state.entries.size()),
                   (int)panel.x + 22, (int)panel.y + 10, 22, accent, true);

        DrawUIText("KERESÉS:", 368, 41, 13, accent, true);
        Rectangle sr = SearchRect();
        DrawRectangleRec(sr, Color{6, 11, 20, 255});
        DrawRectangleLinesEx(sr, 1.0f, searchFocused ? Color{255, 203, 0, 255} : Fade(accent, 0.45f));
        const char* searchView = search.empty() ? "Kód, név, év, leírás..." : search.c_str();
        BeginUIScissor((int)sr.x + 2, (int)sr.y + 2, (int)sr.width - 4, (int)sr.height - 4);
        DrawUIText(searchView, (int)sr.x + 8, (int)sr.y + 6, 14,
                   search.empty() ? Color{100, 115, 135, 255} : Color{230, 236, 245, 255});
        if (searchFocused) {
            float tw = TextWidth(search.c_str(), 14);
            DrawRectangle((int)(sr.x + 8 + tw), (int)sr.y + 5, 2, 17, Color{255, 203, 0, 255});
        }
        EndScissorMode();
        if (!search.empty()) DrawButton(SearchClearRect(), "X", accent);

        DrawCloseButton(panel, accent);
        DrawLine((int)panel.x + 20, (int)panel.y + 48, (int)(panel.x + panel.width) - 20, (int)panel.y + 48, Fade(accent, 0.4f));

        int filteredCount = (int)filtered.size();
        DrawUIText("KATEGÓRIA:", 48, 88, 14, accent, true);
        DrawButton(CatLeftRect(), "<", accent);
        const char* catLabel = "NINCS ADAT";
        if (!categories.empty()) {
            std::string label = categories[entryCategory] + "  (" + std::to_string(filteredCount) + ")";
            catLabel = TextFormat("%s", label.c_str());
        }
        DrawUIText(catLabel, 176, 84, 15, Color{230, 236, 245, 255}, true);
        DrawButton(CatRightRect(), ">", accent);

        Rectangle list = DbListRect();
        DrawRectangleRec(list, Color{7, 13, 24, 255});
        DrawRectangleLinesEx(list, 1.0f, Fade(accent, 0.35f));

        int n = (int)filtered.size();
        BeginUIScissor((int)list.x + 1, (int)list.y + 1, (int)list.width - 14, (int)list.height - 2);
        for (int row = 0; row < ListVisibleRows && entryScroll + row < n; row++) {
            int filteredIndex = entryScroll + row;
            const AnimeEntry& entry = state.entries[filtered[filteredIndex]];
            Rectangle rr = Rectangle{list.x, list.y + row * ListRowHeight, list.width, (float)ListRowHeight};
            bool selected = filteredIndex == selectedEntry;
            bool hovered = CheckCollisionPointRec(GetUIMouse(), rr);

            if (selected) DrawRectangleRec(rr, Color{28, 46, 72, 255});
            else if (hovered) DrawRectangleRec(rr, Color{18, 30, 48, 255});

            Color codeColor = selected ? Color{255, 203, 0, 255} : accent;
            Color titleColor = selected ? Color{245, 248, 255, 255} : Color{185, 198, 218, 255};
            DrawUIText(entry.code.c_str(), (int)list.x + 10, (int)rr.y + 7, 13, codeColor, true);
            std::string shownTitle = FitText(entry.title, 13, list.width - 14.0f - 108.0f - 4.0f);
            DrawUIText(shownTitle.c_str(), (int)list.x + 108, (int)rr.y + 7, 13, titleColor);
        }
        EndScissorMode();

        DrawScrollbar(list, n, ListVisibleRows, entryScroll);

        int detailX = 372;
        int detailWidth = (int)(panel.x + panel.width) - 28 - detailX;
        DrawLine(detailX - 12, (int)list.y, detailX - 12, (int)(list.y + list.height), Fade(accent, 0.3f));

        if (n > 0) {
            const AnimeEntry& entry = state.entries[filtered[std::max(0, std::min(selectedEntry, n - 1))]];
            bool listEntry = entry.category.rfind("ANIMÉK", 0) == 0;
            int y = (int)list.y + 1;
            DrawUIText(entry.code.c_str(), detailX, y, 19, accent, true);
            y += 25;
            y = DrawWrappedText(entry.title, detailX, y, 19, detailWidth, 23, Color{245, 248, 255, 255});
            y += 5;
            DrawUIText(TextFormat("KATEGÓRIA: %s", entry.category.c_str()), detailX, y, 14, Color{150, 180, 215, 255});
            y += 18;
            if (listEntry) {
                DrawUIText(TextFormat("ÉV: %s   |   STÁTUSZ: %s", entry.rank.c_str(), entry.status.c_str()),
                           detailX, y, 14, Color{255, 203, 0, 255}, true);
            } else {
                DrawUIText(TextFormat("RANG: %s   |   STÁTUSZ: %s", entry.rank.c_str(), entry.status.c_str()),
                           detailX, y, 14, Color{255, 203, 0, 255}, true);
            }
            y += 19;
            DrawLine(detailX, y, (int)(panel.x + panel.width) - 28, y, Fade(accent, 0.3f));
            y += 9;
            DrawUIText(listEntry ? "[FORRÁS]" : "[LEÍRÁS]", detailX, y, 14, accent, true);
            y += 19;
            y = DrawWrappedText(entry.description, detailX, y, 15, detailWidth, 20, Color{220, 225, 235, 255});
            if (!listEntry) {
                y += 8;
                DrawUIText("[KÉPESSÉGEK]", detailX, y, 14, accent, true);
                y += 19;
                DrawWrappedText(entry.abilities, detailX, y, 15, detailWidth, 20, Color{220, 225, 235, 255});
            }
        } else {
            const char* emptyMsg = state.entries.empty()
                ? "NINCS BETÖLTHETŐ ANIME ADAT (anime_archive.tsv)"
                : "NINCS TALÁLAT A KERESÉSRE";
            DrawUIText(emptyMsg, detailX, 200, 16, Color{255, 120, 120, 255}, true);
        }

        DrawUIText("[EGÉR]: Tallózás  |  [FEL-LE]: Választás  |  [/]: Keresés  |  [BAL-JOBB]: Kategória  |  Scrollbar húzható",
                   (int)panel.x + 22, (int)(panel.y + panel.height) - 21, 13, Color{120, 140, 165, 255});
    }

    void DrawDisplayWindow(const SystemState& state, Color accent) {
        (void)state;
        Rectangle panel = DisplayPanelRect();
        DrawPanel(panel, accent);
        DrawUIText("KÉPERNYŐ MÓD", (int)panel.x + 22, (int)panel.y + 14, 20, accent, true);
        DrawCloseButton(panel, accent);
        DrawLine((int)panel.x + 20, (int)panel.y + 46, (int)(panel.x + panel.width) - 20, (int)panel.y + 46, Fade(accent, 0.4f));

        const char* options[3] = {
            "Ablakos 1200 x 900 (átméretezhető)",
            "Ablakos Full HD 1920 x 1080",
            "Teljes képernyő (Full HD)"
        };
        for (int i = 0; i < 3; i++) {
            Rectangle r = DisplayOptionRect(i);
            bool active = displayMode == i;
            Color fill = active ? Fade(accent, 0.30f) : Color{16, 28, 46, 255};
            if (!active && CheckCollisionPointRec(GetUIMouse(), r)) fill = Color{28, 44, 68, 255};
            DrawRectangleRec(r, fill);
            DrawRectangleLinesEx(r, active ? 2.0f : 1.0f, accent);
            float tw = TextWidth(options[i], 15, true);
            DrawUIText(options[i], (int)(r.x + (r.width - tw) / 2.0f), (int)(r.y + 9), 15,
                       active ? Color{255, 203, 0, 255} : accent, true);
        }

        DrawUIText("F11: Teljes képernyő / ablakos váltás", (int)panel.x + 22,
                   (int)(panel.y + panel.height) - 20, 12, Color{120, 140, 165, 255});
        DrawUIText("Az ablak sarkánál húzva szabadon méretezhető (nagyobb / kisebb).", (int)panel.x + 22,
                   (int)(panel.y + panel.height) - 36, 11, Color{120, 140, 165, 255});
    }

    // ----------------------------------------------------------- Dungeon ablak
    void DrawDungeonMap(const dscript::DungeonMap& map, Color accent) {
        int gx = DungeonGridX;
        int gy = DungeonGridY;
        int cell = DungeonCellSize;
        int w = dscript::DungeonMap::COLS * cell;
        int h = dscript::DungeonMap::ROWS * cell;

        DrawRectangleRec(Rectangle{(float)gx, (float)gy, (float)w, (float)h}, Color{6, 10, 18, 255});

        for (int y = 0; y < dscript::DungeonMap::ROWS; y++) {
            for (int x = 0; x < dscript::DungeonMap::COLS; x++) {
                auto c = map.cells[y][x];
                if (c == dscript::DungeonMap::Empty) continue;
                Color col = {60, 100, 150, 255};
                switch (c) {
                    case dscript::DungeonMap::Wall: col = {72, 132, 196, 255}; break;
                    case dscript::DungeonMap::Floor: col = {36, 52, 76, 255}; break;
                    case dscript::DungeonMap::Start: col = {0, 220, 90, 255}; break;
                    case dscript::DungeonMap::Exit: col = {255, 170, 0, 255}; break;
                    case dscript::DungeonMap::Enemy: col = {235, 55, 65, 255}; break;
                    case dscript::DungeonMap::Treasure: col = {205, 90, 255, 255}; break;
                    default: break;
                }
                DrawRectangle(gx + x * cell + 1, gy + y * cell + 1, cell - 2, cell - 2, col);
            }
        }

        DrawRectangleLinesEx(Rectangle{(float)gx, (float)gy, (float)w, (float)h}, 1.0f, Fade(accent, 0.7f));

        float cx = gx + map.turtleX * cell + cell / 2.0f;
        float cy = gy + map.turtleY * cell + cell / 2.0f;
        static const int dx[4] = {1, 0, -1, 0};
        static const int dy[4] = {0, 1, 0, -1};
        Color tcol = {255, 230, 80, 255};
        DrawCircleV(Vector2{cx, cy}, cell * 0.34f, tcol);
        DrawLineEx(Vector2{cx, cy}, Vector2{cx + dx[map.dir] * cell * 0.55f, cy + dy[map.dir] * cell * 0.55f}, 2.0f, Color{255, 255, 255, 255});
    }

    void DrawDungeonLegend(int x, int y) {
        struct Item { Color c; const char* label; };
        const Item items[] = {
            {{72, 132, 196, 255}, "FAL"},
            {{0, 220, 90, 255}, "START"},
            {{255, 170, 0, 255}, "KIJÁRAT"},
            {{235, 55, 65, 255}, "ELLENSÉG"},
            {{205, 90, 255, 255}, "KINCS"}
        };
        for (const auto& it : items) {
            DrawRectangle(x, y + 2, 9, 9, it.c);
            DrawUIText(it.label, x + 13, y, 11, Color{170, 185, 205, 255});
            x += 13 + (int)TextWidth(it.label, 11) + 12;
        }
    }

    void DrawDungeonWindow(const SystemState& state, Color accent) {
        (void)state;
        Rectangle panel = DungeonPanelRect();
        DrawPanel(panel, accent);

        DrawUIText("KAPU // TÉRKÉP SCRIPT", (int)panel.x + 22, (int)panel.y + 12, 20, accent, true);
        DrawCloseButton(panel, accent);
        DrawLine((int)panel.x + 20, (int)panel.y + 44, (int)(panel.x + panel.width) - 20, (int)panel.y + 44, Fade(accent, 0.4f));

        DrawDungeonMap(dungeonMap, accent);
        DrawDungeonLegend(DungeonGridX, 458);
        DrawWrappedText(dungeonMessage, DungeonGridX, 475, 12, 385, 15,
                        dungeonOk ? Color{0, 228, 48, 255} : Color{255, 110, 110, 255});

        DrawUIText("SCRIPT // gate.scr", 462, 163, 13, accent, true);
        Rectangle ed = DungeonEditorRect();
        DrawRectangleRec(ed, Color{6, 11, 20, 255});
        DrawRectangleLinesEx(ed, 1.0f, Fade(accent, 0.45f));

        int cursorLine = CursorLine();
        int visibleLines = (int)((ed.height - 8) / EditorLineHeight);
        if (cursorLine < dungeonScrollLine) dungeonScrollLine = cursorLine;
        if (cursorLine >= dungeonScrollLine + visibleLines) dungeonScrollLine = cursorLine - visibleLines + 1;
        int total = TotalLines();
        int maxScroll = std::max(0, total - visibleLines);
        dungeonScrollLine = std::max(0, std::min(dungeonScrollLine, maxScroll));

        BeginUIScissor((int)ed.x + 2, (int)ed.y + 2, (int)ed.width - 4, (int)ed.height - 4);
        for (int line = dungeonScrollLine; line < total && line < dungeonScrollLine + visibleLines; line++) {
            int y = (int)ed.y + 4 + (line - dungeonScrollLine) * EditorLineHeight;
            DrawUIText(TextFormat("%d", line + 1), (int)ed.x + 6, y, 11, Color{95, 115, 140, 255});
            int s = LineStart(line);
            int e = LineEnd(line);
            std::string text = dungeonScript.substr(s, e - s);
            DrawUIText(text.c_str(), (int)ed.x + 30, y, 12, Color{215, 225, 240, 255});
            if (line == cursorLine) {
                std::string prefix = dungeonScript.substr(s, dungeonCursor - s);
                float pw = TextWidth(prefix.c_str(), 12);
                DrawRectangle((int)(ed.x + 30 + pw), y, 2, 13, Color{255, 203, 0, 255});
            }
        }
        EndScissorMode();

        DrawUIText("SZERKESZTÉS: nyilak, Enter, Backspace", 462, 460, 11, Color{120, 140, 165, 255});
        DrawButton(DungeonRunRect(), "FUTTATÁS", accent);
        DrawButton(DungeonResetRect(), "ALAP", accent);
        DrawUIText("[F5 / Ctrl+Enter]: Futtatás   |   [EGÉR]: Kurzor", (int)panel.x + 22, (int)(panel.y + panel.height) - 15, 11, Color{120, 140, 165, 255});
    }

    // ----------------------------------------------------------- Kasztok ablak
    static Color ClassRarityColor(const std::string& rarity) {
        if (rarity == "MITIKUS") return Color{255, 90, 90, 255};
        if (rarity == "LEGENDÁS") return Color{255, 203, 0, 255};
        if (rarity == "EPIKUS") return Color{205, 110, 255, 255};
        if (rarity == "RITKA") return Color{92, 190, 255, 255};
        return Color{170, 185, 205, 255};
    }

    void DrawClassesWindow(const SystemState& state, Color accent) {
        const Color gold = {255, 203, 0, 255};
        const Color green = {0, 228, 48, 255};
        const Color red = {255, 95, 95, 255};

        Rectangle panel = DbPanelRect();
        DrawPanel(panel, accent);
        DrawUIText(TextFormat("KASZTOK (%d)", (int)state.classes.size()),
                   (int)panel.x + 22, (int)panel.y + 10, 22, accent, true);

        DrawUIText("KERESÉS:", 368, 41, 13, accent, true);
        Rectangle sr = SearchRect();
        DrawRectangleRec(sr, Color{6, 11, 20, 255});
        DrawRectangleLinesEx(sr, 1.0f, classSearchFocused ? gold : Fade(accent, 0.45f));
        const char* searchView = classSearch.empty() ? "Név, elem, ritkaság..." : classSearch.c_str();
        BeginUIScissor((int)sr.x + 2, (int)sr.y + 2, (int)sr.width - 4, (int)sr.height - 4);
        DrawUIText(searchView, (int)sr.x + 8, (int)sr.y + 6, 14,
                   classSearch.empty() ? Color{100, 115, 135, 255} : Color{230, 236, 245, 255});
        if (classSearchFocused) {
            float tw = TextWidth(classSearch.c_str(), 14);
            DrawRectangle((int)(sr.x + 8 + tw), (int)sr.y + 5, 2, 17, gold);
        }
        EndScissorMode();
        if (!classSearch.empty()) DrawButton(SearchClearRect(), "X", accent);

        DrawCloseButton(panel, accent);
        DrawLine((int)panel.x + 20, (int)panel.y + 48, (int)(panel.x + panel.width) - 20,
                 (int)panel.y + 48, Fade(accent, 0.4f));

        int filteredCount = (int)classFiltered.size();
        DrawUIText("ARKETÍPUS:", 48, 88, 14, accent, true);
        DrawButton(CatLeftRect(), "<", accent);
        const char* catLabel = "NINCS ADAT";
        if (!classCategories.empty()) {
            std::string label = classCategories[classCategory] + "  (" + std::to_string(filteredCount) + ")";
            catLabel = TextFormat("%s", label.c_str());
        }
        DrawUIText(catLabel, 176, 84, 15, Color{230, 236, 245, 255}, true);
        DrawButton(CatRightRect(), ">", accent);

        Rectangle list = DbListRect();
        DrawRectangleRec(list, Color{7, 13, 24, 255});
        DrawRectangleLinesEx(list, 1.0f, Fade(accent, 0.35f));

        int n = (int)classFiltered.size();
        BeginUIScissor((int)list.x + 1, (int)list.y + 1, (int)list.width - 14, (int)list.height - 2);
        for (int row = 0; row < ListVisibleRows && classScroll + row < n; row++) {
            int filteredIndex = classScroll + row;
            int entryIndex = classFiltered[filteredIndex];
            const ClassEntry& c = state.classes[entryIndex];
            Rectangle rr = Rectangle{list.x, list.y + row * ListRowHeight, list.width, (float)ListRowHeight};
            bool selected = filteredIndex == selectedClassEntry;
            bool isActive = entryIndex == state.activeClass;
            bool hovered = CheckCollisionPointRec(GetUIMouse(), rr);

            if (selected) DrawRectangleRec(rr, Color{28, 46, 72, 255});
            else if (hovered) DrawRectangleRec(rr, Color{18, 30, 48, 255});

            Color rarityCol = ClassRarityColor(c.rarity);
            DrawUIText(c.code.c_str(), (int)list.x + 10, (int)rr.y + 7, 13,
                       selected ? gold : rarityCol, true);
            Color nameCol = isActive ? green : (selected ? Color{245, 248, 255, 255} : Color{185, 198, 218, 255});
            std::string shownName = FitText(c.name, 13, list.width - 14.0f - 108.0f - 4.0f, selected);
            DrawUIText(shownName.c_str(), (int)list.x + 108, (int)rr.y + 7, 13, nameCol, isActive);
        }
        EndScissorMode();
        DrawScrollbar(list, n, ListVisibleRows, classScroll);

        int detailX = 372;
        int detailWidth = (int)(panel.x + panel.width) - 28 - detailX;
        DrawLine(detailX - 12, (int)list.y, detailX - 12, (int)(list.y + list.height), Fade(accent, 0.3f));

        if (n > 0) {
            int idx = classFiltered[std::max(0, std::min(selectedClassEntry, n - 1))];
            const ClassEntry& c = state.classes[idx];
            bool unlocked = state.level >= c.requiredLevel;
            bool isActive = idx == state.activeClass;
            Color rarityCol = ClassRarityColor(c.rarity);
            int y = (int)list.y + 1;

            DrawUIText(c.code.c_str(), detailX, y, 19, rarityCol, true);
            if (isActive) {
                const char* tag = "AKTÍV KASZT";
                float tw = TextWidth(tag, 12, true);
                DrawUIText(tag, (int)(detailX + detailWidth - tw), y + 4, 12, green, true);
            }
            y += 25;
            y = DrawWrappedText(c.name, detailX, y, 19, detailWidth, 23, Color{245, 248, 255, 255});
            y += 5;
            DrawUIText(TextFormat("ARKETÍPUS: %s   |   ELEM: %s", c.archetype.c_str(), c.element.c_str()),
                       detailX, y, 14, Color{150, 180, 215, 255});
            y += 18;
            DrawUIText(TextFormat("RITKASÁG: %s   |   SZÜKSÉGES SZINT: %d",
                                  c.rarity.c_str(), c.requiredLevel),
                       detailX, y, 14, rarityCol, true);
            y += 19;
            if (isActive) {
                DrawUIText("STÁTUSZ: AKTÍV KASZT", detailX, y, 13, green, true);
            } else if (unlocked) {
                DrawUIText("STÁTUSZ: KIVÁLASZTHATÓ", detailX, y, 13, gold, true);
            } else {
                DrawUIText(TextFormat("STÁTUSZ: MÉG NEM ÉRHETŐ EL (%d. szint)", c.requiredLevel),
                           detailX, y, 13, red, true);
            }
            y += 20;
            DrawLine(detailX, y, (int)(panel.x + panel.width) - 28, y, Fade(accent, 0.3f));
            y += 9;

            DrawUIText("[BÓNUSZOK]", detailX, y, 14, accent, true);
            y += 19;
            const char* bonusNames[5] = {"ERŐ", "ÜGYESSÉG", "ÉRZÉKELÉS", "VITALITÁS", "INTELLIGENCIA"};
            std::string bonusText;
            for (int i = 0; i < 5; i++) {
                if (c.bonus[i] <= 0) continue;
                if (!bonusText.empty()) bonusText += ", ";
                bonusText += std::string(bonusNames[i]) + " +" + std::to_string(c.bonus[i]);
            }
            if (bonusText.empty()) bonusText = "Nincs stat bónusz";
            y = DrawWrappedText(bonusText, detailX, y, 15, detailWidth, 20, Color{255, 225, 130, 255});
            y += 8;

            DrawUIText("[LEÍRÁS]", detailX, y, 14, accent, true);
            y += 19;
            DrawWrappedText(c.description, detailX, y, 15, detailWidth, 20, Color{220, 225, 235, 255});

            Color btnCol = isActive ? green : (unlocked ? accent : Color{110, 125, 145, 255});
            const char* btnLabel = isActive ? "AKTÍV KASZT" : (unlocked ? "KASZT KIVÁLASZTÁSA" : "MÉG ZÁRT");
            DrawButton(ClassSelectButtonRect(), btnLabel, btnCol);
        } else {
            const char* emptyMsg = state.classes.empty()
                ? "NINCS BETÖLTHETŐ KASZT ADAT (classes.tsv)"
                : "NINCS TALÁLAT A KERESÉSRE";
            DrawUIText(emptyMsg, detailX, 200, 16, red, true);
        }

        DrawUIText("[EGÉR]: Tallózás  |  [FEL-LE]: Választás  |  [/]: Keresés  |  [BAL-JOBB]: Archetípus  |  [ENTER]: Kiválasztás",
                   (int)panel.x + 22, (int)(panel.y + panel.height) - 21, 12, Color{120, 140, 165, 255});
    }

    void DrawDungeonListWindow(const SystemState& state, Color accent) {
        const Color muted = {135, 155, 185, 255};
        const Color gold = {255, 203, 0, 255};

        Rectangle panel = DbPanelRect();
        DrawPanel(panel, accent);

        DrawUIText(TextFormat("DUNGEONOK / KAPUK (%d)", (int)state.dungeons.size()),
                   (int)panel.x + 22, (int)panel.y + 10, 22, accent, true);
        long long now = (long long)std::time(nullptr);
        std::string clockStr = "AKTUÁLIS IDŐ: " + FormatClock(now);
        float cw = TextWidth(clockStr.c_str(), 14, true);
        DrawUIText(clockStr.c_str(), (int)(panel.x + panel.width - 62.0f - cw), (int)panel.y + 16, 14, gold, true);
        DrawButton(DungeonsRouteRect(), "PÁLYA", accent);
        DrawCloseButton(panel, accent);
        DrawLine((int)panel.x + 20, (int)panel.y + 48, (int)(panel.x + panel.width) - 20,
                 (int)panel.y + 48, Fade(accent, 0.4f));

        DrawUIText("KAPUK LISTÁJA", 42, 88, 14, accent, true);
        int lx = 560;
        struct Legend { const char* label; Color c; };
        const Legend legends[] = {
            {"NYITVA", PhaseColor(DungeonPhase::Open)},
            {"KÖZELGŐ", PhaseColor(DungeonPhase::Upcoming)},
            {"ZÁRVA", PhaseColor(DungeonPhase::Closed)}
        };
        for (const auto& lg : legends) {
            DrawRectangle(lx, 92, 8, 8, lg.c);
            DrawUIText(lg.label, lx + 12, 88, 12, muted);
            lx += 12 + (int)TextWidth(lg.label, 12) + 16;
        }

        Rectangle list = DbListRect();
        DrawRectangleRec(list, Color{7, 13, 24, 255});
        DrawRectangleLinesEx(list, 1.0f, Fade(accent, 0.35f));

        int n = (int)state.dungeons.size();
        BeginUIScissor((int)list.x + 1, (int)list.y + 1, (int)list.width - 14, (int)list.height - 2);
        for (int row = 0; row < DungeonVisibleRows && dungeonScroll + row < n; row++) {
            int index = dungeonScroll + row;
            const DungeonEntry& d = state.dungeons[index];
            DungeonPhase ph = PhaseOf(d, now);
            Color pc = PhaseColor(ph);
            Rectangle rr = Rectangle{list.x, (float)(list.y + row * DungeonRowHeight), list.width,
                                     (float)DungeonRowHeight};
            bool selected = index == selectedDungeon;
            bool hovered = CheckCollisionPointRec(GetUIMouse(), rr);

            if (selected) DrawRectangleRec(rr, Color{28, 46, 72, 255});
            else if (hovered) DrawRectangleRec(rr, Color{18, 30, 48, 255});

            std::string head = "[" + d.rank + "] " + d.code + " // " + d.name;
            head = FitText(head, 13, list.width - 14.0f - 20.0f, true);
            DrawUIText(head.c_str(), (int)list.x + 10, (int)rr.y + 5, 13, selected ? gold : accent, true);

            std::string status;
            if (ph == DungeonPhase::Open) {
                status = "NYITVA · " + FormatDuration(d.closeEpoch - now) + " van hátra";
            } else if (ph == DungeonPhase::Upcoming) {
                status = "KÖZELGŐ · nyílik " + FormatDuration(d.openEpoch - now) + " múlva";
            } else {
                status = "ZÁRVA · " + FormatDuration(now - d.closeEpoch) + " óta";
            }
            DrawUIText(status.c_str(), (int)list.x + 10, (int)rr.y + 23, 11, pc, true);
        }
        EndScissorMode();
        DrawScrollbar(list, n, DungeonVisibleRows, dungeonScroll);

        int detailX = 372;
        int detailWidth = (int)(panel.x + panel.width) - 28 - detailX;
        DrawLine(detailX - 12, (int)list.y, detailX - 12, (int)(list.y + list.height), Fade(accent, 0.3f));

        if (n > 0) {
            int idx = std::max(0, std::min(selectedDungeon, n - 1));
            const DungeonEntry& d = state.dungeons[idx];
            DungeonPhase ph = PhaseOf(d, now);
            Color pc = PhaseColor(ph);
            int y = (int)list.y + 1;

            DrawUIText(TextFormat("%s // %s", d.code.c_str(), d.rank.c_str()), detailX, y, 19, accent, true);
            y += 25;
            y = DrawWrappedText(d.name, detailX, y, 19, detailWidth, 23, Color{245, 248, 255, 255});
            y += 2;
            if (!d.description.empty()) {
                y = DrawWrappedText(d.description, detailX, y, 12, detailWidth, 15, muted);
                y += 2;
            }

            long long totalDur = std::max(0LL, d.closeEpoch - d.openEpoch);
            long long elapsed = std::max(0LL, std::min(now - d.openEpoch, totalDur));
            long long untilClose = std::max(0LL, d.closeEpoch - now);
            std::string statusLine = PhaseLabel(ph);
            if (ph == DungeonPhase::Open) {
                long long remMin = (untilClose + 59) / 60;
                statusLine += "  ·  " + std::to_string(remMin) + " perc van hátra";
            } else if (ph == DungeonPhase::Upcoming) {
                long long waitMin = (d.openEpoch - now + 59) / 60;
                statusLine += "  ·  nyílik " + std::to_string(waitMin) + " perc múlva";
            } else {
                long long closedMin = (now - d.closeEpoch) / 60;
                statusLine += "  ·  " + std::to_string(closedMin) + " perce zárt";
            }
            DrawUIText(statusLine.c_str(), detailX, y, 14, pc, true);
            y += 22;

            Rectangle box = Rectangle{(float)detailX, (float)y, (float)detailWidth, 76};
            DrawRectangleRec(box, Color{10, 20, 36, 255});
            DrawRectangleLinesEx(box, 1.0f, Fade(accent, 0.4f));
            int bx = detailX + 10;
            int by = y + 6;
            DrawUIText(TextFormat("MEGNYÍLT: %s    ZÁRÁS: %s",
                                  FormatClock(d.openEpoch).c_str(), FormatClock(d.closeEpoch).c_str()),
                       bx, by, 12, Color{190, 205, 225, 255});
            by += 20;
            DrawUIText(TextFormat("ELTELT: %s    ZÁRÁSIG: %s",
                                  FormatDuration(elapsed).c_str(), FormatDuration(untilClose).c_str()),
                       bx, by, 12, gold, true);
            by += 21;
            float ratio = totalDur > 0 ? (float)elapsed / (float)totalDur : 0.0f;
            DrawBar(bx, by, detailWidth - 20, 12, ratio,
                    ph == DungeonPhase::Open ? Color{0, 200, 90, 255} :
                    (ph == DungeonPhase::Upcoming ? Color{255, 180, 40, 255} : Color{220, 70, 80, 255}),
                    Fade(accent, 0.5f));
            y += 86;

            DrawUIText(TextFormat("[ELLENFELEK]  (kapu rangja: %s)", d.rank.c_str()), detailX, y, 14, accent, true);
            y += 19;
            auto enemies = SplitEnemies(d.enemies);
            if (enemies.empty()) enemies.push_back("Nincs ellenfél");
            int maxLines = std::max(1, (492 - y) / 18);
            for (int i = 0; i < (int)enemies.size() && i < maxLines; i++) {
                if (i == maxLines - 1 && (int)enemies.size() > maxLines) {
                    DrawUIText(TextFormat("... és még %d ellenfél", (int)enemies.size() - i), detailX, y, 13, muted);
                    break;
                }
                std::string line = "• " + FitText(enemies[i], 13, detailWidth - 16.0f);
                DrawUIText(line.c_str(), detailX, y, 13, Color{220, 228, 240, 255});
                y += 18;
            }
        } else {
            DrawUIText("NINCS BETÖLTHETŐ DUNGEON ADAT (dungeons.tsv)", detailX, 200, 16,
                       Color{255, 120, 120, 255}, true);
        }

        DrawButton(DungeonEditActionRect(), "SZERKESZTÉS", accent);
        DrawButton(DungeonRestartRect(), "ÚJRAINDÍTÁS", accent);
        DrawButton(DungeonCloseNowRect(), "ZÁRÁS", accent);
        DrawUIText("[EGÉR / FEL-LE]: Tallózás   |   [E]: Szerkesztés   |   [R]: Újraindítás   |   [C]: Zárás",
                   (int)panel.x + 22, (int)(panel.y + panel.height) - 21, 12, Color{120, 140, 165, 255});
    }

    void DrawDungeonEditModal(const SystemState& state, Color accent) const {
        const Color gold = {255, 203, 0, 255};
        const Color textCol = {230, 236, 245, 255};
        const Color muted = {135, 155, 185, 255};

        Rectangle panel = DungeonEditPanelRect();
        DrawPanel(panel, accent);
        std::string title = "DUNGEON SZERKESZTÉSE";
        if (dungeonEditIndex >= 0 && dungeonEditIndex < (int)state.dungeons.size())
            title += " // " + state.dungeons[dungeonEditIndex].code;
        DrawUIText(title.c_str(), (int)panel.x + 24, (int)panel.y + 14, 20, accent, true);
        DrawLine((int)panel.x + 20, (int)panel.y + 44, (int)(panel.x + panel.width) - 20,
                 (int)panel.y + 44, Fade(accent, 0.4f));

        const char* labels[5] = {
            "NÉV",
            "RANG",
            "NYITÁS (perc: + már nyitva van, - még nyitva lesz)",
            "IDŐTARTAM (perc)",
            "ELLENFELEK (pontosvesszővel: Név (Rang) xSzám; ...)"
        };
        for (int i = 0; i < 5; i++) {
            Rectangle r = DungeonEditFieldRect(i);
            bool focused = dungeonEditFocus == i;
            DrawUIText(labels[i], 124, 134 + i * 54, 12, focused ? gold : accent, true);
            DrawRectangleRec(r, Color{6, 11, 20, 255});
            DrawRectangleLinesEx(r, focused ? 2.0f : 1.0f, focused ? gold : Fade(accent, 0.45f));

            std::string shown = dungeonEditFields[i];
            while (!shown.empty() && TextWidth(shown.c_str(), 14) > r.width - 22.0f) {
                size_t k = 1;
                while (k < shown.size() && ((unsigned char)shown[k] & 0xC0) == 0x80) k++;
                shown.erase(0, k);
            }
            if (shown.empty()) {
                if (focused) DrawUIText("Írd be az értéket...", (int)r.x + 10, (int)r.y + 8, 14, muted);
            } else {
                DrawUIText(shown.c_str(), (int)r.x + 10, (int)r.y + 8, 14, textCol);
            }
            if (focused && std::fmod((float)GetTime(), 1.0f) < 0.55f) {
                float tw = std::min(TextWidth(shown.c_str(), 14), r.width - 22.0f);
                DrawRectangle((int)(r.x + 10 + tw), (int)r.y + 6, 2, 18, gold);
            }
        }

        DrawButton(DungeonEditSaveRect(), "MENTÉS", accent);
        DrawButton(DungeonEditCancelRect(), "MÉGSE", accent);
        if (!dungeonEditMessage.empty()) {
            DrawUIText(dungeonEditMessage.c_str(), 124, 448, 12, Color{255, 110, 110, 255}, true);
        }
        DrawUIText("[Tab]: következő mező   |   [Enter]: mentés   |   [Esc]: mégse",
                   124, 470, 12, muted);
    }

    void DrawInventoryWindow(const SystemState& state, Color accent) {
        const Color gold = {255, 203, 0, 255};
        const Color muted = {135, 155, 185, 255};
        const Color green = {0, 228, 48, 255};

        Rectangle panel = DbPanelRect();
        DrawPanel(panel, accent);
        auto inv = InventoryIndices(state);
        int n = (int)inv.size();
        int totalCount = 0;
        for (int idx : inv) totalCount += state.items[idx].quantity;

        DrawUIText(TextFormat("INVENTORY (%d tárgy)", n), (int)panel.x + 22, (int)panel.y + 10,
                   22, accent, true);
        std::string goldStr = "EGYENLEG: " + FormatMoney(state.gold);
        float gw = TextWidth(goldStr.c_str(), 15, true);
        DrawUIText(goldStr.c_str(), (int)(panel.x + panel.width - 62.0f - gw), (int)panel.y + 16,
                   15, gold, true);
        DrawCloseButton(panel, accent);
        DrawLine((int)panel.x + 20, (int)panel.y + 48, (int)(panel.x + panel.width) - 20,
                 (int)panel.y + 48, Fade(accent, 0.4f));

        DrawUIText("HÁTIZSÁK", 48, 88, 14, accent, true);
        DrawUIText(TextFormat("%d db tárgy  |  Vásárlás és csere a PIAC fülön", totalCount),
                   130, 88, 12, muted);

        Rectangle list = DbListRect();
        DrawRectangleRec(list, Color{7, 13, 24, 255});
        DrawRectangleLinesEx(list, 1.0f, Fade(accent, 0.35f));

        BeginUIScissor((int)list.x + 1, (int)list.y + 1, (int)list.width - 14, (int)list.height - 2);
        for (int row = 0; row < MarketVisibleRows && inventoryScroll + row < n; row++) {
            int filteredIndex = inventoryScroll + row;
            const ItemEntry& it = state.items[inv[filteredIndex]];
            Rectangle rr = Rectangle{list.x, list.y + row * ListRowHeight, list.width, (float)ListRowHeight};
            bool selected = filteredIndex == selectedInventory;
            bool hovered = CheckCollisionPointRec(GetUIMouse(), rr);
            if (selected) DrawRectangleRec(rr, Color{28, 46, 72, 255});
            else if (hovered) DrawRectangleRec(rr, Color{18, 30, 48, 255});

            Color rc = RarityColor(it.rarity);
            bool equipped = IsEquippedItem(state, it.code);
            DrawUIText(it.code.c_str(), (int)list.x + 10, (int)rr.y + 7, 13,
                       equipped ? green : (selected ? gold : rc), true);
            std::string name = FitText(it.name, 13, list.width - 14.0f - 108.0f - 46.0f, selected);
            DrawUIText(name.c_str(), (int)list.x + 108, (int)rr.y + 7, 13,
                       selected ? Color{245, 248, 255, 255} : Color{185, 198, 218, 255});
            const char* qty = TextFormat("x%d", it.quantity);
            float qw = TextWidth(qty, 13, true);
            DrawUIText(qty, (int)(list.x + list.width - 20.0f - qw), (int)rr.y + 7, 13, gold, true);
        }
        EndScissorMode();
        DrawScrollbar(list, n, MarketVisibleRows, inventoryScroll);

        int detailX = 372;
        int detailWidth = (int)(panel.x + panel.width) - 28 - detailX;
        DrawLine(detailX - 12, (int)list.y, detailX - 12, (int)(list.y + list.height), Fade(accent, 0.3f));

        if (n > 0) {
            const ItemEntry& it = state.items[inv[std::max(0, std::min(selectedInventory, n - 1))]];
            Color rc = RarityColor(it.rarity);
            int y = (int)list.y + 1;
            DrawUIText(it.code.c_str(), detailX, y, 19, rc, true);
            if (IsEquippedItem(state, it.code)) {
                const char* tag = "FELSZERELVE";
                float tw = TextWidth(tag, 12, true);
                DrawUIText(tag, (int)(detailX + detailWidth - tw), y + 4, 12, green, true);
            }
            y += 25;
            y = DrawWrappedText(it.name, detailX, y, 19, detailWidth, 23, Color{245, 248, 255, 255});
            y += 5;
            DrawUIText(TextFormat("TÍPUS: %s   |   RITKASÁG: %s", it.type.c_str(), it.rarity.c_str()),
                       detailX, y, 14, Color{150, 180, 215, 255});
            y += 18;
            DrawUIText(TextFormat("MENNYISÉG: %d db   |   ÉRTÉK: %s", it.quantity, FormatMoney(it.price).c_str()),
                       detailX, y, 14, gold, true);
            y += 19;
            DrawLine(detailX, y, (int)(panel.x + panel.width) - 28, y, Fade(accent, 0.3f));
            y += 9;
            DrawUIText("[LEÍRÁS]", detailX, y, 14, accent, true);
            y += 19;
            y = DrawWrappedText(it.description, detailX, y, 15, detailWidth, 20, Color{220, 225, 235, 255});
            y += 8;
            DrawUIText("[HATÁS]", detailX, y, 14, accent, true);
            y += 19;
            DrawWrappedText(it.effect, detailX, y, 15, detailWidth, 20, Color{220, 225, 235, 255});
        } else {
            DrawUIText("A HÁTIZSÁK ÜRES – VÁSÁROLJ A PIACON!", detailX, 200, 16,
                       Color{255, 120, 120, 255}, true);
        }

        const char* actionLabel = "NEM FELSZERELHETŐ";
        Color actionColor = Color{110, 125, 145, 255};
        if (n > 0) {
            const ItemEntry& sit = state.items[inv[std::max(0, std::min(selectedInventory, n - 1))]];
            if (EquipSlotIndex(sit.type) >= 0) {
                bool eq = IsEquippedItem(state, sit.code);
                actionLabel = eq ? "LEVESZ" : "FELSZERELÉS";
                actionColor = eq ? green : accent;
            }
        }
        DrawButton(InventoryActionRect(), actionLabel, actionColor);
        DrawButton(InventoryPetsRect(), "PET / BOT", accent);
        DrawUIText("[EGÉR / FEL-LE]: Tallózás  |  [E]: Fel/levesz  |  [P]: Pet / Bot  |  [H]: Árnyéksereg",
                   (int)panel.x + 22, (int)(panel.y + panel.height) - 21, 12, Color{120, 140, 165, 255});
    }

    void DrawMarketWindow(const SystemState& state, Color accent) {
        const Color gold = {255, 203, 0, 255};
        const Color muted = {135, 155, 185, 255};
        const Color good = {0, 228, 48, 255};
        const Color bad = {255, 110, 110, 255};

        Rectangle panel = DbPanelRect();
        DrawPanel(panel, accent);
        auto inv = InventoryIndices(state);
        EnsureMarketFilter(state);
        int invN = (int)inv.size();
        int marketN = (int)marketFiltered.size();

        DrawUIText("PIAC / CSERE", (int)panel.x + 22, (int)panel.y + 10, 22, accent, true);
        std::string goldStr = "EGYENLEG: " + FormatMoney(state.gold);
        float gw = TextWidth(goldStr.c_str(), 15, true);
        DrawUIText(goldStr.c_str(), (int)(panel.x + panel.width - 62.0f - gw), (int)panel.y + 16,
                   15, gold, true);
        DrawCloseButton(panel, accent);
        DrawLine((int)panel.x + 20, (int)panel.y + 48, (int)(panel.x + panel.width) - 20,
                 (int)panel.y + 48, Fade(accent, 0.4f));

        DrawUIText("SZŰRŐ:", 206, 42, 12, accent, true);
        Rectangle msr = MarketSearchRect();
        DrawRectangleRec(msr, Color{6, 11, 20, 255});
        DrawRectangleLinesEx(msr, 1.0f, marketSearchFocused ? gold : Fade(accent, 0.45f));
        BeginUIScissor((int)msr.x + 2, (int)msr.y + 2, (int)msr.width - 4, (int)msr.height - 4);
        DrawUIText(marketSearch.empty() ? "Név, típus, ritkaság..." : marketSearch.c_str(),
                   (int)msr.x + 7, (int)msr.y + 5, 13,
                   marketSearch.empty() ? Color{100, 115, 135, 255} : Color{230, 236, 245, 255});
        if (marketSearchFocused && std::fmod((float)GetTime(), 1.0f) < 0.55f) {
            float tw = TextWidth(marketSearch.c_str(), 13);
            DrawRectangle((int)(msr.x + 7 + std::min(tw, msr.width - 18.0f)), (int)msr.y + 4, 2, 17, gold);
        }
        EndScissorMode();

        DrawUIText("HÁTIZSÁK (INVENTORY)", 42, 84, 14, marketSide == 0 ? gold : accent, true);
        DrawUIText(TextFormat("PIACI KÍNÁLAT (%d)", marketN), 408, 84, 14, marketSide == 1 ? gold : accent, true);

        Rectangle left = MarketLeftListRect();
        Rectangle right = MarketRightListRect();
        DrawRectangleRec(left, Color{7, 13, 24, 255});
        DrawRectangleLinesEx(left, 1.0f, marketSide == 0 ? gold : Fade(accent, 0.35f));
        DrawRectangleRec(right, Color{7, 13, 24, 255});
        DrawRectangleLinesEx(right, 1.0f, marketSide == 1 ? gold : Fade(accent, 0.35f));

        BeginUIScissor((int)left.x + 1, (int)left.y + 1, (int)left.width - 14, (int)left.height - 2);
        for (int row = 0; row < MarketVisibleRows && inventoryScroll + row < invN; row++) {
            int filteredIndex = inventoryScroll + row;
            const ItemEntry& it = state.items[inv[filteredIndex]];
            Rectangle rr = Rectangle{left.x, left.y + row * MarketRowHeight, left.width, (float)MarketRowHeight};
            bool selected = filteredIndex == selectedInventory;
            bool hovered = CheckCollisionPointRec(GetUIMouse(), rr);
            if (selected) DrawRectangleRec(rr, Color{28, 46, 72, 255});
            else if (hovered) DrawRectangleRec(rr, Color{18, 30, 48, 255});

            const char* qty = TextFormat("x%d", it.quantity);
            float qw = TextWidth(qty, 12, true);
            std::string name = FitText(it.name, 13, left.width - 14.0f - 20.0f - qw - 12.0f, selected);
            Color nameCol = selected ? Color{245, 248, 255, 255} : RarityColor(it.rarity);
            DrawUIText(name.c_str(), (int)left.x + 8, (int)rr.y + 6, 13, nameCol);
            DrawUIText(qty, (int)(left.x + left.width - 20.0f - qw), (int)rr.y + 6, 12, gold, true);
        }
        EndScissorMode();
        DrawScrollbar(left, invN, MarketVisibleRows, inventoryScroll);

        BeginUIScissor((int)right.x + 1, (int)right.y + 1, (int)right.width - 14, (int)right.height - 2);
        for (int row = 0; row < MarketVisibleRows && marketScroll + row < marketN; row++) {
            int pos = marketScroll + row;
            int index = marketFiltered[pos];
            const ItemEntry& it = state.items[index];
            Rectangle rr = Rectangle{right.x, right.y + row * MarketRowHeight, right.width, (float)MarketRowHeight};
            bool selected = pos == selectedMarket;
            bool hovered = CheckCollisionPointRec(GetUIMouse(), rr);
            if (selected) DrawRectangleRec(rr, Color{28, 46, 72, 255});
            else if (hovered) DrawRectangleRec(rr, Color{18, 30, 48, 255});

            std::string price = FormatMoney(it.price);
            float pw = TextWidth(price.c_str(), 12, true);
            std::string name = FitText(it.name, 13, right.width - 14.0f - 20.0f - pw - 12.0f, selected);
            Color nameCol = selected ? Color{245, 248, 255, 255} : RarityColor(it.rarity);
            DrawUIText(name.c_str(), (int)right.x + 8, (int)rr.y + 6, 13, nameCol);
            DrawUIText(price.c_str(), (int)(right.x + right.width - 20.0f - pw), (int)rr.y + 6, 12, gold, true);
        }
        EndScissorMode();
        if (marketN == 0) {
            DrawUIText("Nincs találat a szűrésre.", (int)right.x + 10, (int)right.y + 10, 12, muted);
        }
        DrawScrollbar(right, marketN, MarketVisibleRows, marketScroll);

        if (!marketMessage.empty()) {
            DrawUIText(marketMessage.c_str(), 42, 474, 13, marketMessageGood ? good : bad, true);
        } else {
            DrawUIText("Jelölj ki egy tárgyat a hátizsákból (bal) és a piacról (jobb), majd használd a gombokat.",
                       42, 474, 12, muted);
        }

        DrawButton(MarketSellRect(), "ELADÁS", accent);
        DrawButton(MarketTradeRect(), "CSERE", accent);
        DrawButton(MarketBuyRect(), "VÉTEL", accent);
        DrawButton(MarketOnlineRect(), "ONLINE PIAC", accent, activeWindow == Window::Online);

        DrawUIText("[TAB]: Lista | [FEL-LE]: Választás | [/]: Szűrő | [V]: Vétel | [E]: Eladás | [C]: Csere | [O]: Online piac",
                   (int)panel.x + 22, (int)(panel.y + panel.height) - 21, 12, Color{120, 140, 165, 255});
    }

    void DrawOnlineWindow(const SystemState& state, Color accent) {
        const Color gold = {255, 203, 0, 255};
        const Color muted = {135, 155, 185, 255};
        const Color green = {0, 228, 48, 255};
        const Color red = {255, 110, 110, 255};

        Rectangle panel = DbPanelRect();
        DrawPanel(panel, accent);
        DrawUIText("ONLINE PIAC / CSERE", (int)panel.x + 22, (int)panel.y + 10, 22, accent, true);
        if (state.embeddedServerRunning) {
            std::string es = "BEÉPÍTETT SZERVER: " + std::to_string(state.embeddedServerPort);
            float ew = TextWidth(es.c_str(), 12, true);
            DrawUIText(es.c_str(), (int)(panel.x + panel.width - 58.0f - ew), (int)panel.y + 17, 12, green, true);
        }
        DrawCloseButton(panel, accent);
        DrawLine((int)panel.x + 20, (int)panel.y + 48, (int)(panel.x + panel.width) - 20,
                 (int)panel.y + 48, Fade(accent, 0.4f));

        DrawUIText("SZERVER:", 42, 86, 13, accent, true);
        Rectangle ur = OnlineUrlRect();
        DrawRectangleRec(ur, Color{6, 11, 20, 255});
        DrawRectangleLinesEx(ur, 1.0f, onlineUrlFocused ? gold : Fade(accent, 0.45f));
        BeginUIScissor((int)ur.x + 2, (int)ur.y + 2, (int)ur.width - 4, (int)ur.height - 4);
        std::string urlShown = onlineServer;
        while (!urlShown.empty() && TextWidth(urlShown.c_str(), 13) > ur.width - 20.0f) {
            size_t k = 1;
            while (k < urlShown.size() && ((unsigned char)urlShown[k] & 0xC0) == 0x80) k++;
            urlShown.erase(0, k);
        }
        DrawUIText(urlShown.empty() ? "http://127.0.0.1:8080" : urlShown.c_str(),
                   (int)ur.x + 8, (int)ur.y + 7, 13,
                   urlShown.empty() ? Color{100, 115, 135, 255} : Color{230, 236, 245, 255});
        if (onlineUrlFocused && std::fmod((float)GetTime(), 1.0f) < 0.55f) {
            float tw = std::min(TextWidth(urlShown.c_str(), 13), ur.width - 20.0f);
            DrawRectangle((int)(ur.x + 8 + tw), (int)ur.y + 5, 2, 18, gold);
        }
        EndScissorMode();
        DrawButton(OnlineConnectRect(), "KAPCSOLÓDÁS", accent);
        DrawButton(OnlineRefreshRect(), "FRISSÍTÉS", accent);

        DrawUIText(("ÁLLAPOT: " + onlineStatusText).c_str(), 42, 113, 12,
                   onlineConnected ? green : muted, true);

        // 1) Hátizsák lista
        DrawUIText("1) MIT ADSZ? (hátizsák)", 42, 130, 13, onlineFocus == 0 ? gold : accent, true);
        DrawUIText("2) MIT KÉRSZ? (katalógus)", 408, 130, 13, onlineFocus == 1 ? gold : accent, true);

        auto inv = InventoryIndices(state);
        int invN = (int)inv.size();
        int wantN = (int)state.items.size();

        Rectangle left = OnlineInvListRect();
        DrawRectangleRec(left, Color{7, 13, 24, 255});
        DrawRectangleLinesEx(left, 1.0f, onlineFocus == 0 ? gold : Fade(accent, 0.35f));
        BeginUIScissor((int)left.x + 1, (int)left.y + 1, (int)left.width - 14, (int)left.height - 2);
        for (int row = 0; row < OnlineTopVisibleRows && onlineScrollInv + row < invN; row++) {
            int fi = onlineScrollInv + row;
            const ItemEntry& it = state.items[inv[fi]];
            Rectangle rr = Rectangle{left.x, left.y + row * OnlineTopRowHeight, left.width, (float)OnlineTopRowHeight};
            bool selected = fi == onlineSelectedInv;
            bool hovered = CheckCollisionPointRec(GetUIMouse(), rr);
            if (selected) DrawRectangleRec(rr, Color{28, 46, 72, 255});
            else if (hovered) DrawRectangleRec(rr, Color{18, 30, 48, 255});
            const char* qty = TextFormat("x%d", it.quantity);
            float qw = TextWidth(qty, 11, true);
            std::string name = FitText(it.name, 12, left.width - 14.0f - 18.0f - qw - 10.0f, selected);
            Color nc = selected ? Color{245, 248, 255, 255} : RarityColor(it.rarity);
            DrawUIText(name.c_str(), (int)left.x + 8, (int)rr.y + 5, 12, nc);
            DrawUIText(qty, (int)(left.x + left.width - 18.0f - qw), (int)rr.y + 5, 11, gold, true);
        }
        EndScissorMode();
        if (invN == 0) DrawUIText("A hátizsák üres.", (int)left.x + 10, (int)left.y + 10, 12, muted);
        DrawScrollbar(left, invN, OnlineTopVisibleRows, onlineScrollInv);

        Rectangle right = OnlineWantListRect();
        DrawRectangleRec(right, Color{7, 13, 24, 255});
        DrawRectangleLinesEx(right, 1.0f, onlineFocus == 1 ? gold : Fade(accent, 0.35f));
        BeginUIScissor((int)right.x + 1, (int)right.y + 1, (int)right.width - 14, (int)right.height - 2);
        for (int row = 0; row < OnlineTopVisibleRows && onlineScrollWant + row < wantN; row++) {
            int idx = onlineScrollWant + row;
            const ItemEntry& it = state.items[idx];
            Rectangle rr = Rectangle{right.x, right.y + row * OnlineTopRowHeight, right.width, (float)OnlineTopRowHeight};
            bool selected = idx == onlineSelectedWant;
            bool hovered = CheckCollisionPointRec(GetUIMouse(), rr);
            if (selected) DrawRectangleRec(rr, Color{28, 46, 72, 255});
            else if (hovered) DrawRectangleRec(rr, Color{18, 30, 48, 255});
            std::string price = FormatMoney(it.price);
            float pw = TextWidth(price.c_str(), 11, true);
            std::string name = FitText(it.name, 12, right.width - 14.0f - 18.0f - pw - 10.0f, selected);
            Color nc = selected ? Color{245, 248, 255, 255} : RarityColor(it.rarity);
            DrawUIText(name.c_str(), (int)right.x + 8, (int)rr.y + 5, 12, nc);
            DrawUIText(price.c_str(), (int)(right.x + right.width - 18.0f - pw), (int)rr.y + 5, 11, gold, true);
        }
        EndScissorMode();
        DrawScrollbar(right, wantN, OnlineTopVisibleRows, onlineScrollWant);

        DrawButton(OnlineOfferRect(), "AJÁNLAT FELADÁSA", accent);
        std::string summary = "AJÁNLAT: ";
        if (invN > 0 && wantN > 0) {
            int haveIdx = inv[std::max(0, std::min(onlineSelectedInv, invN - 1))];
            int wantIdx = std::max(0, std::min(onlineSelectedWant, wantN - 1));
            summary += state.items[haveIdx].name + " x1  ->  " + state.items[wantIdx].name + " x1";
        } else {
            summary += "nincs kiválasztva";
        }
        DrawUIText(FitText(summary, 12, 716.0f, false).c_str(), 242, 331, 12, muted);

        DrawUIText(TextFormat("3) AKTÍV AJÁNLATOK (%d)", (int)onlineListings.size()), 42, 362, 13, accent, true);
        DrawUIText("ENTER: elfogadás / ajánlat  |  DEL: saját ajánlat törlése", 470, 364, 11, muted);

        Rectangle lr = OnlineListingsRect();
        DrawRectangleRec(lr, Color{7, 13, 24, 255});
        DrawRectangleLinesEx(lr, 1.0f, onlineFocus == 2 ? gold : Fade(accent, 0.35f));
        int listN = (int)onlineListings.size();
        std::string currentUser = loginUser.empty() ? std::string("jatekos") : loginUser;
        BeginUIScissor((int)lr.x + 1, (int)lr.y + 1, (int)lr.width - 14, (int)lr.height - 2);
        for (int row = 0; row < OnlineListingVisibleRows && onlineScrollListing + row < listN; row++) {
            int idx = onlineScrollListing + row;
            const TradeListing& tl = onlineListings[idx];
            Rectangle rr = Rectangle{lr.x, lr.y + row * OnlineListingRowHeight, lr.width, (float)OnlineListingRowHeight};
            bool selected = idx == onlineSelectedListing;
            bool hovered = CheckCollisionPointRec(GetUIMouse(), rr);
            if (selected) DrawRectangleRec(rr, Color{28, 46, 72, 255});
            else if (hovered) DrawRectangleRec(rr, Color{18, 30, 48, 255});
            bool own = tl.seller == currentUser;
            std::string line1 = "#" + std::to_string(tl.id) + "  [" + tl.seller + "]  " + tl.haveName +
                                " x" + std::to_string(tl.haveQty) + "  ->  " + tl.wantName +
                                " x" + std::to_string(tl.wantQty);
            line1 = FitText(line1, 13, lr.width - 14.0f - 20.0f, selected || own);
            DrawUIText(line1.c_str(), (int)lr.x + 10, (int)rr.y + 4, 13,
                       own ? gold : (selected ? Color{245, 248, 255, 255} : Color{190, 205, 225, 255}), own);
            std::string line2 = own ? "SAJÁT AJÁNLAT · ÁLLAPOT: AKTÍV" : "ÁLLAPOT: AKTÍV";
            if (!tl.createdAt.empty()) line2 += " · " + tl.createdAt;
            DrawUIText(line2.c_str(), (int)lr.x + 10, (int)rr.y + 19, 11, green, false);
        }
        EndScissorMode();
        if (listN == 0) {
            DrawUIText(onlineConnected ? "Nincs aktív ajánlat. Adj fel egyet, vagy frissíts!"
                                       : "Nincs kapcsolat. Nyomd meg a KAPCSOLÓDÁST a szerver URL-lel!",
                       (int)lr.x + 12, (int)lr.y + 36, 12, muted);
        }
        DrawScrollbar(lr, listN, OnlineListingVisibleRows, onlineScrollListing);

        if (!onlineMessage.empty()) {
            DrawUIText(FitText(onlineMessage, 12, 716.0f, true).c_str(), 42, 481, 12,
                       onlineMessageGood ? green : red, true);
        } else {
            DrawUIText("Válassz tárgyat a hátizsákból és a katalógusból, majd adj fel ajánlatot, vagy fogadj el egyet.",
                       42, 481, 12, muted);
        }

        DrawButton(OnlineAcceptRect(), "ELFOGADÁS", accent);
        DrawButton(OnlineCancelRect(), "TÖRLÉS", accent);
        DrawUIText("[TAB]: Panel  |  [FEL-LE]: Választás  |  [ENTER]: Ajánlat / Elfogadás  |  [DEL]: Törlés  |  [F5]: Frissítés",
                   (int)panel.x + 22, (int)(panel.y + panel.height) - 21, 12, Color{120, 140, 165, 255});
    }

    void DrawLobbyWindow(const SystemState& state, Color accent) {
        const Color gold = {255, 203, 0, 255};
        const Color muted = {135, 155, 185, 255};
        const Color green = {0, 228, 48, 255};
        const Color red = {255, 110, 110, 255};

        Rectangle panel = DbPanelRect();
        DrawPanel(panel, accent);
        DrawUIText("LOBBI / KLÁN", (int)panel.x + 22, (int)panel.y + 10, 22, accent, true);
        if (state.embeddedServerRunning) {
            std::string es = "BEÉPÍTETT SZERVER: " + std::to_string(state.embeddedServerPort);
            float ew = TextWidth(es.c_str(), 12, true);
            DrawUIText(es.c_str(), (int)(panel.x + panel.width - 58.0f - ew), (int)panel.y + 17, 12, green, true);
        }
        DrawCloseButton(panel, accent);
        DrawLine((int)panel.x + 20, (int)panel.y + 48, (int)(panel.x + panel.width) - 20,
                 (int)panel.y + 48, Fade(accent, 0.4f));

        DrawUIText("KLÁN NÉV:", 42, 86, 13, accent, true);
        Rectangle nr = LobbyNameRect();
        DrawRectangleRec(nr, Color{6, 11, 20, 255});
        DrawRectangleLinesEx(nr, 1.0f, lobbyNameFocused ? gold : Fade(accent, 0.45f));
        BeginUIScissor((int)nr.x + 2, (int)nr.y + 2, (int)nr.width - 4, (int)nr.height - 4);
        std::string nameShown = lobbyNameInput;
        while (!nameShown.empty() && TextWidth(nameShown.c_str(), 13) > nr.width - 20.0f) {
            size_t k = 1;
            while (k < nameShown.size() && ((unsigned char)nameShown[k] & 0xC0) == 0x80) k++;
            nameShown.erase(0, k);
        }
        DrawUIText(nameShown.empty() ? "pl. Árnyék Sereg" : nameShown.c_str(),
                   (int)nr.x + 8, (int)nr.y + 7, 13,
                   nameShown.empty() ? Color{100, 115, 135, 255} : Color{230, 236, 245, 255});
        if (lobbyNameFocused && std::fmod((float)GetTime(), 1.0f) < 0.55f) {
            float tw = std::min(TextWidth(nameShown.c_str(), 13), nr.width - 20.0f);
            DrawRectangle((int)(nr.x + 8 + tw), (int)nr.y + 5, 2, 18, gold);
        }
        EndScissorMode();
        DrawButton(LobbyCreateRect(), "LÉTREHOZÁS", accent);
        DrawButton(LobbyConnectRect(), "KAPCSOLÓDÁS", accent);
        DrawButton(LobbyRefreshRect(), "FRISSÍTÉS", accent);

        DrawUIText(("ÁLLAPOT: " + lobbyStatusText).c_str(), 42, 113, 12,
                   lobbyConnected ? green : muted, true);

        std::string user = loginUser.empty() ? std::string("jatekos") : loginUser;
        int lobN = (int)lobbies.size();

        // Bal oldali lobbi lista
        DrawUIText(TextFormat("LOBBIK / KLÁNOK (%d)", lobN), 42, 130, 13,
                   lobbyFocus == 0 ? gold : accent, true);
        Rectangle lr = LobbyListRect();
        DrawRectangleRec(lr, Color{7, 13, 24, 255});
        DrawRectangleLinesEx(lr, 1.0f, lobbyFocus == 0 ? gold : Fade(accent, 0.35f));
        BeginUIScissor((int)lr.x + 1, (int)lr.y + 1, (int)lr.width - 14, (int)lr.height - 2);
        for (int row = 0; row < LobbyListVisibleRows && lobbyScroll + row < lobN; row++) {
            int idx = lobbyScroll + row;
            const LobbyInfo& lob = lobbies[idx];
            Rectangle rr = Rectangle{lr.x, lr.y + row * LobbyListRowHeight, lr.width, (float)LobbyListRowHeight};
            bool selected = idx == selectedLobby;
            bool hovered = CheckCollisionPointRec(GetUIMouse(), rr);
            if (selected) DrawRectangleRec(rr, Color{28, 46, 72, 255});
            else if (hovered) DrawRectangleRec(rr, Color{18, 30, 48, 255});
            bool mine = std::find(lob.members.begin(), lob.members.end(), user) != lob.members.end();
            std::string title = "#" + std::to_string(lob.id) + "  " + lob.name + (mine ? "  [TAG]" : "");
            title = FitText(title, 13, lr.width - 14.0f - 58.0f, selected || mine);
            DrawUIText(title.c_str(), (int)lr.x + 10, (int)rr.y + 4, 13,
                       mine ? green : (selected ? gold : Color{230, 236, 245, 255}), selected || mine);
            std::string cnt = std::to_string(lob.members.size()) + " fő";
            float cw = TextWidth(cnt.c_str(), 11, true);
            DrawUIText(cnt.c_str(), (int)(lr.x + lr.width - 18.0f - cw), (int)rr.y + 5, 11, gold, true);
            std::string sub = "Vezér: " + lob.leader;
            DrawUIText(FitText(sub, 11, lr.width - 14.0f - 20.0f).c_str(), (int)lr.x + 10, (int)rr.y + 19, 11, muted);
        }
        EndScissorMode();
        if (lobN == 0) {
            DrawUIText(lobbyConnected ? "Még nincs lobbi / klán. Hozz létre egyet!"
                                      : "Nincs kapcsolat. Kattints a KAPCSOLÓDÁS gombra!",
                       (int)lr.x + 10, (int)lr.y + 10, 12, muted);
        }
        DrawScrollbar(lr, lobN, LobbyListVisibleRows, lobbyScroll);

        // Bal alsó: játékos kiválasztása meghíváshoz
        DrawUIText("JÁTÉKOS MEGHÍVÁSA", 42, 347, 13,
                   lobbyFocus == 1 ? gold : accent, true);
        Rectangle pr = LobbyPlayerListRect();
        DrawRectangleRec(pr, Color{7, 13, 24, 255});
        DrawRectangleLinesEx(pr, 1.0f, lobbyFocus == 1 ? gold : Fade(accent, 0.35f));
        int plN = (int)state.players.size();
        BeginUIScissor((int)pr.x + 1, (int)pr.y + 1, (int)pr.width - 14, (int)pr.height - 2);
        for (int row = 0; row < LobbyPlayerVisibleRows && lobbyPlayerScroll + row < plN; row++) {
            int idx = lobbyPlayerScroll + row;
            const PlayerEntry& p = state.players[idx];
            Rectangle rr = Rectangle{pr.x, pr.y + row * LobbyPlayerRowHeight, pr.width, (float)LobbyPlayerRowHeight};
            bool selected = idx == selectedLobbyPlayer;
            bool hovered = CheckCollisionPointRec(GetUIMouse(), rr);
            if (selected) DrawRectangleRec(rr, Color{28, 46, 72, 255});
            else if (hovered) DrawRectangleRec(rr, Color{18, 30, 48, 255});
            float cw = TextWidth(p.category.c_str(), 10, true);
            std::string pname = FitText(p.name, 12, pr.width - 14.0f - 20.0f - cw - 8.0f, selected);
            DrawUIText(pname.c_str(), (int)pr.x + 8, (int)rr.y + 6, 12,
                       selected ? Color{245, 248, 255, 255} : Color{195, 208, 228, 255});
            DrawUIText(p.category.c_str(), (int)(pr.x + pr.width - 18.0f - cw), (int)rr.y + 6, 10,
                       PlayerCategoryColor(p.category), true);
        }
        EndScissorMode();
        DrawScrollbar(pr, plN, LobbyPlayerVisibleRows, lobbyPlayerScroll);
        DrawButton(LobbyInviteButtonRect(), "MEGHÍVÁS", accent);
        if (plN > 0) {
            int idx = std::max(0, std::min(selectedLobbyPlayer, plN - 1));
            DrawUIText(FitText("Cél: " + state.players[idx].name, 12, 190.0f).c_str(),
                       192, 482, 12, muted);
        }

        // Jobb felső: kiválasztott lobbi adatai
        DrawUIText("KIVÁLASZTOTT LOBBI / KLÁN", 408, 130, 13, accent, true);
        Rectangle info = LobbyInfoRect();
        DrawRectangleRec(info, Color{10, 20, 36, 255});
        DrawRectangleLinesEx(info, 1.0f, Fade(accent, 0.4f));
        if (lobN > 0) {
            int idx = std::max(0, std::min(selectedLobby, lobN - 1));
            const LobbyInfo& lob = lobbies[idx];
            DrawUIText(FitText(lob.name, 16, info.width - 20.0f, true).c_str(),
                       (int)info.x + 10, (int)info.y + 7, 16, gold, true);
            DrawUIText(TextFormat("Vezér: %s   |   Tagok: %d", lob.leader.c_str(), (int)lob.members.size()),
                       (int)info.x + 10, (int)info.y + 29, 12, muted);
            std::string membersText = "Tagok: ";
            for (size_t i = 0; i < lob.members.size(); i++) {
                if (i > 0) membersText += ", ";
                membersText += lob.members[i];
                if (lob.members[i] == lob.leader) membersText += " (vezér)";
            }
            DrawWrappedText(membersText, (int)info.x + 10, (int)info.y + 48, 12,
                            (int)info.width - 20, 16, Color{215, 225, 240, 255});
        } else {
            DrawUIText("Nincs kiválasztott lobbi / klán.", (int)info.x + 10, (int)info.y + 12, 12, muted);
        }

        // Jobb alsó: beérkező meghívások
        int invN = (int)lobbyInvites.size();
        DrawUIText(TextFormat("BEÉRKEZŐ MEGHÍVÁSAIM (%d)", invN), 408, 287, 13,
                   lobbyFocus == 2 ? gold : accent, true);
        Rectangle ir = LobbyInviteListRect();
        DrawRectangleRec(ir, Color{7, 13, 24, 255});
        DrawRectangleLinesEx(ir, 1.0f, lobbyFocus == 2 ? gold : Fade(accent, 0.35f));
        BeginUIScissor((int)ir.x + 1, (int)ir.y + 1, (int)ir.width - 14, (int)ir.height - 2);
        for (int row = 0; row < LobbyInviteVisibleRows && lobbyInviteScroll + row < invN; row++) {
            int idx = lobbyInviteScroll + row;
            const LobbyInvite& inv = lobbyInvites[idx];
            Rectangle rr = Rectangle{ir.x, ir.y + row * LobbyInviteRowHeight, ir.width, (float)LobbyInviteRowHeight};
            bool selected = idx == selectedLobbyInvite;
            bool hovered = CheckCollisionPointRec(GetUIMouse(), rr);
            if (selected) DrawRectangleRec(rr, Color{28, 46, 72, 255});
            else if (hovered) DrawRectangleRec(rr, Color{18, 30, 48, 255});
            std::string l1 = "#" + std::to_string(inv.id) + "  " + inv.lobbyName;
            DrawUIText(FitText(l1, 13, ir.width - 14.0f - 20.0f, selected).c_str(),
                       (int)ir.x + 10, (int)rr.y + 4, 13,
                       selected ? gold : Color{235, 240, 250, 255}, selected);
            std::string l2 = "Meghívó: " + inv.from;
            if (!inv.createdAt.empty()) l2 += " · " + inv.createdAt;
            DrawUIText(FitText(l2, 11, ir.width - 14.0f - 20.0f).c_str(),
                       (int)ir.x + 10, (int)rr.y + 19, 11, muted);
        }
        EndScissorMode();
        if (invN == 0) DrawUIText("Nincs beérkező meghívásod.", (int)ir.x + 10, (int)ir.y + 10, 12, muted);
        DrawScrollbar(ir, invN, LobbyInviteVisibleRows, lobbyInviteScroll);

        DrawButton(LobbyAcceptRect(), "ELFOGADÁS", accent);
        DrawButton(LobbyDeclineRect(), "ELUTASÍTÁS", accent);
        bool selectedMine = false;
        const char* leaveLabel = "KILÉPÉS";
        if (lobN > 0) {
            int idx = std::max(0, std::min(selectedLobby, lobN - 1));
            const LobbyInfo& lob = lobbies[idx];
            selectedMine = std::find(lob.members.begin(), lob.members.end(), user) != lob.members.end();
            if (lob.leader == user) leaveLabel = "TÖRLÉS";
        }
        DrawButton(LobbyLeaveRect(), leaveLabel, selectedMine ? Color{255, 120, 120, 255} : Color{110, 125, 145, 255});

        DrawWrappedText("A vezér törléssel az egész klánt megszünteti. A meghívott játékos a saját fiókjával tudja elfogadni.",
                        408, 450, 11, 350, 14, muted);
        if (!lobbyMessage.empty()) {
            DrawUIText(FitText(lobbyMessage, 12, 716.0f, true).c_str(), 42, 520, 12,
                       lobbyMessageGood ? green : red, true);
        } else {
            DrawUIText("Hozz létre klánt, hívj meg játékost, vagy fogadj el egy beérkező meghívásodat.",
                       42, 520, 12, muted);
        }
        DrawUIText("[TAB]: Panel  |  [FEL-LE]: Választás  |  [ENTER]: Meghívás / Elfogadás  |  [DEL]: Elutasítás  |  [F5]: Frissítés",
                   (int)panel.x + 22, (int)(panel.y + panel.height) - 21, 12, Color{120, 140, 165, 255});
    }

    void DrawPetsWindow(const SystemState& state, Color accent) {
        const Color gold = {255, 203, 0, 255};
        const Color muted = {135, 155, 185, 255};
        const Color green = {0, 228, 48, 255};
        const Color red = {255, 110, 110, 255};

        Rectangle panel = DbPanelRect();
        DrawPanel(panel, accent);
        DrawUIText(TextFormat("PET / BOT / FARM (%d / 12)", (int)state.pets.size()),
                   (int)panel.x + 22, (int)panel.y + 10, 22, accent, true);
        DrawCloseButton(panel, accent);
        DrawLine((int)panel.x + 20, (int)panel.y + 48, (int)(panel.x + panel.width) - 20,
                 (int)panel.y + 48, Fade(accent, 0.4f));

        // Új pet / bot létrehozása
        DrawUIText("TÍPUS:", 42, 86, 13, accent, true);
        for (int i = 0; i < 4; i++) {
            const char* tname = PetTypeName(i);
            DrawButton(PetTypeRect(i), tname, PetTypeColor(tname), petNewType == i);
        }
        DrawUIText("NÉV:", 438, 86, 13, accent, true);
        Rectangle nr = PetNameRect();
        DrawRectangleRec(nr, Color{6, 11, 20, 255});
        DrawRectangleLinesEx(nr, 1.0f, petNameFocused ? gold : Fade(accent, 0.45f));
        BeginUIScissor((int)nr.x + 2, (int)nr.y + 2, (int)nr.width - 4, (int)nr.height - 4);
        std::string nameShown = petNameInput;
        while (!nameShown.empty() && TextWidth(nameShown.c_str(), 13) > nr.width - 20.0f) {
            size_t k = 1;
            while (k < nameShown.size() && ((unsigned char)nameShown[k] & 0xC0) == 0x80) k++;
            nameShown.erase(0, k);
        }
        DrawUIText(nameShown.empty() ? "pl. Farm Bot 02" : nameShown.c_str(),
                   (int)nr.x + 8, (int)nr.y + 7, 13,
                   nameShown.empty() ? Color{100, 115, 135, 255} : Color{230, 236, 245, 255});
        if (petNameFocused && std::fmod((float)GetTime(), 1.0f) < 0.55f) {
            float tw = std::min(TextWidth(nameShown.c_str(), 13), nr.width - 20.0f);
            DrawRectangle((int)(nr.x + 8 + tw), (int)nr.y + 5, 2, 18, gold);
        }
        EndScissorMode();
        DrawButton(PetCreateRect(), "LÉTREHOZÁS", accent);

        int petN = (int)state.pets.size();
        long long now = (long long)std::time(nullptr);

        // Bal oldali pet / bot lista
        DrawUIText(TextFormat("PET / BOT LISTA (%d)", petN), 42, 130, 13,
                   petFocus == 0 ? gold : accent, true);
        Rectangle lr = PetListRect();
        DrawRectangleRec(lr, Color{7, 13, 24, 255});
        DrawRectangleLinesEx(lr, 1.0f, petFocus == 0 ? gold : Fade(accent, 0.35f));
        BeginUIScissor((int)lr.x + 1, (int)lr.y + 1, (int)lr.width - 14, (int)lr.height - 2);
        for (int row = 0; row < PetListVisibleRows && petScroll + row < petN; row++) {
            int idx = petScroll + row;
            const PetBot& pb = state.pets[idx];
            Rectangle rr = Rectangle{lr.x, lr.y + row * PetListRowHeight, lr.width, (float)PetListRowHeight};
            bool selected = idx == selectedPet;
            bool hovered = CheckCollisionPointRec(GetUIMouse(), rr);
            if (selected) DrawRectangleRec(rr, Color{28, 46, 72, 255});
            else if (hovered) DrawRectangleRec(rr, Color{18, 30, 48, 255});

            Color tc = PetTypeColor(pb.type);
            const char* status = "TÉTLEN";
            Color sc = muted;
            if (pb.taskId >= 0) {
                if (now >= pb.taskEnds) { status = "KÉSZ"; sc = green; }
                else { status = "DOLGOZIK"; sc = gold; }
            }
            float sw = TextWidth(status, 11, true);
            std::string nm = FitText(pb.name, 13, lr.width - 14.0f - 20.0f - sw - 8.0f, selected);
            DrawUIText(nm.c_str(), (int)lr.x + 10, (int)rr.y + 5, 13,
                       selected ? Color{245, 248, 255, 255} : tc, selected);
            DrawUIText(status, (int)(lr.x + lr.width - 18.0f - sw), (int)rr.y + 6, 11, sc, true);

            std::string sub = pb.type + " · ";
            if (pb.taskId >= 0 && pb.taskId < (int)PetTasks().size()) sub += PetTasks()[pb.taskId].name;
            else sub += "nincs feladat";
            DrawUIText(FitText(sub, 11, lr.width - 14.0f - 80.0f).c_str(),
                       (int)lr.x + 10, (int)rr.y + 23, 11, muted);
            std::string cyc = "ciklus: " + std::to_string(pb.cycles);
            float cw = TextWidth(cyc.c_str(), 10, true);
            DrawUIText(cyc.c_str(), (int)(lr.x + lr.width - 18.0f - cw), (int)rr.y + 24, 10, muted, true);
        }
        EndScissorMode();
        if (petN == 0) DrawUIText("Nincs pet / bot. Hozz létre egyet fent!", (int)lr.x + 10, (int)lr.y + 10, 12, muted);
        DrawScrollbar(lr, petN, PetListVisibleRows, petScroll);

        // Jobb oldali részletek
        DrawUIText("KIVÁLASZTOTT PET / BOT", 408, 130, 13, accent, true);
        Rectangle info = PetInfoRect();
        DrawRectangleRec(info, Color{10, 20, 36, 255});
        DrawRectangleLinesEx(info, 1.0f, Fade(accent, 0.4f));

        const PetBot* selPet = nullptr;
        if (petN > 0) {
            int idx = std::max(0, std::min(selectedPet, petN - 1));
            selPet = &state.pets[idx];
            Color tc = PetTypeColor(selPet->type);
            DrawUIText(FitText(selPet->name, 16, info.width - 20.0f, true).c_str(),
                       (int)info.x + 10, (int)info.y + 7, 16, tc, true);
            DrawUIText(TextFormat("TÍPUS: %s   |   CIKLUS: %d", selPet->type.c_str(), selPet->cycles),
                       (int)info.x + 10, (int)info.y + 31, 12, muted);
        } else {
            DrawUIText("Nincs kiválasztott pet / bot.", (int)info.x + 10, (int)info.y + 12, 12, muted);
        }

        // Feladat állapota
        Rectangle tb = PetTaskBoxRect();
        DrawRectangleRec(tb, Color{10, 20, 36, 255});
        DrawRectangleLinesEx(tb, 1.0f, Fade(accent, 0.4f));
        if (selPet && selPet->taskId >= 0 && selPet->taskId < (int)PetTasks().size()) {
            const PetTaskDef& def = PetTasks()[selPet->taskId];
            bool done = now >= selPet->taskEnds;
            DrawUIText(("FELADAT: " + std::string(def.name)).c_str(),
                       (int)tb.x + 10, (int)tb.y + 7, 12, accent, true);
            const char* st = done ? "KÉSZ" : "DOLGOZIK";
            float sw = TextWidth(st, 11, true);
            DrawUIText(st, (int)(tb.x + tb.width - 10.0f - sw), (int)tb.y + 8, 11,
                       done ? green : gold, true);
            long long total = std::max(1LL, selPet->taskEnds - selPet->taskStarted);
            long long elapsed = std::max(0LL, std::min(now - selPet->taskStarted, total));
            float ratio = (float)elapsed / (float)total;
            DrawBar((int)tb.x + 10, (int)tb.y + 27, (int)tb.width - 20, 10, ratio,
                    done ? green : gold, Fade(accent, 0.5f));
            if (done) {
                DrawUIText(("JUTALOM BESZEDHETŐ: " + std::string(def.rewardText)).c_str(),
                           (int)tb.x + 10, (int)tb.y + 45, 11, green, true);
            } else {
                std::string line = "HÁTRALÉVŐ: " + FormatDuration(selPet->taskEnds - now) +
                                   "  ·  JUTALOM: " + def.rewardText;
                DrawUIText(FitText(line, 11, tb.width - 20.0f).c_str(),
                           (int)tb.x + 10, (int)tb.y + 45, 11, gold);
            }
        } else {
            DrawUIText("FELADAT: nincs", (int)tb.x + 10, (int)tb.y + 7, 12, accent, true);
            DrawUIText("Válassz feladatot lent, majd nyomd meg az INDÍTÁS gombot.",
                       (int)tb.x + 10, (int)tb.y + 28, 11, muted);
            DrawUIText("A kész feladat jutalmát a BESZEDÉS gombbal kapod meg.",
                       (int)tb.x + 10, (int)tb.y + 44, 11, muted);
        }

        // Elérhető feladatok
        DrawUIText("[ELÉRHETŐ FELADATOK]", 408, 300, 13,
                   petFocus == 1 ? gold : accent, true);
        Rectangle tr = PetTaskListRect();
        DrawRectangleRec(tr, Color{7, 13, 24, 255});
        DrawRectangleLinesEx(tr, 1.0f, petFocus == 1 ? gold : Fade(accent, 0.35f));
        int allowedN = 0;
        if (selPet) {
            auto allowed = AllowedPetTasks(selPet->type);
            allowedN = (int)allowed.size();
            BeginUIScissor((int)tr.x + 1, (int)tr.y + 1, (int)tr.width - 2, (int)tr.height - 2);
            for (int row = 0; row < allowedN && row < 3; row++) {
                int taskIdx = allowed[row];
                const PetTaskDef& def = PetTasks()[taskIdx];
                Rectangle rr = Rectangle{tr.x, tr.y + row * PetTaskRowHeight, tr.width, (float)PetTaskRowHeight};
                bool selected = row == selectedPetTask;
                bool hovered = CheckCollisionPointRec(GetUIMouse(), rr);
                if (selected) DrawRectangleRec(rr, Color{28, 46, 72, 255});
                else if (hovered) DrawRectangleRec(rr, Color{18, 30, 48, 255});
                std::string rw = def.rewardText;
                float rwW = TextWidth(rw.c_str(), 10, true);
                std::string nm = FitText(def.name, 12, tr.width - 20.0f - rwW - 14.0f, selected);
                DrawUIText(nm.c_str(), (int)tr.x + 10, (int)rr.y + 7, 12,
                           selected ? Color{245, 248, 255, 255} : Color{200, 212, 230, 255}, selected);
                DrawUIText(rw.c_str(), (int)(tr.x + tr.width - 10.0f - rwW), (int)rr.y + 8, 10,
                           gold, true);
            }
            EndScissorMode();
        }
        if (allowedN == 0) {
            DrawUIText("Nincs elérhető feladat.", (int)tr.x + 10, (int)tr.y + 10, 12, muted);
        }

        DrawButton(PetStartRect(), "INDÍTÁS", accent);
        DrawButton(PetCollectRect(), "BESZEDÉS", accent);
        DrawButton(PetAbortRect(), "MEGSZAKÍTÁS", accent);

        if (!petMessage.empty()) {
            DrawUIText(FitText(petMessage, 12, 716.0f, true).c_str(), 42, 482, 12,
                       petMessageGood ? green : red, true);
        } else {
            DrawUIText("Petek, botok, farm botok és speckók dolgozhatnak neked – válassz feladatot és szedd be a jutalmat.",
                       42, 482, 12, muted);
        }
        DrawUIText("[TAB]: Panel  |  [FEL-LE]: Választás  |  [ENTER]: Feladat indítása  |  [SPACE]: Jutalom beszedése",
                   (int)panel.x + 22, (int)(panel.y + panel.height) - 21, 12, Color{120, 140, 165, 255});
    }

    void DrawShadowsWindow(const SystemState& state, Color accent) {
        const Color gold = {255, 203, 0, 255};
        const Color muted = {135, 155, 185, 255};
        const Color green = {0, 228, 48, 255};
        const Color red = {255, 110, 110, 255};

        Rectangle panel = DbPanelRect();
        DrawPanel(panel, accent);
        DrawUIText("ÁRNYÉKSEREG", (int)panel.x + 22, (int)panel.y + 10, 22, accent, true);
        int sp = state.ShadowPower();
        std::string powerStr = "ÁRNYÉK ERŐ: " + std::to_string(sp) + "  (Támadás +" +
                               std::to_string(sp / 10) + ", Védelem +" + std::to_string(sp / 20) + ")";
        float pw = TextWidth(powerStr.c_str(), 12, true);
        DrawUIText(powerStr.c_str(), (int)(panel.x + panel.width - 58.0f - pw), (int)panel.y + 17, 12, green, true);
        DrawCloseButton(panel, accent);
        DrawLine((int)panel.x + 20, (int)panel.y + 48, (int)(panel.x + panel.width) - 20,
                 (int)panel.y + 48, Fade(accent, 0.4f));

        auto cands = ShadowCandidates(state);
        int cn = (int)cands.size();
        int sn = (int)state.shadows.size();

        // Bal: kinyerhető árnyak
        DrawUIText(TextFormat("KINYERHETŐ ÁRNYAK (%d)", cn), 42, 84, 13,
                   shadowFocus == 0 ? gold : accent, true);
        Rectangle cr = ShadowCandidatesRect();
        DrawRectangleRec(cr, Color{7, 13, 24, 255});
        DrawRectangleLinesEx(cr, 1.0f, shadowFocus == 0 ? gold : Fade(accent, 0.35f));
        BeginUIScissor((int)cr.x + 1, (int)cr.y + 1, (int)cr.width - 14, (int)cr.height - 2);
        for (int row = 0; row < ShadowCandidateVisibleRows && shadowCandidateScroll + row < cn; row++) {
            int idx = shadowCandidateScroll + row;
            const ShadowCandidateDef& c = cands[idx];
            bool extracted = HasShadow(state, c.shadowName);
            bool unlocked = state.gates[idx].completed;
            Rectangle rr = Rectangle{cr.x, cr.y + row * ShadowCandidateRowHeight, cr.width, (float)ShadowCandidateRowHeight};
            bool selected = idx == selectedShadowCandidate;
            bool hovered = CheckCollisionPointRec(GetUIMouse(), rr);
            if (selected) DrawRectangleRec(rr, Color{28, 46, 72, 255});
            else if (hovered) DrawRectangleRec(rr, Color{18, 30, 48, 255});

            const char* status = extracted ? "KINYERVE" : (unlocked ? "KINYERHETŐ" : "ZÁRT");
            Color sc = extracted ? green : (unlocked ? gold : muted);
            float sw = TextWidth(status, 10, true);
            std::string nm = FitText(c.shadowName, 13, cr.width - 14.0f - 20.0f - sw - 8.0f, selected);
            DrawUIText(nm.c_str(), (int)cr.x + 10, (int)rr.y + 4, 13,
                       selected ? Color{245, 248, 255, 255}
                                : (unlocked ? Color{230, 236, 245, 255} : Color{130, 145, 165, 255}), selected);
            DrawUIText(status, (int)(cr.x + cr.width - 18.0f - sw), (int)rr.y + 5, 10, sc, true);
            std::string l2 = c.gateCode + " · " + c.gateName + " · " + c.grade + " · " + FormatMoney(c.cost);
            DrawUIText(FitText(l2, 11, cr.width - 14.0f - 20.0f).c_str(),
                       (int)cr.x + 10, (int)rr.y + 20, 11, muted);
        }
        EndScissorMode();
        DrawScrollbar(cr, cn, ShadowCandidateVisibleRows, shadowCandidateScroll);

        Color exCol = accent;
        std::string exHint = "Válassz jelöltet";
        if (cn > 0) {
            int idx = std::max(0, std::min(selectedShadowCandidate, cn - 1));
            const ShadowCandidateDef& c = cands[idx];
            bool extracted = HasShadow(state, c.shadowName);
            bool unlocked = state.gates[idx].completed;
            if (extracted) {
                exCol = Color{110, 125, 145, 255};
                exHint = "Már kinyerve";
            } else if (!unlocked) {
                exCol = Color{110, 125, 145, 255};
                exHint = "Zárt kapu – előbb teljesítsd!";
            } else if (state.gold < c.cost) {
                exCol = Color{255, 120, 120, 255};
                exHint = "Ár: " + FormatMoney(c.cost) + " (kevés arany)";
            } else {
                exHint = "Ár: " + FormatMoney(c.cost);
            }
        }
        DrawButton(ShadowExtractRect(), "KINYERÉS", exCol);
        DrawUIText(FitText(exHint, 12, 190.0f).c_str(), 210, 447, 12, gold);

        // Jobb felső: árnyéksereg lista
        DrawUIText(TextFormat("ÁRNYÉKSEREG (%d)", sn), 408, 84, 13,
                   shadowFocus == 1 ? gold : accent, true);
        Rectangle ar = ShadowArmyRect();
        DrawRectangleRec(ar, Color{7, 13, 24, 255});
        DrawRectangleLinesEx(ar, 1.0f, shadowFocus == 1 ? gold : Fade(accent, 0.35f));
        BeginUIScissor((int)ar.x + 1, (int)ar.y + 1, (int)ar.width - 14, (int)ar.height - 2);
        for (int row = 0; row < ShadowArmyVisibleRows && shadowUnitScroll + row < sn; row++) {
            int idx = shadowUnitScroll + row;
            const ShadowUnit& u = state.shadows[idx];
            Rectangle rr = Rectangle{ar.x, ar.y + row * ShadowArmyRowHeight, ar.width, (float)ShadowArmyRowHeight};
            bool selected = idx == selectedShadowUnit;
            bool hovered = CheckCollisionPointRec(GetUIMouse(), rr);
            if (selected) DrawRectangleRec(rr, Color{28, 46, 72, 255});
            else if (hovered) DrawRectangleRec(rr, Color{18, 30, 48, 255});
            Color gc = ShadowGradeColor(u.grade);
            std::string lv = "Lv." + std::to_string(u.level);
            float lw = TextWidth(lv.c_str(), 11, true);
            std::string nm = FitText(u.name, 13, ar.width - 14.0f - 20.0f - lw - 8.0f, selected);
            DrawUIText(nm.c_str(), (int)ar.x + 10, (int)rr.y + 4, 13,
                       selected ? Color{245, 248, 255, 255} : gc, selected);
            DrawUIText(lv.c_str(), (int)(ar.x + ar.width - 18.0f - lw), (int)rr.y + 5, 11, gold, true);
            std::string l2 = u.grade + " · Erő: " +
                             std::to_string(SystemState::ShadowGradePower(u.grade) * u.level) +
                             " · " + u.source;
            DrawUIText(FitText(l2, 11, ar.width - 14.0f - 20.0f).c_str(),
                       (int)ar.x + 10, (int)rr.y + 20, 11, muted);
        }
        EndScissorMode();
        if (sn == 0) DrawUIText("Még nincs árnyékkatonád. Teljesíts kaput, majd nyerj ki árnyékot!",
                                (int)ar.x + 10, (int)ar.y + 10, 12, muted);
        DrawScrollbar(ar, sn, ShadowArmyVisibleRows, shadowUnitScroll);

        // Jobb info doboz
        Rectangle info = ShadowInfoRect();
        DrawRectangleRec(info, Color{10, 20, 36, 255});
        DrawRectangleLinesEx(info, 1.0f, Fade(accent, 0.4f));
        if (sn > 0) {
            const ShadowUnit& u = state.shadows[std::max(0, std::min(selectedShadowUnit, sn - 1))];
            Color gc = ShadowGradeColor(u.grade);
            DrawUIText(FitText(u.name, 15, info.width - 20.0f, true).c_str(),
                       (int)info.x + 10, (int)info.y + 7, 15, gc, true);
            int unitPower = SystemState::ShadowGradePower(u.grade) * u.level;
            DrawUIText(TextFormat("RANG: %s  |  SZINT: %d / 10  |  ERŐ: %d", u.grade.c_str(), u.level, unitPower),
                       (int)info.x + 10, (int)info.y + 28, 12, Color{200, 212, 230, 255});
            DrawUIText(("FORRÁS: " + u.source).c_str(), (int)info.x + 10, (int)info.y + 45, 11, muted);
            DrawUIText(("PASSZÍV BÓNUSZ: Támadás +" + std::to_string(unitPower / 10) +
                        ", Védelem +" + std::to_string(unitPower / 20)).c_str(),
                       (int)info.x + 10, (int)info.y + 61, 11, gold);
            if (u.level >= 10) {
                DrawUIText("MAX SZINT ELÉRVE", (int)info.x + 10, (int)info.y + 79, 11, muted, true);
            } else {
                DrawUIText(("SZINTLÉPÉS ÁRA: " + FormatMoney(ShadowUpgradeCost(u))).c_str(),
                           (int)info.x + 10, (int)info.y + 79, 11, gold);
            }
        } else {
            DrawUIText("Válassz ki egy árnyékot a jobb felső listából.", (int)info.x + 10, (int)info.y + 12, 12, muted);
            DrawUIText("Az árnyéksereg ereje növeli a támadásodat és a védelmedet.",
                       (int)info.x + 10, (int)info.y + 30, 11, muted);
        }

        Color luCol = (sn > 0) ? accent : Color{110, 125, 145, 255};
        Color relCol = (sn > 0) ? Color{255, 120, 120, 255} : Color{110, 125, 145, 255};
        DrawButton(ShadowLevelUpRect(), "SZINTLÉPÉS", luCol);
        DrawButton(ShadowReleaseRect(), "ELENGEDÉS", relCol);

        if (!shadowMessage.empty()) {
            DrawUIText(FitText(shadowMessage, 12, 716.0f, true).c_str(), 42, 514, 12,
                       shadowMessageGood ? green : red, true);
        } else {
            DrawUIText("Teljesíts egy kaput a KÜLDETÉSEKnél, majd itt nyerd ki az árnyékát. Az árnyak passzív bónuszt adnak.",
                       42, 514, 12, muted);
        }
        DrawUIText("[TAB]: Panel  |  [FEL-LE]: Választás  |  [ENTER]: Kinyerés / Szintlépés  |  [DEL]: Elengedés",
                   (int)panel.x + 22, (int)(panel.y + panel.height) - 21, 12, Color{120, 140, 165, 255});
    }

    void DrawDuelWindow(const SystemState& state, Color accent) {
        const Color gold = {255, 203, 0, 255};
        const Color muted = {135, 155, 185, 255};
        const Color green = {0, 228, 48, 255};
        const Color red = {255, 110, 110, 255};

        Rectangle panel = DbPanelRect();
        DrawPanel(panel, accent);
        DrawUIText("PÁRBAJ / PVP KIHÍVÁSOK", (int)panel.x + 22, (int)panel.y + 10, 22, accent, true);
        if (state.embeddedServerRunning) {
            std::string es = "BEÉPÍTETT SZERVER: " + std::to_string(state.embeddedServerPort);
            float ew = TextWidth(es.c_str(), 12, true);
            DrawUIText(es.c_str(), (int)(panel.x + panel.width - 58.0f - ew), (int)panel.y + 17, 12, green, true);
        }
        DrawCloseButton(panel, accent);
        DrawLine((int)panel.x + 20, (int)panel.y + 48, (int)(panel.x + panel.width) - 20,
                 (int)panel.y + 48, Fade(accent, 0.4f));

        DrawUIText(("ÁLLAPOT: " + duelStatusText).c_str(), 42, 82, 12,
                   duelConnected ? green : muted, true);
        DrawButton(DuelConnectRect(), "KAPCSOLÓDÁS", accent);
        DrawButton(DuelRefreshRect(), "FRISSÍTÉS", accent);

        // Bal oldal: párbajra hívás
        DrawUIText("PÁRBAJRA HÍVÁS", 42, 116, 13, accent, true);
        DrawUIText("CÉL NÉV:", 42, 142, 13, accent, true);
        Rectangle tr = DuelTargetRect();
        DrawRectangleRec(tr, Color{6, 11, 20, 255});
        DrawRectangleLinesEx(tr, 1.0f, duelTargetFocused ? gold : Fade(accent, 0.45f));
        BeginUIScissor((int)tr.x + 2, (int)tr.y + 2, (int)tr.width - 4, (int)tr.height - 4);
        std::string targetShown = duelTargetName;
        while (!targetShown.empty() && TextWidth(targetShown.c_str(), 13) > tr.width - 20.0f) {
            size_t k = 1;
            while (k < targetShown.size() && ((unsigned char)targetShown[k] & 0xC0) == 0x80) k++;
            targetShown.erase(0, k);
        }
        DrawUIText(targetShown.empty() ? "pl. Cha Hae-In" : targetShown.c_str(),
                   (int)tr.x + 8, (int)tr.y + 7, 13,
                   targetShown.empty() ? Color{100, 115, 135, 255} : Color{230, 236, 245, 255});
        if (duelTargetFocused && std::fmod((float)GetTime(), 1.0f) < 0.55f) {
            float tw = std::min(TextWidth(targetShown.c_str(), 13), tr.width - 20.0f);
            DrawRectangle((int)(tr.x + 8 + tw), (int)tr.y + 5, 2, 18, gold);
        }
        EndScissorMode();

        DrawUIText("JÁTÉKOSOK", 42, 176, 12, muted, true);
        Rectangle pr = DuelPlayerListRect();
        DrawRectangleRec(pr, Color{7, 13, 24, 255});
        DrawRectangleLinesEx(pr, 1.0f, duelFocus == 0 ? gold : Fade(accent, 0.35f));
        int plN = (int)state.players.size();
        BeginUIScissor((int)pr.x + 1, (int)pr.y + 1, (int)pr.width - 14, (int)pr.height - 2);
        for (int row = 0; row < DuelPlayerVisibleRows && duelPlayerScroll + row < plN; row++) {
            int idx = duelPlayerScroll + row;
            const PlayerEntry& p = state.players[idx];
            Rectangle rr = Rectangle{pr.x, pr.y + row * DuelPlayerRowHeight, pr.width, (float)DuelPlayerRowHeight};
            bool selected = idx == selectedDuelPlayer;
            bool hovered = CheckCollisionPointRec(GetUIMouse(), rr);
            if (selected) DrawRectangleRec(rr, Color{28, 46, 72, 255});
            else if (hovered) DrawRectangleRec(rr, Color{18, 30, 48, 255});
            float cw = TextWidth(p.category.c_str(), 10, true);
            std::string nm = FitText(p.name, 12, pr.width - 14.0f - 20.0f - cw - 8.0f, selected);
            DrawUIText(nm.c_str(), (int)pr.x + 8, (int)rr.y + 8, 12,
                       selected ? Color{245, 248, 255, 255} : Color{195, 208, 228, 255});
            DrawUIText(p.category.c_str(), (int)(pr.x + pr.width - 18.0f - cw), (int)rr.y + 8, 10,
                       PlayerCategoryColor(p.category), true);
        }
        EndScissorMode();
        DrawScrollbar(pr, plN, DuelPlayerVisibleRows, duelPlayerScroll);
        DrawButton(DuelInviteRect(), "PÁRBAJRA HÍVÁS", accent);
        if (!duelTargetName.empty()) {
            DrawUIText(FitText("Cél: " + duelTargetName, 12, 180.0f).c_str(), 242, 364, 12, gold);
        }

        Rectangle ib = Rectangle{42, 398, 350, 90};
        DrawRectangleRec(ib, Color{10, 20, 36, 255});
        DrawRectangleLinesEx(ib, 1.0f, Fade(accent, 0.35f));
        DrawUIText("PÁRBAJ SZABÁLYOK", (int)ib.x + 10, (int)ib.y + 7, 12, accent, true);
        DrawWrappedText("Erő = Támadás×2 + Védelem + Életerő/5 + Sebesség + Kritikus×3 + Szint×10",
                        (int)ib.x + 10, (int)ib.y + 24, 10, (int)ib.width - 20, 13, muted);
        DrawUIText("A kihívott fél elfogadásakor a szerver dönti el a párbajt.",
                   (int)ib.x + 10, (int)ib.y + 64, 10, muted);

        // Jobb oldal: kihívások listája
        std::string user = loginUser.empty() ? std::string("jatekos") : loginUser;
        int dn = (int)duels.size();
        DrawUIText(TextFormat("PÁRBAJ KIHÍVÁSOK (%d)", dn), 408, 116, 13,
                   duelFocus == 1 ? gold : accent, true);
        Rectangle dl = DuelListRect();
        DrawRectangleRec(dl, Color{7, 13, 24, 255});
        DrawRectangleLinesEx(dl, 1.0f, duelFocus == 1 ? gold : Fade(accent, 0.35f));
        BeginUIScissor((int)dl.x + 1, (int)dl.y + 1, (int)dl.width - 14, (int)dl.height - 2);
        for (int row = 0; row < DuelVisibleRows && duelScroll + row < dn; row++) {
            int idx = duelScroll + row;
            const DuelInfo& d = duels[idx];
            Rectangle rr = Rectangle{dl.x, dl.y + row * DuelRowHeight, dl.width, (float)DuelRowHeight};
            bool selected = idx == selectedDuel;
            bool hovered = CheckCollisionPointRec(GetUIMouse(), rr);
            if (selected) DrawRectangleRec(rr, Color{28, 46, 72, 255});
            else if (hovered) DrawRectangleRec(rr, Color{18, 30, 48, 255});

            bool incoming = (d.to == user);
            Color hc = incoming ? gold : accent;
            int power = DuelPowerScore(d.fromLevel, d.fromAttack, d.fromDefense, d.fromHp, d.fromSpeed, d.fromCrit);
            std::string pw = "ERŐ: " + std::to_string(power);
            float pww = TextWidth(pw.c_str(), 10, true);
            std::string l1 = incoming ? ("BEÉRKEZŐ: " + d.from + " (Lv." + std::to_string(d.fromLevel) + ")")
                                      : ("KIHÍVÁS -> " + d.to);
            l1 = FitText(l1, 13, dl.width - 14.0f - 20.0f - pww - 8.0f, selected);
            DrawUIText(l1.c_str(), (int)dl.x + 10, (int)rr.y + 4, 13, hc, true);
            DrawUIText(pw.c_str(), (int)(dl.x + dl.width - 18.0f - pww), (int)rr.y + 5, 10,
                       incoming ? gold : muted, true);
            std::string l2 = "Lv." + std::to_string(d.fromLevel) + " " + d.fromClass +
                             " · Tám:" + std::to_string(d.fromAttack) +
                             " Véd:" + std::to_string(d.fromDefense) +
                             " Élet:" + std::to_string(d.fromHp) +
                             " Seb:" + std::to_string(d.fromSpeed) +
                             " Krit:" + std::to_string(d.fromCrit) + "%";
            DrawUIText(FitText(l2, 10, dl.width - 14.0f - 20.0f).c_str(),
                       (int)dl.x + 10, (int)rr.y + 22, 10, muted);
        }
        EndScissorMode();
        if (dn == 0) {
            DrawUIText("Nincs párbajkihívás. Hívj ki valakit bal oldalon, vagy frissíts!",
                       (int)dl.x + 10, (int)dl.y + 10, 12, muted);
        }
        DrawScrollbar(dl, dn, DuelVisibleRows, duelScroll);

        DrawButton(DuelAcceptRect(), "ELFOGADÁS", accent);
        DrawButton(DuelDeclineRect(), "ELUTASÍTÁS", accent);
        DrawButton(DuelCancelRect(), "VISSZAVONÁS", accent);

        Rectangle rb = DuelResultBoxRect();
        DrawRectangleRec(rb, Color{10, 20, 36, 255});
        DrawRectangleLinesEx(rb, 1.0f, Fade(accent, 0.35f));
        if (!duelResults.empty()) {
            const DuelInfo& r = duelResults.back();
            bool userWon = (r.winner == user);
            DrawUIText("LEGUTÓBBI PÁRBAJ EREDMÉNYE", (int)rb.x + 10, (int)rb.y + 6, 11, accent, true);
            std::string l1 = r.from + " vs " + r.to;
            DrawUIText(FitText(l1, 13, rb.width - 20.0f, true).c_str(),
                       (int)rb.x + 10, (int)rb.y + 22, 13, Color{235, 240, 250, 255}, true);
            std::string l2 = "GYŐZTES: " + r.winner + "  (" + std::to_string(r.fromScore) + " : " + std::to_string(r.toScore) + ")";
            DrawUIText(FitText(l2, 12, rb.width - 20.0f, true).c_str(),
                       (int)rb.x + 10, (int)rb.y + 40, 12, gold, true);
            DrawUIText(userWon ? "TE NYERTED EZT A PÁRBAJT!" : "EZT A PÁRBAJT ELVESZÍTETTED.",
                       (int)rb.x + 10, (int)rb.y + 57, 11, userWon ? green : red, true);
        } else {
            DrawUIText("LEGUTÓBBI PÁRBAJ EREDMÉNYE", (int)rb.x + 10, (int)rb.y + 6, 11, accent, true);
            DrawUIText("Itt jelenik meg az elfogadott párbaj eredménye és győztese.",
                       (int)rb.x + 10, (int)rb.y + 26, 11, muted);
        }

        if (!duelMessage.empty()) {
            DrawUIText(FitText(duelMessage, 12, 716.0f, true).c_str(), 42, 516, 12,
                       duelMessageGood ? green : red, true);
        } else {
            DrawUIText("Válassz játékost, hívd ki párbajra, vagy fogadd el / utasítsd el a beérkező kihívásokat.",
                       42, 516, 12, muted);
        }
        DrawUIText("[TAB]: Panel | [FEL-LE]: Választás | [ENTER]: Hívás / Elfogadás | [DEL]: Elutasít / Visszavon | [F5]: Frissítés",
                   (int)panel.x + 22, (int)(panel.y + panel.height) - 21, 11, Color{120, 140, 165, 255});
    }

    void DrawRouteWindow(const SystemState& state, Color accent) {
        (void)state;
        const Color gold = {255, 203, 0, 255};
        const Color muted = {135, 155, 185, 255};
        const Color green = {0, 228, 48, 255};
        const Color red = {255, 110, 110, 255};

        Rectangle panel = DbPanelRect();
        DrawPanel(panel, accent);
        DrawUIText("PÁLYA GENERÁTOR // GOOGLE MAPS", (int)panel.x + 22, (int)panel.y + 10, 22, accent, true);
        DrawCloseButton(panel, accent);
        DrawLine((int)panel.x + 20, (int)panel.y + 48, (int)(panel.x + panel.width) - 20,
                 (int)panel.y + 48, Fade(accent, 0.4f));

        DrawUIText("GOOGLE MAPS ENCODED POLYLINE (overview_polyline):", 42, 82, 12, accent, true);
        Rectangle ir = RouteInputRect();
        DrawRectangleRec(ir, Color{6, 11, 20, 255});
        DrawRectangleLinesEx(ir, 1.0f, routeInputFocused ? gold : Fade(accent, 0.45f));
        BeginUIScissor((int)ir.x + 2, (int)ir.y + 2, (int)ir.width - 4, (int)ir.height - 4);
        std::string shown = routeInput;
        while (!shown.empty() && TextWidth(shown.c_str(), 13) > ir.width - 20.0f) {
            size_t k = 1;
            while (k < shown.size() && ((unsigned char)shown[k] & 0xC0) == 0x80) k++;
            shown.erase(0, k);
        }
        DrawUIText(shown.empty() ? "Illeszd be a Google Maps encoded polyline kódot..." : shown.c_str(),
                   (int)ir.x + 8, (int)ir.y + 8, 13,
                   shown.empty() ? Color{100, 115, 135, 255} : Color{230, 236, 245, 255});
        if (routeInputFocused && std::fmod((float)GetTime(), 1.0f) < 0.55f) {
            float tw = std::min(TextWidth(shown.c_str(), 13), ir.width - 20.0f);
            DrawRectangle((int)(ir.x + 8 + tw), (int)ir.y + 5, 2, 20, gold);
        }
        EndScissorMode();
        DrawButton(RouteGenerateRect(), "GENERÁLÁS", accent);

        // Térkép / pálya vászon
        Rectangle cv = RouteCanvasRect();
        DrawRectangleRec(cv, Color{6, 10, 18, 255});
        DrawRectangleLinesEx(cv, 1.0f, Fade(accent, 0.5f));
        for (int x = (int)cv.x + 32; x < (int)(cv.x + cv.width); x += 32) {
            DrawLine(x, (int)cv.y + 1, x, (int)(cv.y + cv.height) - 1, Color{14, 26, 44, 255});
        }
        for (int y = (int)cv.y + 32; y < (int)(cv.y + cv.height); y += 32) {
            DrawLine((int)cv.x + 1, y, (int)(cv.x + cv.width) - 1, y, Color{14, 26, 44, 255});
        }
        DrawUIText("GOOGLE MAPS POLYLINE // VERTEX PÁLYA", (int)cv.x + 8, (int)cv.y + 6, 10, Color{90, 115, 145, 255});

        if (routePoints.size() >= 2) {
            double minLat = routePoints[0].lat, maxLat = routePoints[0].lat;
            double minLng = routePoints[0].lng, maxLng = routePoints[0].lng;
            for (const auto& p : routePoints) {
                minLat = std::min(minLat, p.lat);
                maxLat = std::max(maxLat, p.lat);
                minLng = std::min(minLng, p.lng);
                maxLng = std::max(maxLng, p.lng);
            }
            double midLat = (minLat + maxLat) * 0.5;
            double midLng = (minLng + maxLng) * 0.5;
            double spanLat = std::max(1e-5, maxLat - minLat);
            double spanLng = std::max(1e-5, maxLng - minLng);
            double innerW = cv.width - 48.0;
            double innerH = cv.height - 48.0;
            double scale = std::min(innerW / spanLng, innerH / spanLat);
            double cx = cv.x + cv.width * 0.5;
            double cy = cv.y + cv.height * 0.5 + 6.0;
            std::vector<Vector2> screen;
            screen.reserve(routePoints.size());
            for (const auto& p : routePoints) {
                float px = (float)(cx + (p.lng - midLng) * scale);
                float py = (float)(cy - (p.lat - midLat) * scale);
                screen.push_back(Vector2{px, py});
            }
            for (size_t i = 0; i + 1 < screen.size(); i++) {
                DrawLineEx(screen[i], screen[i + 1], 7.0f, Fade(accent, 0.22f));
                DrawLineEx(screen[i], screen[i + 1], 3.0f, accent);
            }
            bool showLabels = screen.size() <= 24;
            bool showDots = screen.size() <= 300;
            for (size_t i = 0; i < screen.size(); i++) {
                if (showDots) {
                    Color pc = (i == 0) ? green : (i + 1 == screen.size() ? gold : Color{235, 242, 252, 255});
                    float rad = (i == 0 || i + 1 == screen.size()) ? 6.0f : 4.0f;
                    DrawCircleV(screen[i], rad, pc);
                    DrawCircleLinesV(screen[i], rad + 1.0f, Fade(BLACK, 0.6f));
                }
                if (showLabels) {
                    std::string lab = std::to_string(i + 1);
                    DrawUIText(lab.c_str(), (int)screen[i].x + 6, (int)screen[i].y - 14, 10,
                               Color{200, 215, 235, 255}, true);
                }
            }
            DrawUIText("START", (int)screen.front().x + 8, (int)screen.front().y + 6, 10, green, true);
            DrawUIText("CÉL", (int)screen.back().x + 8, (int)screen.back().y + 6, 10, gold, true);
        } else {
            DrawUIText("Nincs pálya. Illessz be egy Google Maps encoded polyline-t,",
                       (int)cv.x + 30, (int)cv.y + 140, 12, muted);
            DrawUIText("vagy nyomd meg az ALAP PÉLDA gombot!",
                       (int)cv.x + 30, (int)cv.y + 158, 12, muted);
        }

        // Info panel
        Rectangle info = RouteInfoRect();
        DrawRectangleRec(info, Color{10, 20, 36, 255});
        DrawRectangleLinesEx(info, 1.0f, Fade(accent, 0.35f));
        DrawUIText("PÁLYA ADATOK", (int)info.x + 10, (int)info.y + 8, 12, accent, true);
        int y = (int)info.y + 28;
        DrawUIText(TextFormat("VERTEXEK: %d", (int)routePoints.size()), (int)info.x + 10, y, 13, Color{235, 240, 250, 255}, true);
        y += 22;
        char distBuf[64];
        std::snprintf(distBuf, sizeof(distBuf), "TÁVOLSÁG: %.2f km", routeDistanceKm);
        DrawUIText(distBuf, (int)info.x + 10, y, 13, gold, true);
        y += 22;
        DrawLine((int)info.x + 10, y, (int)(info.x + info.width) - 10, y, Fade(accent, 0.3f));
        y += 8;
        DrawUIText("VERTEX LISTA:", (int)info.x + 10, y, 11, accent, true);
        y += 16;
        int shownCount = 0;
        for (size_t i = 0; i < routePoints.size() && shownCount < 9; i++, shownCount++) {
            char line[96];
            std::snprintf(line, sizeof(line), "%d. %.5f, %.5f", (int)i + 1, routePoints[i].lat, routePoints[i].lng);
            DrawUIText(line, (int)info.x + 10, y, 10, muted);
            y += 15;
        }
        if ((int)routePoints.size() > shownCount) {
            DrawUIText(TextFormat("... és még %d vertex", (int)routePoints.size() - shownCount),
                       (int)info.x + 10, y, 10, muted);
        }
        y = (int)(info.y + info.height) - 18;
        DrawUIText("Google Directions API: overview_polyline.points", (int)info.x + 10, y, 9, Color{100, 120, 148, 255});

        DrawButton(RouteSampleRect(), "ALAP PÉLDA", accent);
        DrawButton(RouteSaveRect(), "MENTÉS (route.tsv)", accent);

        if (!routeMessage.empty()) {
            DrawUIText(FitText(routeMessage, 12, 716.0f, true).c_str(), 42, 516, 12,
                       routeMessageGood ? green : red, true);
        } else {
            DrawUIText("A Google Maps Directions API válaszából az overview_polyline.points értékét illeszd be, majd GENERÁLÁS.",
                       42, 516, 12, muted);
        }
        DrawUIText("[ENTER]: Generálás  |  [TAB/ESC]: Mező elhagyása  |  [F5]: Mentés  |  Alapértelmezett: Budapest, Andrássy út – Hősök tere",
                   (int)panel.x + 22, (int)(panel.y + panel.height) - 21, 11, Color{120, 140, 165, 255});
    }

    void DrawLogin() {
        const Color accent = {92, 190, 255, 255};
        const Color gold = {255, 203, 0, 255};
        const Color textCol = {230, 236, 245, 255};
        const Color muted = {135, 155, 185, 255};
        const Color bad = {255, 110, 110, 255};
        const Color good = {0, 228, 48, 255};

        Rectangle panel = LoginPanelRect();
        DrawRectangleRec(panel, Color{10, 18, 32, 248});
        DrawRectangleLinesEx(panel, 2.0f, accent);
        DrawRectangleLinesEx(Rectangle{panel.x + 6, panel.y + 6, panel.width - 12, panel.height - 12},
                             1.0f, Fade(accent, 0.25f));

        DrawUIText("RENDSZER BEJELENTKEZÉS", (int)panel.x + 28, (int)panel.y + 20, 20, accent, true);
        DrawLine((int)panel.x + 24, (int)panel.y + 52, (int)(panel.x + panel.width) - 24, (int)panel.y + 52,
                 Fade(accent, 0.4f));
        DrawUIText("Add meg a belépési adataidat a Rendszer használatához.",
                   (int)panel.x + 28, (int)panel.y + 62, 12, muted);

        DrawUIText("FELHASZNÁLÓNÉV", (int)panel.x + 28, (int)panel.y + 86, 13, accent, true);
        DrawUIText("JELSZÓ", (int)panel.x + 28, (int)panel.y + 150, 13, accent, true);

        auto drawField = [&](Rectangle r, const std::string& value, const char* placeholder,
                             bool focused, bool password) {
            DrawRectangleRec(r, Color{6, 11, 20, 255});
            DrawRectangleLinesEx(r, focused ? 2.0f : 1.0f, focused ? gold : Fade(accent, 0.45f));
            std::string shown = password ? std::string(value.size(), '*') : value;
            if (shown.empty()) {
                DrawUIText(placeholder, (int)r.x + 10, (int)r.y + 9, 14, Color{95, 110, 135, 255});
            } else {
                BeginUIScissor((int)r.x + 2, (int)r.y + 2, (int)r.width - 4, (int)r.height - 4);
                DrawUIText(shown.c_str(), (int)r.x + 10, (int)r.y + 9, 14, textCol);
                EndScissorMode();
            }
            if (focused && std::fmod((float)GetTime(), 1.0f) < 0.55f) {
                float tw = TextWidth(shown.c_str(), 14);
                float cx = r.x + 10.0f + std::min(tw, r.width - 24.0f);
                DrawRectangle((int)cx, (int)r.y + 7, 2, 20, gold);
            }
        };

        drawField(LoginUserRect(), loginUser, "pl. sungjinwoo", loginFocus == 0, false);
        drawField(LoginPassRect(), loginPass, "Jelszó...", loginFocus == 1, true);

        DrawButton(LoginSubmitRect(), "BELÉPÉS", accent);
        DrawButton(LoginRegisterRect(), "REGISZTRÁCIÓ", accent);
        DrawButton(LoginQuickRect(), "ALAP FIÓK", accent);

        if (!loginMessage.empty()) {
            float tw = TextWidth(loginMessage.c_str(), 13, true);
            DrawUIText(loginMessage.c_str(), (int)(panel.x + (panel.width - tw) / 2.0f),
                       (int)panel.y + 278, 13, loginMessageGood ? good : bad, true);
        }

        DrawLine((int)panel.x + 24, (int)panel.y + 302, (int)(panel.x + panel.width) - 24, (int)panel.y + 302,
                 Fade(accent, 0.25f));
        const char* hint1 = "Alapértelmezett fiók: sungjinwoo / shadow123";
        float hw1 = TextWidth(hint1, 12);
        DrawUIText(hint1, (int)(panel.x + (panel.width - hw1) / 2.0f), (int)panel.y + 314, 12, muted);
        const char* hint2 = "Új fiókot a REGISZTRÁCIÓ gombbal hozhatsz létre.";
        float hw2 = TextWidth(hint2, 12);
        DrawUIText(hint2, (int)(panel.x + (panel.width - hw2) / 2.0f), (int)panel.y + 332, 12, muted);

        const char* footer = "[Tab]: mező váltás   |   [Enter]: belépés   |   [ESC]: kilépés";
        float fw = TextWidth(footer, 13);
        DrawUIText(footer, (int)((800.0f - fw) / 2.0f), 536, 13, accent);
    }

    void DrawToast() const {
        if (toastTimer <= 0.0f || toastMessage.empty()) return;

        const float fontSize = 13.0f;
        float tw = TextWidth(toastMessage.c_str(), (int)fontSize, true);
        float w = std::min(650.0f, tw + 30.0f);
        float x = (800.0f - w) * 0.5f;
        float y = (activeWindow == Window::None) ? 503.0f : 102.0f;
        Color border = toastGood ? Color{255, 203, 0, 255} : Color{255, 110, 110, 255};
        float alpha = std::min(1.0f, toastTimer / 0.6f);

        DrawRectangleRec(Rectangle{x, y, w, 25}, Color{8, 18, 36, (unsigned char)(245 * alpha)});
        DrawRectangleLinesEx(Rectangle{x, y, w, 25}, 1.5f, Fade(border, alpha));
        DrawUIText(toastMessage.c_str(), (int)(x + 15.0f), (int)(y + 5.0f), (int)fontSize, Fade(border, alpha), true);
    }

    void DrawVirtual(const SystemState& state) {
        const Color accent = {92, 190, 255, 255};
        const Color gold = {255, 203, 0, 255};
        const Color bg = {6, 12, 24, 255};
        ClearBackground(bg);

        DrawRectangleLinesEx(Rectangle{20, 20, 760, 560}, 2.0f, accent);
        DrawRectangleLinesEx(Rectangle{26, 26, 748, 548}, 1.0f, Fade(accent, 0.5f));

        // Arany sarokdíszek (Solo Leveling stílus)
        DrawLineEx(Vector2{22, 42}, Vector2{22, 22}, 3.0f, gold);
        DrawLineEx(Vector2{22, 22}, Vector2{42, 22}, 3.0f, gold);
        DrawLineEx(Vector2{778, 42}, Vector2{778, 22}, 3.0f, gold);
        DrawLineEx(Vector2{778, 22}, Vector2{758, 22}, 3.0f, gold);
        DrawLineEx(Vector2{22, 558}, Vector2{22, 578}, 3.0f, gold);
        DrawLineEx(Vector2{22, 578}, Vector2{42, 578}, 3.0f, gold);
        DrawLineEx(Vector2{778, 558}, Vector2{778, 578}, 3.0f, gold);
        DrawLineEx(Vector2{778, 578}, Vector2{758, 578}, 3.0f, gold);

        if (!loggedIn) {
            DrawLogin();
            return;
        }

        DrawUIText("JÁTÉKOS: SUNG JINWOO // [RENDSZER-INTERFÉSZ]", 45, 34, 20, accent, true);
        DrawUIText(TextFormat("SZINT: %d  |  PONT: %d  |  XP: %d/%d",
                              state.level, state.statPoints, state.xp, state.XpToNext()),
                   45, 67, 15, Color{230, 236, 245, 255});

        DrawButton(PlayersButtonRect(), "JÁTÉKOSOK", accent, activeWindow == Window::Players);
        DrawButton(QuestButtonRect(), "KÜLDETÉSEK", accent, activeWindow == Window::Quests);
        DrawButton(DbButtonRect(), "ADATBÁZIS", accent, activeWindow == Window::Database);
        DrawButton(DungeonButtonRect(), "DUNGEON", accent, activeWindow == Window::Dungeons);

        DrawLine(45, 100, 755, 100, accent);

        DrawStatsPage(state, accent);

        DrawLine(45, 535, 755, 535, accent);
        DrawUIText("[Q/W/E/R/T]: Statok  |  [F10]: Kijelentkezés  |  [ESC]: Kilépés", 45, 546, 13, accent);
        DrawButton(InventoryButtonRect(), "INVENTORY", accent, activeWindow == Window::Inventory);
        DrawButton(MarketButtonRect(), "PIAC", accent, activeWindow == Window::Market);
        DrawButton(DisplayButtonRect(), "KÉPERNYŐ", accent, activeWindow == Window::Display);

        if (activeWindow != Window::None) {
            DrawRectangle(0, 0, 800, 600, Fade(BLACK, 0.55f));
            if (activeWindow == Window::Players) DrawPlayersWindow(state, accent);
            else if (activeWindow == Window::Quests) DrawQuestWindow(state, accent);
            else if (activeWindow == Window::Database) DrawDbWindow(state, accent);
            else if (activeWindow == Window::Dungeons) DrawDungeonListWindow(state, accent);
            else if (activeWindow == Window::Inventory) DrawInventoryWindow(state, accent);
            else if (activeWindow == Window::Market) DrawMarketWindow(state, accent);
            else if (activeWindow == Window::Online) DrawOnlineWindow(state, accent);
            else if (activeWindow == Window::Lobby) DrawLobbyWindow(state, accent);
            else if (activeWindow == Window::Pets) DrawPetsWindow(state, accent);
            else if (activeWindow == Window::Shadows) DrawShadowsWindow(state, accent);
            else if (activeWindow == Window::Duel) DrawDuelWindow(state, accent);
            else if (activeWindow == Window::Route) DrawRouteWindow(state, accent);
            else if (activeWindow == Window::Classes) DrawClassesWindow(state, accent);
            else DrawDisplayWindow(state, accent);
        }
        if (dungeonEditing) DrawDungeonEditModal(state, accent);
        DrawToast();
    }

    void Draw(const SystemState& state) {
        if (!targetReady) {
            ClearBackground(Color{4, 7, 12, 255});
            DrawVirtual(state);
            return;
        }

        BeginTextureMode(target);
            BeginMode2D(virtualCamera);
                DrawVirtual(state);
            EndMode2D();
        EndTextureMode();

        ClearBackground(Color{4, 7, 12, 255});
        float sw = (float)GetScreenWidth();
        float sh = (float)GetScreenHeight();
        float scale = std::min(sw / 800.0f, sh / 600.0f);
        float dw = 800.0f * scale;
        float dh = 600.0f * scale;
        float dx = (sw - dw) * 0.5f;
        float dy = (sh - dh) * 0.5f;
        DrawTexturePro(target.texture,
                       Rectangle{0.0f, 0.0f, (float)target.texture.width, -(float)target.texture.height},
                       Rectangle{dx, dy, dw, dh},
                       Vector2{0.0f, 0.0f}, 0.0f, WHITE);
    }
};
