#pragma once
#include "PlatformIO.h"
#include "AnimeData.h"
#include "TradeClient.h"
#include <algorithm>
#include <atomic>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <mutex>
#include <netinet/in.h>
#include <sstream>
#include <string>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <thread>
#include <unistd.h>
#include <unordered_map>
#include <vector>

// Beépített HTTP szerver: az Online Piac / Lobbi API és a weboldal
// az alkalmazáson belül fut, külön Python folyamat nélkül.
// Alapértelmezett port: 8080 (ha foglalt, 8081..8089).
struct EmbeddedServer {
    struct Listing {
        int id = 0;
        std::string seller, haveCode, wantCode, status = "active", createdAt, acceptedBy, acceptedAt;
        int haveQty = 1, wantQty = 1;
    };
    struct Claim {
        int id = 0, qty = 1, fromListing = 0;
        std::string user, itemCode, status = "pending", createdAt;
    };
    struct Lobby {
        int id = 0;
        std::string name, leader, createdAt;
        std::vector<std::string> members;
    };
    struct Invite {
        int id = 0, lobbyId = 0;
        std::string lobbyName, from, to, status = "pending", createdAt;
    };
    struct Duel {
        int id = 0;
        std::string from, to, status = "pending", createdAt;
        int fromLevel = 1, fromAttack = 0, fromDefense = 0, fromHp = 0, fromSpeed = 0, fromCrit = 0;
        std::string fromClass;
        int toLevel = 1, toAttack = 0, toDefense = 0, toHp = 0, toSpeed = 0, toCrit = 0;
        std::string toClass, winner, resolvedAt;
        int fromScore = 0, toScore = 0;
    };

    std::mutex mtx;
    std::unordered_map<std::string, std::string> itemNames;
    std::vector<Listing> listings;
    std::vector<Claim> claims;
    std::vector<Lobby> lobbies;
    std::vector<Invite> invites;
    std::vector<Duel> duels;
    int nextListingId = 1, nextClaimId = 1, nextLobbyId = 1, nextInviteId = 1, nextDuelId = 1;

    int port = 0;
    int listenFd = -1;
    std::atomic<bool> running{false};
    std::thread acceptThread;

    bool IsRunning() const { return running.load(); }

    bool Start(int preferredPort = 8080) {
        if (running.load()) return true;
        LoadItemCatalog();
        LoadDb();
        for (int p = preferredPort; p < preferredPort + 20; p++) {
            int fd = socket(AF_INET, SOCK_STREAM, 0);
            if (fd < 0) continue;
            int yes = 1;
            setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));
            struct sockaddr_in addr{};
            addr.sin_family = AF_INET;
            addr.sin_addr.s_addr = htonl(INADDR_ANY);
            addr.sin_port = htons((uint16_t)p);
            if (bind(fd, (struct sockaddr*)&addr, sizeof(addr)) == 0 && listen(fd, 16) == 0) {
                listenFd = fd;
                port = p;
                running.store(true);
                acceptThread = std::thread([this]() { AcceptLoop(); });
                return true;
            }
            ::close(fd);
        }
        return false;
    }

    void Stop() {
        if (!running.exchange(false)) return;
        if (listenFd >= 0) {
            shutdown(listenFd, SHUT_RDWR);
            ::close(listenFd);
            listenFd = -1;
        }
        if (acceptThread.joinable()) acceptThread.join();
    }

    ~EmbeddedServer() { Stop(); }

private:
    static std::string NowIso() {
        std::time_t t = std::time(nullptr);
        std::tm* tm = std::localtime(&t);
        if (!tm) return "";
        char buf[32];
        std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tm);
        return std::string(buf);
    }

    static std::string Esc(const std::string& s) {
        std::string out;
        for (char c : s) {
            switch (c) {
                case '"': out += "\\\""; break;
                case '\\': out += "\\\\"; break;
                case '\n': out += "\\n"; break;
                case '\r': out += "\\r"; break;
                case '\t': out += "\\t"; break;
                default:
                    if ((unsigned char)c < 0x20) out += ' ';
                    else out += c;
                    break;
            }
        }
        return out;
    }

    static std::string Q(const std::string& s) { return "\"" + Esc(s) + "\""; }

    static bool ValidText(const std::string& s, size_t maxLen = 32) {
        if (s.empty() || s.size() > maxLen) return false;
        for (unsigned char c : s) {
            if (c < 0x20) return false;
        }
        return true;
    }

    static bool ValidQty(int q) { return q >= 1 && q <= 99; }

    static std::vector<std::string> SplitFields(const std::string& line) {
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
        return fields;
    }

    static std::string ServerUrlDecode(const std::string& s) {
        std::string out;
        for (size_t i = 0; i < s.size(); i++) {
            char c = s[i];
            if (c == '+') {
                out += ' ';
            } else if (c == '%' && i + 2 < s.size() && std::isxdigit((unsigned char)s[i + 1]) &&
                       std::isxdigit((unsigned char)s[i + 2])) {
                auto hex = [](char h) -> int {
                    if (h >= '0' && h <= '9') return h - '0';
                    if (h >= 'a' && h <= 'f') return h - 'a' + 10;
                    return h - 'A' + 10;
                };
                out += (char)((hex(s[i + 1]) << 4) | hex(s[i + 2]));
                i += 2;
            } else {
                out += c;
            }
        }
        return out;
    }

    static std::string QueryParam(const std::string& query, const std::string& key) {
        size_t start = 0;
        while (start <= query.size()) {
            size_t amp = query.find('&', start);
            std::string part = (amp == std::string::npos) ? query.substr(start) : query.substr(start, amp - start);
            size_t eq = part.find('=');
            if (eq != std::string::npos) {
                std::string k = part.substr(0, eq);
                if (k == key) return ServerUrlDecode(part.substr(eq + 1));
            }
            if (amp == std::string::npos) break;
            start = amp + 1;
        }
        return "";
    }

    std::string ItemName(const std::string& code) const {
        auto it = itemNames.find(code);
        return (it == itemNames.end()) ? code : it->second;
    }

    void LoadItemCatalog() {
        itemNames.clear();
        std::string data = ReadTextFile("items.tsv");
        std::istringstream in(data);
        std::string line;
        while (std::getline(in, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty()) continue;
            auto f = SplitFields(line);
            if (f.size() >= 2) itemNames[f[0]] = f[1];
        }
    }

    // ------------------------------------------------------------- perzisztencia
    void LoadDb() {
        listings.clear();
        claims.clear();
        lobbies.clear();
        invites.clear();
        duels.clear();
        nextListingId = nextClaimId = nextLobbyId = nextInviteId = nextDuelId = 1;
        std::string data = ReadTextFile("embedded_server_db.txt");
        std::istringstream in(data);
        std::string line;
        while (std::getline(in, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty()) continue;
            auto f = SplitFields(line);
            if (f.empty()) continue;
            try {
                if (f[0] == "IDX" && f.size() >= 5) {
                    nextListingId = std::stoi(f[1]);
                    nextClaimId = std::stoi(f[2]);
                    nextLobbyId = std::stoi(f[3]);
                    nextInviteId = std::stoi(f[4]);
                    if (f.size() >= 6) nextDuelId = std::stoi(f[5]);
                } else if (f[0] == "D" && f.size() >= 24) {
                    Duel d;
                    d.id = std::stoi(f[1]);
                    d.from = f[2]; d.to = f[3]; d.status = f[4]; d.createdAt = f[5];
                    d.fromLevel = std::stoi(f[6]); d.fromClass = f[7];
                    d.fromAttack = std::stoi(f[8]); d.fromDefense = std::stoi(f[9]);
                    d.fromHp = std::stoi(f[10]); d.fromSpeed = std::stoi(f[11]); d.fromCrit = std::stoi(f[12]);
                    d.toLevel = std::stoi(f[13]); d.toClass = f[14];
                    d.toAttack = std::stoi(f[15]); d.toDefense = std::stoi(f[16]);
                    d.toHp = std::stoi(f[17]); d.toSpeed = std::stoi(f[18]); d.toCrit = std::stoi(f[19]);
                    d.winner = f[20]; d.fromScore = std::stoi(f[21]); d.toScore = std::stoi(f[22]);
                    d.resolvedAt = f[23];
                    duels.push_back(d);
                } else if (f[0] == "L" && f.size() >= 11) {
                    Listing l;
                    l.id = std::stoi(f[1]);
                    l.seller = f[2];
                    l.haveCode = f[3];
                    l.haveQty = std::stoi(f[4]);
                    l.wantCode = f[5];
                    l.wantQty = std::stoi(f[6]);
                    l.status = f[7];
                    l.createdAt = f[8];
                    l.acceptedBy = f[9];
                    l.acceptedAt = f[10];
                    listings.push_back(l);
                } else if (f[0] == "C" && f.size() >= 8) {
                    Claim c;
                    c.id = std::stoi(f[1]);
                    c.user = f[2];
                    c.itemCode = f[3];
                    c.qty = std::stoi(f[4]);
                    c.fromListing = std::stoi(f[5]);
                    c.status = f[6];
                    c.createdAt = f[7];
                    claims.push_back(c);
                } else if (f[0] == "B" && f.size() >= 5) {
                    Lobby b;
                    b.id = std::stoi(f[1]);
                    b.name = f[2];
                    b.leader = f[3];
                    b.createdAt = f[4];
                    lobbies.push_back(b);
                } else if (f[0] == "M" && f.size() >= 3) {
                    int lid = std::stoi(f[1]);
                    for (auto& b : lobbies) {
                        if (b.id == lid) { b.members.push_back(f[2]); break; }
                    }
                } else if (f[0] == "I" && f.size() >= 8) {
                    Invite v;
                    v.id = std::stoi(f[1]);
                    v.lobbyId = std::stoi(f[2]);
                    v.lobbyName = f[3];
                    v.from = f[4];
                    v.to = f[5];
                    v.status = f[6];
                    v.createdAt = f[7];
                    invites.push_back(v);
                }
            } catch (...) {
                continue;
            }
        }
    }

    void SaveDb() const {
        std::ostringstream out;
        out << "IDX\t" << nextListingId << '\t' << nextClaimId << '\t' << nextLobbyId << '\t'
            << nextInviteId << '\t' << nextDuelId << '\n';
        for (const auto& l : listings) {
            out << "L\t" << l.id << '\t' << l.seller << '\t' << l.haveCode << '\t' << l.haveQty << '\t'
                << l.wantCode << '\t' << l.wantQty << '\t' << l.status << '\t' << l.createdAt << '\t'
                << l.acceptedBy << '\t' << l.acceptedAt << '\n';
        }
        for (const auto& c : claims) {
            out << "C\t" << c.id << '\t' << c.user << '\t' << c.itemCode << '\t' << c.qty << '\t'
                << c.fromListing << '\t' << c.status << '\t' << c.createdAt << '\n';
        }
        for (const auto& b : lobbies) {
            out << "B\t" << b.id << '\t' << b.name << '\t' << b.leader << '\t' << b.createdAt << '\n';
            for (const auto& m : b.members) {
                out << "M\t" << b.id << '\t' << m << '\n';
            }
        }
        for (const auto& v : invites) {
            out << "I\t" << v.id << '\t' << v.lobbyId << '\t' << v.lobbyName << '\t' << v.from << '\t'
                << v.to << '\t' << v.status << '\t' << v.createdAt << '\n';
        }
        for (const auto& d : duels) {
            out << "D\t" << d.id << '\t' << d.from << '\t' << d.to << '\t' << d.status << '\t' << d.createdAt << '\t'
                << d.fromLevel << '\t' << d.fromClass << '\t' << d.fromAttack << '\t' << d.fromDefense << '\t'
                << d.fromHp << '\t' << d.fromSpeed << '\t' << d.fromCrit << '\t'
                << d.toLevel << '\t' << d.toClass << '\t' << d.toAttack << '\t' << d.toDefense << '\t'
                << d.toHp << '\t' << d.toSpeed << '\t' << d.toCrit << '\t'
                << d.winner << '\t' << d.fromScore << '\t' << d.toScore << '\t' << d.resolvedAt << '\n';
        }
        WriteTextFile("embedded_server_db.txt", out.str());
    }

    // ---------------------------------------------------------------- JSON kiírás
    std::string ListingJson(const Listing& l) const {
        std::ostringstream o;
        o << "{\"id\":" << l.id
          << ",\"seller\":" << Q(l.seller)
          << ",\"have_code\":" << Q(l.haveCode)
          << ",\"have_name\":" << Q(ItemName(l.haveCode))
          << ",\"have_qty\":" << l.haveQty
          << ",\"want_code\":" << Q(l.wantCode)
          << ",\"want_name\":" << Q(ItemName(l.wantCode))
          << ",\"want_qty\":" << l.wantQty
          << ",\"status\":" << Q(l.status)
          << ",\"created_at\":" << Q(l.createdAt)
          << ",\"accepted_by\":" << (l.acceptedBy.empty() ? "null" : Q(l.acceptedBy))
          << ",\"accepted_at\":" << (l.acceptedAt.empty() ? "null" : Q(l.acceptedAt))
          << "}";
        return o.str();
    }

    std::string ClaimJson(const Claim& c) const {
        std::ostringstream o;
        o << "{\"id\":" << c.id
          << ",\"user\":" << Q(c.user)
          << ",\"item_code\":" << Q(c.itemCode)
          << ",\"item_name\":" << Q(ItemName(c.itemCode))
          << ",\"qty\":" << c.qty
          << ",\"from_listing\":" << c.fromListing
          << ",\"status\":" << Q(c.status)
          << ",\"created_at\":" << Q(c.createdAt)
          << "}";
        return o.str();
    }

    std::string LobbyJson(const Lobby& b) const {
        std::ostringstream o;
        o << "{\"id\":" << b.id
          << ",\"name\":" << Q(b.name)
          << ",\"leader\":" << Q(b.leader)
          << ",\"members\":[";
        for (size_t i = 0; i < b.members.size(); i++) {
            if (i > 0) o << ",";
            o << Q(b.members[i]);
        }
        o << "],\"created_at\":" << Q(b.createdAt) << "}";
        return o.str();
    }

    std::string InviteJson(const Invite& v) const {
        std::ostringstream o;
        o << "{\"id\":" << v.id
          << ",\"lobby_id\":" << v.lobbyId
          << ",\"lobby_name\":" << Q(v.lobbyName)
          << ",\"from\":" << Q(v.from)
          << ",\"to\":" << Q(v.to)
          << ",\"status\":" << Q(v.status)
          << ",\"created_at\":" << Q(v.createdAt)
          << "}";
        return o.str();
    }

    std::string DuelJson(const Duel& d) const {
        std::ostringstream o;
        o << "{\"id\":" << d.id
          << ",\"from\":" << Q(d.from)
          << ",\"to\":" << Q(d.to)
          << ",\"status\":" << Q(d.status)
          << ",\"created_at\":" << Q(d.createdAt)
          << ",\"from_level\":" << d.fromLevel
          << ",\"from_class\":" << Q(d.fromClass)
          << ",\"from_attack\":" << d.fromAttack
          << ",\"from_defense\":" << d.fromDefense
          << ",\"from_hp\":" << d.fromHp
          << ",\"from_speed\":" << d.fromSpeed
          << ",\"from_crit\":" << d.fromCrit
          << ",\"to_level\":" << d.toLevel
          << ",\"to_class\":" << Q(d.toClass)
          << ",\"to_attack\":" << d.toAttack
          << ",\"to_defense\":" << d.toDefense
          << ",\"to_hp\":" << d.toHp
          << ",\"to_speed\":" << d.toSpeed
          << ",\"to_crit\":" << d.toCrit
          << ",\"winner\":" << Q(d.winner)
          << ",\"from_score\":" << d.fromScore
          << ",\"to_score\":" << d.toScore
          << ",\"resolved_at\":" << Q(d.resolvedAt)
          << "}";
        return o.str();
    }

    static int DuelScore(int attack, int defense, int hp, int speed, int crit, int level) {
        return attack * 2 + defense + hp / 5 + speed + crit * 3 + level * 10;
    }

    // ------------------------------------------------------------- HTTP segédek
    static void SendResponse(int fd, int status, const char* statusText, const std::string& contentType,
                             const std::string& body) {
        std::ostringstream out;
        out << "HTTP/1.1 " << status << " " << statusText << "\r\n";
        out << "Content-Type: " << contentType << "\r\n";
        out << "Content-Length: " << body.size() << "\r\n";
        out << "Access-Control-Allow-Origin: *\r\n";
        out << "Access-Control-Allow-Methods: GET, POST, OPTIONS\r\n";
        out << "Access-Control-Allow-Headers: Content-Type\r\n";
        out << "Cache-Control: no-store\r\n";
        out << "Connection: close\r\n\r\n";
        out << body;
        std::string data = out.str();
        size_t sent = 0;
        while (sent < data.size()) {
            ssize_t n = send(fd, data.data() + sent, data.size() - sent, MSG_NOSIGNAL);
            if (n <= 0) break;
            sent += (size_t)n;
        }
    }

    static void SendJson(int fd, int status, const std::string& body) {
        const char* text = "OK";
        if (status == 201) text = "Created";
        else if (status == 204) text = "No Content";
        else if (status == 400) text = "Bad Request";
        else if (status == 403) text = "Forbidden";
        else if (status == 404) text = "Not Found";
        else if (status == 405) text = "Method Not Allowed";
        else if (status == 409) text = "Conflict";
        else if (status == 500) text = "Internal Server Error";
        SendResponse(fd, status, text, "application/json; charset=utf-8", body);
    }

    static void SendError(int fd, int status, const std::string& message) {
        SendJson(fd, status, "{\"ok\":false,\"error\":" + Q(message) + "}");
    }

    static std::string IndexHtml() {
        return R"HTML(<!doctype html>
<html lang="hu"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1">
<title>Solo System // Beépített Online Piac</title>
<style>
body{margin:0;background:#060c18;color:#e6ecf5;font-family:system-ui,sans-serif}
.wrap{max-width:1000px;margin:0 auto;padding:28px 18px 60px}
h1{color:#5cbeff;letter-spacing:1px;margin:0 0 4px}
h2{color:#ffcb00;font-size:18px;margin:28px 0 10px}
.sub{color:#879bb9;font-size:13px;margin-bottom:22px}
.box{background:#0a1220;border:1px solid #1d3658;border-radius:8px;padding:14px}
table{width:100%;border-collapse:collapse;font-size:14px}
th,td{text-align:left;padding:8px 10px;border-bottom:1px solid #16294a}
th{color:#5cbeff;font-size:12px;text-transform:uppercase}
.id{color:#ffcb00;font-weight:700}.empty{color:#879bb9;padding:14px 4px}
code{background:#111c30;padding:2px 6px;border-radius:4px;color:#ffd76a}
button{background:#12233c;color:#5cbeff;border:1px solid #5cbeff;border-radius:6px;padding:8px 14px;cursor:pointer;font-weight:700}
button:hover{background:#1b3358}
</style></head><body><div class="wrap">
<h1>SOLO SYSTEM // BEÉPÍTETT ONLINE PIAC</h1>
<div class="sub">Ez a weboldal és API az alkalmazáson belüli beépített szerverről fut.</div>
<h2>Aktív ajánlatok</h2><div class="box"><div id="listings" class="empty">Betöltés...</div>
<p><button onclick="loadAll()">Frissítés</button></p></div>
<h2>Aktív lobbik / klánok</h2><div class="box"><div id="lobbies" class="empty">Betöltés...</div></div>
<h2>API végpontok</h2><div class="box">
<p><code>GET /api/status</code> · <code>GET /api/items</code> · <code>GET /api/listings</code> · <code>POST /api/listings</code></p>
<p><code>POST /api/listings/&lt;id&gt;/accept</code> · <code>POST /api/listings/&lt;id&gt;/cancel</code> · <code>POST /api/claims/collect</code></p>
<p><code>GET /api/lobbies</code> · <code>POST /api/lobbies</code> · <code>POST /api/lobbies/&lt;id&gt;/invite</code> · <code>POST /api/lobbies/&lt;id&gt;/leave</code></p>
<p><code>GET /api/invites?user=név</code> · <code>POST /api/invites/&lt;id&gt;/accept</code> · <code>POST /api/invites/&lt;id&gt;/decline</code></p>
</div></div>
<script>
async function loadListings(){
  const box=document.getElementById('listings');
  try{const r=await fetch('/api/listings');const d=await r.json();const ls=d.listings||[];
    if(!ls.length){box.className='empty';box.textContent='Nincs aktív ajánlat.';return;}
    box.className='';let h='<table><tr><th>#</th><th>Eladó</th><th>Felajánl</th><th>Kér</th><th>Állapot</th><th>Létrehozva</th></tr>';
    for(const l of ls)h+='<tr><td class="id">#'+l.id+'</td><td>'+l.seller+'</td><td>'+l.have_name+' x'+l.have_qty+'</td><td>'+l.want_name+' x'+l.want_qty+'</td><td>'+l.status+'</td><td>'+(l.created_at||'')+'</td></tr>';
    box.innerHTML=h+'</table>';}catch(e){box.className='empty';box.textContent='Hiba az ajánlatok betöltésekor.';}}
async function loadLobbies(){
  const box=document.getElementById('lobbies');
  try{const r=await fetch('/api/lobbies');const d=await r.json();const ls=d.lobbies||[];
    if(!ls.length){box.className='empty';box.textContent='Nincs aktív lobbi / klán.';return;}
    box.className='';let h='<table><tr><th>#</th><th>Klán név</th><th>Vezér</th><th>Tagok</th><th>Létrehozva</th></tr>';
    for(const l of ls)h+='<tr><td class="id">#'+l.id+'</td><td>'+l.name+'</td><td>'+l.leader+'</td><td>'+(l.members||[]).join(', ')+'</td><td>'+(l.created_at||'')+'</td></tr>';
    box.innerHTML=h+'</table>';}catch(e){box.className='empty';box.textContent='Hiba a lobbik betöltésekor.';}}
function loadAll(){loadListings();loadLobbies();}
loadAll();setInterval(loadAll,5000);
</script></body></html>)HTML";
    }

    // --------------------------------------------------------------- végpontok
    void HandleGet(int fd, const std::string& route, const std::string& query) {
        if (route == "/" || route == "/index.html") {
            SendResponse(fd, 200, "OK", "text/html; charset=utf-8", IndexHtml());
            return;
        }
        if (route == "/api/status") {
            std::lock_guard<std::mutex> lock(mtx);
            int active = 0, pending = 0;
            for (const auto& l : listings) if (l.status == "active") active++;
            for (const auto& c : claims) if (c.status == "pending") pending++;
            std::ostringstream o;
            o << "{\"ok\":true,\"server\":\"Solo System Built-in API\",\"time\":" << Q(NowIso())
              << ",\"active_listings\":" << active << ",\"pending_claims\":" << pending << "}";
            SendJson(fd, 200, o.str());
            return;
        }
        if (route == "/api/items") {
            std::lock_guard<std::mutex> lock(mtx);
            std::ostringstream o;
            o << "{\"ok\":true,\"items\":[";
            bool first = true;
            for (const auto& kv : itemNames) {
                if (!first) o << ",";
                first = false;
                o << "{\"code\":" << Q(kv.first) << ",\"name\":" << Q(kv.second) << "}";
            }
            o << "]}";
            SendJson(fd, 200, o.str());
            return;
        }
        if (route == "/api/listings") {
            std::lock_guard<std::mutex> lock(mtx);
            std::ostringstream o;
            o << "{\"ok\":true,\"listings\":[";
            bool first = true;
            for (const auto& l : listings) {
                if (l.status != "active") continue;
                if (!first) o << ",";
                first = false;
                o << ListingJson(l);
            }
            o << "]}";
            SendJson(fd, 200, o.str());
            return;
        }
        if (route == "/api/claims") {
            std::string user = QueryParam(query, "user");
            if (user.empty()) { SendError(fd, 400, "Hiányzó user paraméter"); return; }
            std::lock_guard<std::mutex> lock(mtx);
            std::ostringstream o;
            o << "{\"ok\":true,\"claims\":[";
            bool first = true;
            for (const auto& c : claims) {
                if (c.user != user || c.status != "pending") continue;
                if (!first) o << ",";
                first = false;
                o << ClaimJson(c);
            }
            o << "]}";
            SendJson(fd, 200, o.str());
            return;
        }
        if (route == "/api/duels") {
            std::string user = QueryParam(query, "user");
            if (user.empty()) { SendError(fd, 400, "Hiányzó user paraméter"); return; }
            std::lock_guard<std::mutex> lock(mtx);
            std::ostringstream o;
            o << "{\"ok\":true,\"duels\":[";
            bool first = true;
            for (const auto& d : duels) {
                if (d.status != "pending" || (d.from != user && d.to != user)) continue;
                if (!first) o << ",";
                first = false;
                o << DuelJson(d);
            }
            o << "]}";
            SendJson(fd, 200, o.str());
            return;
        }
        if (route == "/api/duels/results") {
            std::string user = QueryParam(query, "user");
            if (user.empty()) { SendError(fd, 400, "Hiányzó user paraméter"); return; }
            std::lock_guard<std::mutex> lock(mtx);
            std::vector<const Duel*> done;
            for (const auto& d : duels) {
                if (d.status == "accepted" && (d.from == user || d.to == user)) done.push_back(&d);
            }
            std::ostringstream o;
            o << "{\"ok\":true,\"results\":[";
            size_t start = done.size() > 20 ? done.size() - 20 : 0;
            for (size_t i = start; i < done.size(); i++) {
                if (i > start) o << ",";
                o << DuelJson(*done[i]);
            }
            o << "]}";
            SendJson(fd, 200, o.str());
            return;
        }
        if (route == "/api/lobbies") {
            std::lock_guard<std::mutex> lock(mtx);
            std::ostringstream o;
            o << "{\"ok\":true,\"lobbies\":[";
            for (size_t i = 0; i < lobbies.size(); i++) {
                if (i > 0) o << ",";
                o << LobbyJson(lobbies[i]);
            }
            o << "]}";
            SendJson(fd, 200, o.str());
            return;
        }
        if (route == "/api/invites") {
            std::string user = QueryParam(query, "user");
            if (user.empty()) { SendError(fd, 400, "Hiányzó user paraméter"); return; }
            std::lock_guard<std::mutex> lock(mtx);
            std::ostringstream o;
            o << "{\"ok\":true,\"invites\":[";
            bool first = true;
            for (const auto& v : invites) {
                if (v.to != user || v.status != "pending") continue;
                bool lobbyExists = false;
                for (const auto& b : lobbies) if (b.id == v.lobbyId) { lobbyExists = true; break; }
                if (!lobbyExists) continue;
                if (!first) o << ",";
                first = false;
                o << InviteJson(v);
            }
            o << "]}";
            SendJson(fd, 200, o.str());
            return;
        }
        SendError(fd, 404, "Ismeretlen végpont: " + route);
    }

    static bool MatchAction(const std::string& route, const std::string& prefix, const std::string& suffix, int& id) {
        if (route.size() <= prefix.size() + suffix.size()) return false;
        if (route.compare(0, prefix.size(), prefix) != 0) return false;
        if (route.compare(route.size() - suffix.size(), suffix.size(), suffix) != 0) return false;
        std::string mid = route.substr(prefix.size(), route.size() - prefix.size() - suffix.size());
        if (mid.empty()) return false;
        for (char c : mid) if (c < '0' || c > '9') return false;
        try { id = std::stoi(mid); } catch (...) { return false; }
        return true;
    }

    void HandlePost(int fd, const std::string& route, const std::string& body) {
        if (route == "/api/listings") { CreateListing(fd, body); return; }
        int id = 0;
        if (MatchAction(route, "/api/listings/", "/accept", id)) { AcceptListing(fd, id, body); return; }
        if (MatchAction(route, "/api/listings/", "/cancel", id)) { CancelListing(fd, id, body); return; }
        if (route == "/api/claims/collect") { CollectClaims(fd, body); return; }
        if (route == "/api/duels") { CreateDuel(fd, body); return; }
        if (MatchAction(route, "/api/duels/", "/accept", id)) { AcceptDuel(fd, id, body); return; }
        if (MatchAction(route, "/api/duels/", "/decline", id)) { SimpleDuel(fd, id, body, false); return; }
        if (MatchAction(route, "/api/duels/", "/cancel", id)) { SimpleDuel(fd, id, body, true); return; }
        if (route == "/api/lobbies") { CreateLobby(fd, body); return; }
        if (MatchAction(route, "/api/lobbies/", "/invite", id)) { InviteToLobby(fd, id, body); return; }
        if (MatchAction(route, "/api/lobbies/", "/leave", id)) { LeaveLobby(fd, id, body); return; }
        if (MatchAction(route, "/api/invites/", "/accept", id)) { AcceptInvite(fd, id, body); return; }
        if (MatchAction(route, "/api/invites/", "/decline", id)) { DeclineInvite(fd, id, body); return; }
        SendError(fd, 404, "Ismeretlen végpont: " + route);
    }

    // ------------------------------------------------------------ Piac műveletek
    void CreateListing(int fd, const std::string& body) {
        std::string seller = JsonGetString(body, "seller");
        std::string haveCode = JsonGetString(body, "have_code");
        std::string wantCode = JsonGetString(body, "want_code");
        int haveQty = JsonGetInt(body, "have_qty", 1);
        int wantQty = JsonGetInt(body, "want_qty", 1);
        if (!ValidText(seller)) { SendError(fd, 400, "Hibás eladó név"); return; }
        if (!ValidQty(haveQty) || !ValidQty(wantQty)) { SendError(fd, 400, "A mennyiség 1 és 99 között legyen"); return; }
        if (!ValidText(haveCode, 16) || !ValidText(wantCode, 16)) { SendError(fd, 400, "Hiányzó tárgykód"); return; }
        if (!itemNames.empty() && (itemNames.find(haveCode) == itemNames.end() || itemNames.find(wantCode) == itemNames.end())) {
            SendError(fd, 400, "Ismeretlen tárgykód"); return;
        }
        if (haveCode == wantCode) { SendError(fd, 400, "Ugyanazt a tárgyat nem lehet felajánlani"); return; }
        std::lock_guard<std::mutex> lock(mtx);
        Listing l;
        l.id = nextListingId++;
        l.seller = seller;
        l.haveCode = haveCode;
        l.haveQty = haveQty;
        l.wantCode = wantCode;
        l.wantQty = wantQty;
        l.createdAt = NowIso();
        listings.push_back(l);
        SaveDb();
        SendJson(fd, 201, "{\"ok\":true,\"listing\":" + ListingJson(l) + ",\"message\":\"Ajánlat létrehozva\"}");
    }

    void AcceptListing(int fd, int id, const std::string& body) {
        std::string buyer = JsonGetString(body, "buyer");
        if (!ValidText(buyer)) { SendError(fd, 400, "Hibás vevő név"); return; }
        std::lock_guard<std::mutex> lock(mtx);
        Listing* l = nullptr;
        for (auto& x : listings) if (x.id == id) { l = &x; break; }
        if (!l) { SendError(fd, 404, "Nem létező ajánlat"); return; }
        if (l->status != "active") { SendError(fd, 409, "Ez az ajánlat már nem aktív"); return; }
        if (l->seller == buyer) { SendError(fd, 400, "A saját ajánlatodat nem fogadhatod el"); return; }
        l->status = "accepted";
        l->acceptedBy = buyer;
        l->acceptedAt = NowIso();
        Claim c;
        c.id = nextClaimId++;
        c.user = l->seller;
        c.itemCode = l->wantCode;
        c.qty = l->wantQty;
        c.fromListing = l->id;
        c.createdAt = NowIso();
        claims.push_back(c);
        SaveDb();
        SendJson(fd, 200, "{\"ok\":true,\"listing\":" + ListingJson(*l) + ",\"claim\":" + ClaimJson(c) +
                          ",\"message\":\"Csere elfogadva\"}");
    }

    void CancelListing(int fd, int id, const std::string& body) {
        std::string user = JsonGetString(body, "user");
        if (!ValidText(user)) { SendError(fd, 400, "Hibás felhasználónév"); return; }
        std::lock_guard<std::mutex> lock(mtx);
        Listing* l = nullptr;
        for (auto& x : listings) if (x.id == id) { l = &x; break; }
        if (!l) { SendError(fd, 404, "Nem létező ajánlat"); return; }
        if (l->status != "active") { SendError(fd, 409, "Ez az ajánlat már nem aktív"); return; }
        if (l->seller != user) { SendError(fd, 403, "Csak a saját ajánlatodat törölheted"); return; }
        l->status = "cancelled";
        SaveDb();
        SendJson(fd, 200, "{\"ok\":true,\"listing\":" + ListingJson(*l) + ",\"message\":\"Ajánlat törölve\"}");
    }

    void CollectClaims(int fd, const std::string& body) {
        std::string user = JsonGetString(body, "user");
        if (!ValidText(user)) { SendError(fd, 400, "Hibás felhasználónév"); return; }
        std::lock_guard<std::mutex> lock(mtx);
        std::ostringstream o;
        o << "{\"ok\":true,\"claims\":[";
        bool first = true, changed = false;
        for (auto& c : claims) {
            if (c.user != user || c.status != "pending") continue;
            c.status = "collected";
            changed = true;
            if (!first) o << ",";
            first = false;
            o << ClaimJson(c);
        }
        o << "],\"message\":\"Jóváírások begyűjtve\"}";
        if (changed) SaveDb();
        SendJson(fd, 200, o.str());
    }

    // ------------------------------------------------------------- Párbaj műveletek
    void CreateDuel(int fd, const std::string& body) {
        std::string sender = JsonGetString(body, "from");
        std::string target = SystemState::TrimCopy(JsonGetString(body, "to"));
        if (!ValidText(sender) || !ValidText(target)) { SendError(fd, 400, "Hibás kihívó vagy kihívott név"); return; }
        if (sender == target) { SendError(fd, 400, "Saját magadat nem hívhatod ki párbajra"); return; }
        std::lock_guard<std::mutex> lock(mtx);
        for (const auto& d : duels) {
            if (d.status == "pending" &&
                ((d.from == sender && d.to == target) || (d.from == target && d.to == sender))) {
                SendError(fd, 409, "Már van folyamatban lévő párbajkihívás közöttetek");
                return;
            }
        }
        Duel d;
        d.id = nextDuelId++;
        d.from = sender;
        d.to = target;
        d.createdAt = NowIso();
        d.fromLevel = JsonGetInt(body, "from_level", 1);
        d.fromClass = JsonGetString(body, "from_class");
        d.fromAttack = JsonGetInt(body, "from_attack", 0);
        d.fromDefense = JsonGetInt(body, "from_defense", 0);
        d.fromHp = JsonGetInt(body, "from_hp", 0);
        d.fromSpeed = JsonGetInt(body, "from_speed", 0);
        d.fromCrit = JsonGetInt(body, "from_crit", 0);
        duels.push_back(d);
        SaveDb();
        SendJson(fd, 201, "{\"ok\":true,\"duel\":" + DuelJson(d) + ",\"message\":\"Párbajkihívás elküldve\"}");
    }

    void AcceptDuel(int fd, int duelId, const std::string& body) {
        std::string user = JsonGetString(body, "user");
        if (!ValidText(user)) { SendError(fd, 400, "Hibás felhasználónév"); return; }
        std::lock_guard<std::mutex> lock(mtx);
        Duel* d = nullptr;
        for (auto& x : duels) if (x.id == duelId) { d = &x; break; }
        if (!d) { SendError(fd, 404, "Nem létező párbajkihívás"); return; }
        if (d->status != "pending") { SendError(fd, 409, "Ez a párbajkihívás már nem aktív"); return; }
        if (d->to != user) { SendError(fd, 403, "Ez a párbajkihívás nem neked szól"); return; }
        d->toLevel = JsonGetInt(body, "level", 1);
        d->toClass = JsonGetString(body, "class");
        d->toAttack = JsonGetInt(body, "attack", 0);
        d->toDefense = JsonGetInt(body, "defense", 0);
        d->toHp = JsonGetInt(body, "hp", 0);
        d->toSpeed = JsonGetInt(body, "speed", 0);
        d->toCrit = JsonGetInt(body, "crit", 0);
        d->fromScore = DuelScore(d->fromAttack, d->fromDefense, d->fromHp, d->fromSpeed, d->fromCrit, d->fromLevel);
        d->toScore = DuelScore(d->toAttack, d->toDefense, d->toHp, d->toSpeed, d->toCrit, d->toLevel);
        if (d->fromScore > d->toScore) d->winner = d->from;
        else if (d->toScore > d->fromScore) d->winner = d->to;
        else if (d->fromSpeed >= d->toSpeed) d->winner = d->from;
        else d->winner = d->to;
        d->status = "accepted";
        d->resolvedAt = NowIso();
        SaveDb();
        SendJson(fd, 200, "{\"ok\":true,\"duel\":" + DuelJson(*d) + ",\"message\":\"Párbaj lefolyt\"}");
    }

    void SimpleDuel(int fd, int duelId, const std::string& body, bool cancel) {
        std::string user = JsonGetString(body, "user");
        if (!ValidText(user)) { SendError(fd, 400, "Hibás felhasználónév"); return; }
        std::lock_guard<std::mutex> lock(mtx);
        Duel* d = nullptr;
        for (auto& x : duels) if (x.id == duelId) { d = &x; break; }
        if (!d) { SendError(fd, 404, "Nem létező párbajkihívás"); return; }
        if (d->status != "pending") { SendError(fd, 409, "Ez a párbajkihívás már nem aktív"); return; }
        if (!cancel) {
            if (d->to != user) { SendError(fd, 403, "Ezt a kihívást csak a kihívott utasíthatja el"); return; }
            d->status = "declined";
            d->resolvedAt = NowIso();
        } else {
            if (d->from != user) { SendError(fd, 403, "Csak a kihívó vonhatja vissza a kihívást"); return; }
            d->status = "cancelled";
            d->resolvedAt = NowIso();
        }
        SaveDb();
        SendJson(fd, 200, "{\"ok\":true,\"duel\":" + DuelJson(*d) + ",\"message\":" +
                          Q(cancel ? "Párbajkihívás visszavonva" : "Párbajkihívás elutasítva") + "}");
    }

    // ------------------------------------------------------------- Lobbi műveletek
    void CreateLobby(int fd, const std::string& body) {
        std::string name = SystemState::TrimCopy(JsonGetString(body, "name"));
        std::string leader = JsonGetString(body, "leader");
        if (!ValidText(name)) { SendError(fd, 400, "A klán / lobbi név 1-32 karakter legyen"); return; }
        if (!ValidText(leader)) { SendError(fd, 400, "Hibás vezér név"); return; }
        std::lock_guard<std::mutex> lock(mtx);
        std::string lower = name;
        std::transform(lower.begin(), lower.end(), lower.begin(), [](unsigned char c) { return (char)std::tolower(c); });
        for (const auto& b : lobbies) {
            std::string bl = b.name;
            std::transform(bl.begin(), bl.end(), bl.begin(), [](unsigned char c) { return (char)std::tolower(c); });
            if (bl == lower) { SendError(fd, 409, "Már van ilyen nevű lobbi / klán"); return; }
        }
        Lobby b;
        b.id = nextLobbyId++;
        b.name = name;
        b.leader = leader;
        b.createdAt = NowIso();
        b.members.push_back(leader);
        lobbies.push_back(b);
        SaveDb();
        SendJson(fd, 201, "{\"ok\":true,\"lobby\":" + LobbyJson(b) + ",\"message\":\"Lobbi / klán létrehozva\"}");
    }

    void InviteToLobby(int fd, int lobbyId, const std::string& body) {
        std::string sender = JsonGetString(body, "from");
        std::string target = SystemState::TrimCopy(JsonGetString(body, "to"));
        if (!ValidText(sender) || !ValidText(target)) { SendError(fd, 400, "Hibás meghívó vagy meghívott név"); return; }
        if (sender == target) { SendError(fd, 400, "Saját magadat nem hívhatod meg"); return; }
        std::lock_guard<std::mutex> lock(mtx);
        Lobby* lob = nullptr;
        for (auto& b : lobbies) if (b.id == lobbyId) { lob = &b; break; }
        if (!lob) { SendError(fd, 404, "Nem létező lobbi"); return; }
        if (std::find(lob->members.begin(), lob->members.end(), sender) == lob->members.end()) {
            SendError(fd, 403, "Csak a lobbi tagja hívhat meg játékost"); return;
        }
        if (std::find(lob->members.begin(), lob->members.end(), target) != lob->members.end()) {
            SendError(fd, 409, "Ez a játékos már tagja a lobbinak"); return;
        }
        for (const auto& v : invites) {
            if (v.lobbyId == lobbyId && v.to == target && v.status == "pending") {
                SendError(fd, 409, "Ez a játékos már meg van hívva ebbe a lobbiba"); return;
            }
        }
        Invite v;
        v.id = nextInviteId++;
        v.lobbyId = lobbyId;
        v.lobbyName = lob->name;
        v.from = sender;
        v.to = target;
        v.createdAt = NowIso();
        invites.push_back(v);
        SaveDb();
        SendJson(fd, 201, "{\"ok\":true,\"invite\":" + InviteJson(v) + ",\"message\":\"Meghívás elküldve\"}");
    }

    void AcceptInvite(int fd, int inviteId, const std::string& body) {
        std::string user = JsonGetString(body, "user");
        if (!ValidText(user)) { SendError(fd, 400, "Hibás felhasználónév"); return; }
        std::lock_guard<std::mutex> lock(mtx);
        Invite* v = nullptr;
        for (auto& x : invites) if (x.id == inviteId) { v = &x; break; }
        if (!v) { SendError(fd, 404, "Nem létező meghívás"); return; }
        if (v->status != "pending") { SendError(fd, 409, "Ez a meghívás már nem aktív"); return; }
        if (v->to != user) { SendError(fd, 403, "Ez a meghívás nem neked szól"); return; }
        Lobby* lob = nullptr;
        for (auto& b : lobbies) if (b.id == v->lobbyId) { lob = &b; break; }
        if (!lob) { SendError(fd, 404, "A lobbi már nem létezik"); return; }
        if (std::find(lob->members.begin(), lob->members.end(), user) == lob->members.end()) {
            lob->members.push_back(user);
        }
        v->status = "accepted";
        SaveDb();
        SendJson(fd, 200, "{\"ok\":true,\"invite\":" + InviteJson(*v) + ",\"lobby\":" + LobbyJson(*lob) +
                          ",\"message\":\"Csatlakoztál a lobbihoz\"}");
    }

    void DeclineInvite(int fd, int inviteId, const std::string& body) {
        std::string user = JsonGetString(body, "user");
        if (!ValidText(user)) { SendError(fd, 400, "Hibás felhasználónév"); return; }
        std::lock_guard<std::mutex> lock(mtx);
        Invite* v = nullptr;
        for (auto& x : invites) if (x.id == inviteId) { v = &x; break; }
        if (!v) { SendError(fd, 404, "Nem létező meghívás"); return; }
        if (v->status != "pending") { SendError(fd, 409, "Ez a meghívás már nem aktív"); return; }
        if (v->to != user) { SendError(fd, 403, "Ez a meghívás nem neked szól"); return; }
        v->status = "declined";
        SaveDb();
        SendJson(fd, 200, "{\"ok\":true,\"invite\":" + InviteJson(*v) + ",\"message\":\"Meghívás elutasítva\"}");
    }

    void LeaveLobby(int fd, int lobbyId, const std::string& body) {
        std::string user = JsonGetString(body, "user");
        if (!ValidText(user)) { SendError(fd, 400, "Hibás felhasználónév"); return; }
        std::lock_guard<std::mutex> lock(mtx);
        Lobby* lob = nullptr;
        for (auto& b : lobbies) if (b.id == lobbyId) { lob = &b; break; }
        if (!lob) { SendError(fd, 404, "Nem létező lobbi"); return; }
        if (std::find(lob->members.begin(), lob->members.end(), user) == lob->members.end()) {
            SendError(fd, 403, "Nem vagy tagja ennek a lobbinak"); return;
        }
        bool deleted = (lob->leader == user);
        if (deleted) {
            for (auto& v : invites) {
                if (v.lobbyId == lobbyId && v.status == "pending") v.status = "cancelled";
            }
            lobbies.erase(std::remove_if(lobbies.begin(), lobbies.end(),
                                         [lobbyId](const Lobby& b) { return b.id == lobbyId; }),
                          lobbies.end());
        } else {
            lob->members.erase(std::remove(lob->members.begin(), lob->members.end(), user), lob->members.end());
        }
        SaveDb();
        SendJson(fd, 200, std::string("{\"ok\":true,\"deleted\":") + (deleted ? "true" : "false") +
                          ",\"message\":" + Q(deleted ? "Lobbi / klán törölve" : "Kiléptél a lobbiból") + "}");
    }

    // ------------------------------------------------------------- HTTP feldolgozás
    void AcceptLoop() {
        while (running.load()) {
            if (listenFd < 0) break;
            fd_set fds;
            FD_ZERO(&fds);
            FD_SET(listenFd, &fds);
            struct timeval tv{0, 200000};
            int rc = select(listenFd + 1, &fds, nullptr, nullptr, &tv);
            if (!running.load()) break;
            if (rc <= 0) continue;
            struct sockaddr_in cli{};
            socklen_t len = sizeof(cli);
            int cfd = accept(listenFd, (struct sockaddr*)&cli, &len);
            if (cfd < 0) continue;
            HandleClient(cfd);
            ::close(cfd);
        }
    }

    void HandleClient(int fd) {
        struct timeval timeout{2, 0};
        setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
        setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));

        std::string raw;
        char buf[4096];
        size_t headerEnd = std::string::npos;
        while (true) {
            ssize_t n = recv(fd, buf, sizeof(buf), 0);
            if (n <= 0) break;
            raw.append(buf, (size_t)n);
            headerEnd = raw.find("\r\n\r\n");
            if (headerEnd != std::string::npos) break;
            if (raw.size() > 65536) break;
        }
        if (headerEnd == std::string::npos) return;

        std::string head = raw.substr(0, headerEnd);
        std::string body = raw.substr(headerEnd + 4);

        size_t lineEnd = head.find("\r\n");
        std::string requestLine = (lineEnd == std::string::npos) ? head : head.substr(0, lineEnd);
        std::istringstream rl(requestLine);
        std::string method, target;
        rl >> method >> target;
        if (method.empty() || target.empty()) return;

        size_t contentLength = 0;
        size_t pos = (lineEnd == std::string::npos) ? head.size() : lineEnd + 2;
        while (pos < head.size()) {
            size_t next = head.find("\r\n", pos);
            std::string line = (next == std::string::npos) ? head.substr(pos) : head.substr(pos, next - pos);
            std::string lower = line;
            std::transform(lower.begin(), lower.end(), lower.begin(), [](unsigned char c) { return (char)std::tolower(c); });
            if (lower.rfind("content-length:", 0) == 0) {
                try { contentLength = (size_t)std::stoul(SystemState::TrimCopy(line.substr(15))); } catch (...) {}
            }
            if (next == std::string::npos) break;
            pos = next + 2;
        }
        while (body.size() < contentLength) {
            ssize_t n = recv(fd, buf, sizeof(buf), 0);
            if (n <= 0) break;
            body.append(buf, (size_t)n);
        }
        if (body.size() > contentLength && contentLength > 0) body.resize(contentLength);

        std::string route = target, query;
        size_t qpos = target.find('?');
        if (qpos != std::string::npos) {
            route = target.substr(0, qpos);
            query = target.substr(qpos + 1);
        }

        if (method == "OPTIONS") {
            SendResponse(fd, 204, "No Content", "text/plain", "");
            return;
        }
        if (method == "GET") {
            HandleGet(fd, route, query);
        } else if (method == "POST") {
            HandlePost(fd, route, body);
        } else {
            SendError(fd, 405, "Nem támogatott metódus");
        }
    }
};
