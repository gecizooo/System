#pragma once
#include <algorithm>
#include <ctime>
#include <sstream>
#include <string>
#include <tuple>
#include <utility>
#include <vector>
#include "PlatformIO.h"

inline std::string FormatSpacedNumber(int value) {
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

inline std::string FormatMoney(int value) {
    return FormatSpacedNumber(value) + " ₩";
}

struct GateQuest {
    std::string code;
    std::string name;
    std::string rank;
    std::string objective;
    int current = 0;
    int target = 1;
    std::string unit = "db";
    bool completed = false;
    int xpReward = 50;
    int statReward = 1;
};

struct AnimeEntry {
    std::string category;
    std::string code;
    std::string title;
    std::string rank;
    std::string status;
    std::string description;
    std::string abilities;
};

struct PlayerEntry {
    std::string category; // FRIEND, ENEMY, NEMESIS, BOT
    std::string name;
    std::string rank;
    int level = 1;
    int bounty = 0;
    std::string status;
    std::string description;
    std::string abilities;
};

struct DungeonEntry {
    std::string code;
    std::string name;
    std::string rank;
    int openOffsetMin = 0; // + már nyitva van X perce, - X perc múlva nyílik
    int durationMin = 60;
    std::string enemies;   // "Név (Rang) xSzám; ..."
    std::string description;
    long long openEpoch = 0;
    long long closeEpoch = 0;
};

struct ItemEntry {
    std::string code;
    std::string name;
    std::string type;
    std::string rarity;
    int price = 0;
    int quantity = 0; // a hátizsákban lévő darabszám
    std::string description;
    std::string effect;
};

struct ClassEntry {
    std::string code;
    std::string name;
    std::string archetype;
    std::string element;
    std::string rarity;
    int requiredLevel = 1;
    int bonus[5] = {0, 0, 0, 0, 0}; // STR, AGI, SEN, VIT, INT
    std::string description;
};

struct PetBot {
    std::string name;
    std::string type;   // PET, BOT, FARM BOT, SPECKÓ
    int taskId = -1;    // -1 = nincs feladat
    long long taskStarted = 0;
    long long taskEnds = 0;
    int cycles = 0;     // befejezett feladatok száma
};

struct ShadowUnit {
    std::string name;
    std::string grade;
    int level = 1;
    std::string source;
};

inline int ParsePlusValue(const std::string& text, const std::string& label, bool allowPercent = false) {
    size_t pos = text.find(label);
    if (pos == std::string::npos) return 0;
    pos += label.size();
    while (pos < text.size() && (text[pos] == ' ' || text[pos] == '+')) pos++;
    int value = 0;
    bool digits = false;
    while (pos < text.size() && text[pos] >= '0' && text[pos] <= '9') {
        value = value * 10 + (text[pos] - '0');
        pos++;
        digits = true;
    }
    if (!digits) return 0;
    if (!allowPercent && pos < text.size() && text[pos] == '%') return 0;
    return value;
}

struct GateResult {
    bool ok = false;
    int xpGained = 0;
    int pointsGained = 0;
    int levelsGained = 0;
    int newLevel = 1;
};

struct SystemState {
    std::string playerName = "SUNG JINWOO";
    int level = 1;
    int xp = 0;
    int statPoints = 0;

    int str = 10;   // Erő
    int agi = 10;   // Ügyesség
    int sen = 10;   // Érzékelés
    int vit = 10;   // Vitalitás
    int intel = 10; // Intelligencia

    std::vector<GateQuest> gates = {
        { "KAPU-01", "E-RANGÚ KAPU",        "E-RANG",   "Goblin felderítők kiirtása",                    0, 10, "db",       false,   40, 1 },
        { "KAPU-02", "D-RANGÚ KAPU",        "D-RANG",   "Vérfarkas falka legyőzése",                     0,  6, "db",       false,   70, 1 },
        { "KAPU-03", "C-RANGÚ KAPU",        "C-RANG",   "Kőgólemek megsemmisítése",                      0,  5, "db",       false,  110, 2 },
        { "KAPU-04", "B-RANGÚ KAPU",        "B-RANG",   "Ork harcosok kiirtása",                         0, 24, "db",       false,  180, 2 },
        { "KAPU-05", "A-RANGÚ KAPU",        "A-RANG",   "Démon őrök legyőzése",                          0,  9, "db",       false,  280, 3 },
        { "KAPU-06", "S-RANGÚ KAPU",        "S-RANG",   "Kamish, a sárkány legyőzése",                   0,  1, "fő",       false,  500, 3 },
        { "KAPU-07", "VÖRÖS KAPU",          "B-RANG",   "Jégtündérek legyőzése és túlélés",              0,  1, "küldetés", false,  350, 3 },
        { "KAPU-08", "AZONNALI DUNGEON",    "E-RANG",   "A kasztváltási küldetés teljesítése",           0,  1, "küldetés", false,  150, 2 },
        { "KAPU-09", "DUPLA KAPU",          "E-RANG",   "Menekülés az Isten szobrától",                  0,  1, "túlélés",  false,  100, 2 },
        { "KAPU-10", "DÉMON KASTÉLY",       "A-RANG",   "A Démon Király legyőzése",                      0,  1, "fő",       false,  450, 3 },
        { "KAPU-11", "JEJU-SZIGET",         "S-RANG",   "A Hangyák Királyának legyőzése",                0,  1, "fő",       false,  700, 4 },
        { "KAPU-12", "A VÉGSŐ CSATA",       "MONARCHA", "Antares, a Pusztítás Monarchájának legyőzése",  0,  1, "fő",       false, 1200, 5 }
    };

    std::vector<AnimeEntry> entries;
    std::vector<PlayerEntry> players;
    std::vector<DungeonEntry> dungeons;
    std::vector<ItemEntry> items;
    int gold = 300000;

    std::vector<ClassEntry> classes;
    int activeClass = -1;

    bool embeddedServerRunning = false;
    int embeddedServerPort = 0;

    std::string equipWeapon, equipArmor, equipAccessory;
    std::vector<ShadowUnit> shadows;

    std::vector<PetBot> pets = {
        {"Árnyékfarkas", "PET", -1, 0, 0, 0},
        {"Bánya Bot", "BOT", -1, 0, 0, 0},
        {"Farm Bot 01", "FARM BOT", -1, 0, 0, 0},
        {"Speckó Őrszem", "SPECKÓ", -1, 0, 0, 0}
    };

    int AddXp(int amount) {
        if (amount <= 0) return 0;
        xp += amount;
        int levels = 0;
        while (xp >= XpToNext()) {
            xp -= XpToNext();
            level++;
            statPoints += 3;
            levels++;
        }
        return levels;
    }

    const ClassEntry* ActiveClass() const {
        if (activeClass >= 0 && activeClass < (int)classes.size()) return &classes[activeClass];
        return nullptr;
    }

    int ClassBonus(int statIndex) const {
        const ClassEntry* c = ActiveClass();
        if (!c || statIndex < 0 || statIndex > 4) return 0;
        return c->bonus[statIndex];
    }

    struct EquipBonuses {
        int attack = 0, defense = 0, hp = 0, mp = 0;
        int str = 0, agi = 0, sen = 0, vit = 0, intel = 0;
        int crit = 0, speed = 0;
    };

    EquipBonuses ActiveEquipBonuses() const {
        EquipBonuses b;
        const std::string codes[3] = {equipWeapon, equipArmor, equipAccessory};
        for (const auto& code : codes) {
            if (code.empty()) continue;
            const ItemEntry* it = nullptr;
            for (const auto& x : items) {
                if (x.code == code) { it = &x; break; }
            }
            if (!it) continue;
            b.attack += ParsePlusValue(it->effect, "Támadás +");
            b.defense += ParsePlusValue(it->effect, "Védelem +");
            b.hp += ParsePlusValue(it->effect, "Életerő +");
            b.mp += ParsePlusValue(it->effect, "Mana +");
            b.str += ParsePlusValue(it->effect, "Erő +");
            b.agi += ParsePlusValue(it->effect, "Ügyesség +");
            b.sen += ParsePlusValue(it->effect, "Érzékelés +");
            b.vit += ParsePlusValue(it->effect, "Vitalitás +");
            b.intel += ParsePlusValue(it->effect, "Intelligencia +");
            b.crit += ParsePlusValue(it->effect, "Kritikus esély +", true);
            b.speed += ParsePlusValue(it->effect, "Sebesség +");
        }
        return b;
    }

    static int ShadowGradePower(const std::string& grade) {
        if (grade == "E-rang") return 20;
        if (grade == "D-rang") return 40;
        if (grade == "C-rang") return 70;
        if (grade == "B-rang") return 110;
        if (grade == "A-rang") return 170;
        if (grade == "S-rang") return 260;
        if (grade == "MONARCHA") return 400;
        return 20;
    }

    int ShadowPower() const {
        int total = 0;
        for (const auto& s : shadows) total += ShadowGradePower(s.grade) * s.level;
        return total;
    }

    int EffStr() const { return str + ClassBonus(0) + ActiveEquipBonuses().str; }
    int EffAgi() const { return agi + ClassBonus(1) + ActiveEquipBonuses().agi; }
    int EffSen() const { return sen + ClassBonus(2) + ActiveEquipBonuses().sen; }
    int EffVit() const { return vit + ClassBonus(3) + ActiveEquipBonuses().vit; }
    int EffInt() const { return intel + ClassBonus(4) + ActiveEquipBonuses().intel; }

    int XpToNext() const { return 100 + (level - 1) * 50; }

    int TotalBounty() const {
        int total = 0;
        for (const auto& p : players) {
            if (p.category == "ENEMY" || p.category == "NEMESIS") total += p.bounty;
        }
        return total;
    }

    std::string RankTitle() const {
        if (level >= 12) return "ÁRNYÉK MONARCHA";
        if (level >= 10) return "NEMZETI SZINTŰ VADÁSZ";
        if (level >= 8)  return "S-RANGÚ VADÁSZ";
        if (level >= 6)  return "A-RANGÚ VADÁSZ";
        if (level >= 4)  return "B-RANGÚ VADÁSZ";
        if (level >= 3)  return "C-RANGÚ VADÁSZ";
        if (level >= 2)  return "D-RANGÚ VADÁSZ";
        return "E-RANGÚ VADÁSZ";
    }

    int MaxHp() const { return 100 + EffVit() * 20 + level * 15 + ActiveEquipBonuses().hp; }
    int MaxMp() const { return 50 + EffInt() * 15 + level * 10 + ActiveEquipBonuses().mp; }
    int Attack() const { return 10 + EffStr() * 3 + level * 2 + ActiveEquipBonuses().attack + ShadowPower() / 10; }
    int Defense() const { return 5 + EffVit() * 2 + level + ActiveEquipBonuses().defense + ShadowPower() / 20; }
    int Speed() const { return 10 + EffAgi() * 2 + ActiveEquipBonuses().speed; }
    int CritChance() const { return 5 + EffSen() / 2 + ActiveEquipBonuses().crit; }
    int ManaRegen() const { return 3 + EffInt() + ActiveEquipBonuses().mp / 50; }

    int CompletedGates() const {
        int n = 0;
        for (const auto& g : gates) if (g.completed) n++;
        return n;
    }

    bool LoadEntries(const std::string& filename) {
        std::string data = ReadTextFile(filename);
        if (data.empty()) return false;
        entries.clear();
        std::istringstream in(data);
        std::string line;
        while (std::getline(in, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty()) continue;

            std::vector<std::string> fields;
            size_t start = 0;
            while (true) {
                size_t pos = line.find('\t', start);
                if (pos == std::string::npos) {
                    fields.push_back(line.substr(start));
                    break;
                }
                fields.push_back(line.substr(start, pos - start));
                start = pos + 1;
            }
            if (fields.size() < 7) continue;

            AnimeEntry e;
            e.category = fields[0];
            e.code = fields[1];
            e.title = fields[2];
            e.rank = fields[3];
            e.status = fields[4];
            e.description = fields[5];
            e.abilities = fields[6];
            entries.push_back(std::move(e));
        }
        return !entries.empty();
    }

    static std::string TrimCopy(const std::string& s) {
        size_t a = 0, b = s.size();
        while (a < b && (s[a] == ' ' || s[a] == '\t')) a++;
        while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\r')) b--;
        return s.substr(a, b - a);
    }

    // Az anime_manga_1000.txt formátumát olvassa:
    // "   1. Dragon Ball (1986) — Manga: Dragon Ball (Akira Toriyama)"
    // A bejegyzéseket a meglévő adatbázis (entries) végére fűzi.
    bool LoadAnimeMangaList(const std::string& filename) {
        std::string data = ReadTextFile(filename);
        if (data.empty()) return false;
        int loaded = 0;
        std::istringstream in(data);
        std::string line;
        const std::string sepToken = " — Manga: ";
        while (std::getline(in, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            size_t p = 0;
            while (p < line.size() && (line[p] == ' ' || line[p] == '\t')) p++;
            size_t digitsStart = p;
            while (p < line.size() && line[p] >= '0' && line[p] <= '9') p++;
            if (p == digitsStart || p >= line.size() || line[p] != '.') continue;

            int number = 0;
            try {
                number = std::stoi(line.substr(digitsStart, p - digitsStart));
            } catch (...) {
                continue;
            }
            p++;
            while (p < line.size() && line[p] == ' ') p++;

            size_t sep = line.find(sepToken, p);
            if (sep == std::string::npos) continue;
            std::string head = TrimCopy(line.substr(p, sep - p));
            std::string source = TrimCopy(line.substr(sep + sepToken.size()));
            if (head.size() < 7) continue;

            size_t open = head.rfind(" (");
            if (open == std::string::npos) continue;
            std::string yearPart = TrimCopy(head.substr(open + 1));
            if (yearPart.size() != 6 || yearPart.front() != '(' || yearPart.back() != ')') continue;
            std::string year = yearPart.substr(1, 4);
            bool numericYear = true;
            for (char c : year) {
                if (c < '0' || c > '9') { numericYear = false; break; }
            }
            if (!numericYear) continue;
            std::string title = TrimCopy(head.substr(0, open));
            if (title.empty()) continue;

            AnimeEntry e;
            std::string num = std::to_string(number);
            while (num.size() < 4) num = "0" + num;
            e.code = "AN-" + num;
            e.title = title;
            e.rank = year;
            if (source.rfind("nincs", 0) == 0) {
                if (source.find("eredeti anime") != std::string::npos) {
                    e.category = "ANIMÉK – EREDETI";
                    e.status = "Eredeti anime";
                } else {
                    e.category = "ANIMÉK – EGYÉB FORRÁS";
                    e.status = "Egyéb forrás";
                }
            } else {
                e.category = "ANIMÉK – MANGA ALAPÚ";
                e.status = "Manga alapú";
            }
            e.description = "Manga: " + source;
            e.abilities.clear();
            entries.push_back(std::move(e));
            loaded++;
        }
        return loaded > 0;
    }

    bool LoadPlayers(const std::string& filename) {
        std::string data = ReadTextFile(filename);
        if (data.empty()) return false;
        players.clear();
        std::istringstream in(data);
        std::string line;
        while (std::getline(in, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty()) continue;

            std::vector<std::string> fields;
            size_t start = 0;
            while (true) {
                size_t pos = line.find('\t', start);
                if (pos == std::string::npos) {
                    fields.push_back(line.substr(start));
                    break;
                }
                fields.push_back(line.substr(start, pos - start));
                start = pos + 1;
            }
            if (fields.size() < 8) continue;

            PlayerEntry p;
            p.category = fields[0];
            p.name = fields[1];
            p.rank = fields[2];
            try {
                p.level = std::stoi(fields[3]);
                p.bounty = std::stoi(fields[4]);
            } catch (...) {
                continue;
            }
            p.status = fields[5];
            p.description = fields[6];
            p.abilities = fields[7];
            players.push_back(std::move(p));
        }
        return !players.empty();
    }

    bool LoadDungeons(const std::string& filename) {
        std::string data = ReadTextFile(filename);
        if (data.empty()) return false;
        dungeons.clear();
        long long baseNow = (long long)std::time(nullptr);
        std::istringstream in(data);
        std::string line;
        while (std::getline(in, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty()) continue;

            std::vector<std::string> fields;
            size_t start = 0;
            while (true) {
                size_t pos = line.find('\t', start);
                if (pos == std::string::npos) {
                    fields.push_back(line.substr(start));
                    break;
                }
                fields.push_back(line.substr(start, pos - start));
                start = pos + 1;
            }
            if (fields.size() < 7) continue;

            DungeonEntry d;
            d.code = fields[0];
            d.name = fields[1];
            d.rank = fields[2];
            try {
                d.openOffsetMin = std::stoi(fields[3]);
                d.durationMin = std::stoi(fields[4]);
            } catch (...) {
                continue;
            }
            if (d.durationMin <= 0) continue;
            d.enemies = fields[5];
            d.description = fields[6];
            d.openEpoch = baseNow - (long long)d.openOffsetMin * 60;
            d.closeEpoch = d.openEpoch + (long long)d.durationMin * 60;
            dungeons.push_back(std::move(d));
        }
        return !dungeons.empty();
    }

    bool SaveDungeons(const std::string& filename) const {
        std::ostringstream out;
        for (const auto& d : dungeons) {
            out << d.code << '\t' << d.name << '\t' << d.rank << '\t'
                << d.openOffsetMin << '\t' << d.durationMin << '\t'
                << d.enemies << '\t' << d.description << '\n';
        }
        return WriteTextFile(filename, out.str());
    }

    bool LoadItems(const std::string& filename) {
        std::string data = ReadTextFile(filename);
        if (data.empty()) return false;
        items.clear();
        std::istringstream in(data);
        std::string line;
        while (std::getline(in, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty()) continue;
            std::vector<std::string> fields;
            size_t start = 0;
            while (true) {
                size_t pos = line.find('\t', start);
                if (pos == std::string::npos) {
                    fields.push_back(line.substr(start));
                    break;
                }
                fields.push_back(line.substr(start, pos - start));
                start = pos + 1;
            }
            if (fields.size() < 8) continue;
            ItemEntry it;
            it.code = fields[0];
            it.name = fields[1];
            it.type = fields[2];
            it.rarity = fields[3];
            try {
                it.price = std::stoi(fields[4]);
                it.quantity = std::stoi(fields[5]);
            } catch (...) {
                continue;
            }
            if (it.price < 0 || it.quantity < 0) continue;
            it.description = fields[6];
            it.effect = fields[7];
            items.push_back(std::move(it));
        }
        return !items.empty();
    }

    bool BuyItem(int index, std::string& message) {
        if (index < 0 || index >= (int)items.size()) return false;
        ItemEntry& it = items[index];
        if (gold < it.price) {
            message = "NINCS ELÉG EGYENLEG: " + it.name + " ára " + FormatMoney(it.price) + "!";
            return false;
        }
        gold -= it.price;
        it.quantity++;
        message = "MEGVÉVE: " + it.name + "  (-" + FormatMoney(it.price) + ")";
        return true;
    }

    bool SellItem(int index, std::string& message) {
        if (index < 0 || index >= (int)items.size()) return false;
        ItemEntry& it = items[index];
        if (it.quantity <= 0) {
            message = "NINCS ELADHATÓ TÁRGY A HÁTIZSÁKBAN!";
            return false;
        }
        it.quantity--;
        gold += it.price;
        message = "ELADVA: " + it.name + "  (+" + FormatMoney(it.price) + ")";
        return true;
    }

    bool TradeItem(int inventoryIndex, int marketIndex, std::string& message) {
        if (inventoryIndex < 0 || inventoryIndex >= (int)items.size() ||
            marketIndex < 0 || marketIndex >= (int)items.size()) return false;
        if (inventoryIndex == marketIndex) {
            message = "UGYANAZ A TÁRGY, NINCS MIT CSERÉLNI!";
            return false;
        }
        ItemEntry& give = items[inventoryIndex];
        ItemEntry& get = items[marketIndex];
        if (give.quantity <= 0) {
            message = "A KIVÁLASZTOTT TÁRGY NINCS A HÁTIZSÁKBAN!";
            return false;
        }
        int diff = get.price - give.price;
        if (diff > 0 && gold < diff) {
            message = "NINCS ELÉG EGYENLEG A CSERÉHEZ (hiány: " + FormatMoney(diff - gold) + ")!";
            return false;
        }
        gold -= diff;
        give.quantity--;
        get.quantity++;
        message = "CSERE: " + give.name + " -> " + get.name;
        if (diff > 0) message += "  (+" + FormatMoney(diff) + " befizetve)";
        else if (diff < 0) message += "  (+" + FormatMoney(-diff) + " visszatérítés)";
        else message += "  (egyenértékű csere)";
        return true;
    }

    bool LoadClasses(const std::string& filename) {
        std::string data = ReadTextFile(filename);
        if (data.empty()) return false;
        classes.clear();
        std::istringstream in(data);
        std::string line;
        while (std::getline(in, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty()) continue;
            std::vector<std::string> fields;
            size_t start = 0;
            while (true) {
                size_t pos = line.find('\t', start);
                if (pos == std::string::npos) {
                    fields.push_back(line.substr(start));
                    break;
                }
                fields.push_back(line.substr(start, pos - start));
                start = pos + 1;
            }
            if (fields.size() < 12) continue;
            ClassEntry c;
            c.code = fields[0];
            c.name = fields[1];
            c.archetype = fields[2];
            c.element = fields[3];
            c.rarity = fields[4];
            try {
                c.requiredLevel = std::stoi(fields[5]);
                for (int i = 0; i < 5; i++) c.bonus[i] = std::stoi(fields[6 + i]);
            } catch (...) {
                continue;
            }
            if (c.requiredLevel < 1) continue;
            c.description = fields[11];
            classes.push_back(std::move(c));
        }
        return !classes.empty();
    }

    bool SelectClass(int index) {
        if (index < 0 || index >= (int)classes.size()) return false;
        if (level < classes[index].requiredLevel) return false;
        activeClass = index;
        return true;
    }

    bool SelectClassName(const std::string& name) {
        for (int i = 0; i < (int)classes.size(); i++) {
            if (classes[i].name == name) {
                activeClass = i;
                return true;
            }
        }
        return false;
    }

    GateResult CompleteGate(int index) {
        GateResult res;
        if (index < 0 || index >= (int)gates.size()) return res;

        GateQuest& g = gates[index];
        if (g.completed) return res;

        g.current = g.target;
        g.completed = true;

        res.ok = true;
        res.xpGained = g.xpReward;
        res.pointsGained = g.statReward;
        xp += g.xpReward;
        statPoints += g.statReward;

        while (xp >= XpToNext()) {
            xp -= XpToNext();
            level++;
            statPoints += 3;
            res.pointsGained += 3;
            res.levelsGained++;
        }
        res.newLevel = level;
        return res;
    }

    bool SaveGame(const std::string& filename) const {
        std::ostringstream out;
        out << "VER\t1\n";
        out << "LEVEL\t" << level << "\n";
        out << "XP\t" << xp << "\n";
        out << "POINTS\t" << statPoints << "\n";
        out << "STATS\t" << str << '\t' << agi << '\t' << sen << '\t' << vit << '\t' << intel << "\n";
        out << "GOLD\t" << gold << "\n";
        std::string cls;
        if (activeClass >= 0 && activeClass < (int)classes.size()) cls = classes[activeClass].name;
        out << "CLASS\t" << cls << "\n";
        out << "EQUIP\t" << equipWeapon << '\t' << equipArmor << '\t' << equipAccessory << "\n";
        for (const auto& g : gates) {
            out << "GATE\t" << g.code << '\t' << g.current << '\t' << (g.completed ? 1 : 0) << "\n";
        }
        for (const auto& it : items) {
            if (it.quantity > 0) out << "ITEM\t" << it.code << '\t' << it.quantity << "\n";
        }
        for (const auto& p : pets) {
            out << "PET\t" << p.name << '\t' << p.type << '\t' << p.taskId << '\t'
                << p.taskStarted << '\t' << p.taskEnds << '\t' << p.cycles << "\n";
        }
        for (const auto& s : shadows) {
            out << "SHADOW\t" << s.name << '\t' << s.grade << '\t' << s.level << '\t' << s.source << "\n";
        }
        return WriteTextFile(filename, out.str());
    }

    bool LoadGame(const std::string& filename) {
        std::string data = ReadTextFile(filename);
        if (data.empty()) return false;
        std::istringstream in(data);
        std::string line;
        bool valid = false;
        int nLevel = 1, nXp = 0, nPoints = 0, nGold = 300000;
        int nStats[5] = {10, 10, 10, 10, 10};
        std::string nClass, nEquip[3];
        std::vector<std::tuple<std::string, int, int>> savedGates;
        std::vector<std::pair<std::string, int>> savedItems;
        std::vector<PetBot> savedPets;
        std::vector<ShadowUnit> savedShadows;
        while (std::getline(in, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty()) continue;
            std::vector<std::string> f;
            size_t start = 0;
            while (true) {
                size_t pos = line.find('\t', start);
                if (pos == std::string::npos) {
                    f.push_back(line.substr(start));
                    break;
                }
                f.push_back(line.substr(start, pos - start));
                start = pos + 1;
            }
            if (f.empty()) continue;
            try {
                if (f[0] == "VER") valid = true;
                else if (f[0] == "LEVEL" && f.size() >= 2) nLevel = std::stoi(f[1]);
                else if (f[0] == "XP" && f.size() >= 2) nXp = std::stoi(f[1]);
                else if (f[0] == "POINTS" && f.size() >= 2) nPoints = std::stoi(f[1]);
                else if (f[0] == "STATS" && f.size() >= 6) {
                    for (int i = 0; i < 5; i++) nStats[i] = std::stoi(f[1 + i]);
                } else if (f[0] == "GOLD" && f.size() >= 2) nGold = std::stoi(f[1]);
                else if (f[0] == "CLASS" && f.size() >= 2) nClass = f[1];
                else if (f[0] == "EQUIP" && f.size() >= 4) {
                    nEquip[0] = f[1];
                    nEquip[1] = f[2];
                    nEquip[2] = f[3];
                } else if (f[0] == "GATE" && f.size() >= 4) {
                    savedGates.push_back({f[1], std::stoi(f[2]), std::stoi(f[3])});
                } else if (f[0] == "ITEM" && f.size() >= 3) {
                    savedItems.push_back({f[1], std::stoi(f[2])});
                } else if (f[0] == "PET" && f.size() >= 7) {
                    PetBot p;
                    p.name = f[1];
                    p.type = f[2];
                    p.taskId = std::stoi(f[3]);
                    p.taskStarted = std::stoll(f[4]);
                    p.taskEnds = std::stoll(f[5]);
                    p.cycles = std::stoi(f[6]);
                    savedPets.push_back(p);
                } else if (f[0] == "SHADOW" && f.size() >= 5) {
                    ShadowUnit s;
                    s.name = f[1];
                    s.grade = f[2];
                    s.level = std::stoi(f[3]);
                    s.source = f[4];
                    savedShadows.push_back(s);
                }
            } catch (...) {
                continue;
            }
        }
        if (!valid) return false;
        level = std::max(1, nLevel);
        xp = std::max(0, nXp);
        statPoints = std::max(0, nPoints);
        for (int i = 0; i < 5; i++) {
            if (nStats[i] < 1) nStats[i] = 1;
        }
        str = nStats[0];
        agi = nStats[1];
        sen = nStats[2];
        vit = nStats[3];
        intel = nStats[4];
        gold = std::max(0, nGold);
        activeClass = -1;
        if (!nClass.empty()) SelectClassName(nClass);
        equipWeapon = nEquip[0];
        equipArmor = nEquip[1];
        equipAccessory = nEquip[2];
        for (const auto& gs : savedGates) {
            for (auto& g : gates) {
                if (g.code == std::get<0>(gs)) {
                    g.current = std::get<1>(gs);
                    g.completed = (std::get<2>(gs) != 0);
                    break;
                }
            }
        }
        for (auto& it : items) it.quantity = 0;
        for (const auto& si : savedItems) {
            for (auto& it : items) {
                if (it.code == si.first) {
                    it.quantity = std::max(0, si.second);
                    break;
                }
            }
        }
        pets = savedPets;
        shadows = savedShadows;
        return true;
    }

    void AllocateStat(int statIndex) {
        if (statPoints <= 0) return;
        switch (statIndex) {
            case 0: str++; break;
            case 1: agi++; break;
            case 2: sen++; break;
            case 3: vit++; break;
            case 4: intel++; break;
            default: return;
        }
        statPoints--;
    }
};
