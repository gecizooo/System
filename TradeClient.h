#pragma once
#include <arpa/inet.h>
#include <cerrno>
#include <cctype>
#include <cstdlib>
#include <cstring>
#include <fcntl.h>
#include <netdb.h>
#include <sstream>
#include <string>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <vector>

#ifndef MSG_NOSIGNAL
#define MSG_NOSIGNAL 0
#endif

// ---------------------------------------------------------------- HTTP kliens
struct HttpResult {
    bool ok = false;
    int status = 0;
    std::string body;
    std::string error;
};

inline bool HttpParseUrl(const std::string& url, std::string& host, std::string& port, std::string& path) {
    const std::string prefix = "http://";
    if (url.rfind(prefix, 0) != 0) return false;
    std::string u = url.substr(prefix.size());
    size_t slash = u.find('/');
    std::string hostPort = (slash == std::string::npos) ? u : u.substr(0, slash);
    path = (slash == std::string::npos) ? "/" : u.substr(slash);
    if (hostPort.empty()) return false;
    if (hostPort[0] == '[') {
        size_t close = hostPort.find(']');
        if (close == std::string::npos) return false;
        host = hostPort.substr(1, close - 1);
        if (close + 1 < hostPort.size() && hostPort[close + 1] == ':')
            port = hostPort.substr(close + 2);
        else
            port = "80";
    } else {
        size_t colon = hostPort.rfind(':');
        if (colon == std::string::npos) {
            host = hostPort;
            port = "80";
        } else {
            host = hostPort.substr(0, colon);
            port = hostPort.substr(colon + 1);
        }
    }
    if (host.empty()) return false;
    if (port.empty()) port = "80";
    return true;
}

inline HttpResult HttpRequest(const std::string& method, const std::string& url, const std::string& body = "") {
    HttpResult res;
    std::string host, port, path;
    if (!HttpParseUrl(url, host, port, path)) {
        res.error = "Hibás URL (http://host:port formátum kell)";
        return res;
    }

    struct addrinfo hints{};
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    struct addrinfo* addrs = nullptr;
    if (getaddrinfo(host.c_str(), port.c_str(), &hints, &addrs) != 0 || !addrs) {
        res.error = "DNS hiba: " + host;
        return res;
    }

    int fd = -1;
    for (struct addrinfo* a = addrs; a != nullptr; a = a->ai_next) {
        fd = socket(a->ai_family, a->ai_socktype, a->ai_protocol);
        if (fd < 0) continue;
        int flags = fcntl(fd, F_GETFL, 0);
        fcntl(fd, F_SETFL, flags | O_NONBLOCK);
        int rc = connect(fd, a->ai_addr, a->ai_addrlen);
        bool connected = (rc == 0);
        if (!connected && errno == EINPROGRESS) {
            fd_set wfds;
            FD_ZERO(&wfds);
            FD_SET(fd, &wfds);
            struct timeval tv{3, 0};
            rc = select(fd + 1, nullptr, &wfds, nullptr, &tv);
            if (rc > 0) {
                int soerr = 0;
                socklen_t len = sizeof(soerr);
                getsockopt(fd, SOL_SOCKET, SO_ERROR, &soerr, &len);
                connected = (soerr == 0);
            }
        }
        if (connected) {
            fcntl(fd, F_SETFL, flags);
            break;
        }
        ::close(fd);
        fd = -1;
    }
    freeaddrinfo(addrs);

    if (fd < 0) {
        res.error = "Nem érhető el a szerver: " + host + ":" + port;
        return res;
    }

    struct timeval timeout{4, 0};
    setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
    setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));

    std::ostringstream req;
    req << method << " " << path << " HTTP/1.1\r\n";
    req << "Host: " << host << "\r\n";
    req << "User-Agent: SoloSystem/1.0\r\n";
    req << "Accept: application/json\r\n";
    req << "Connection: close\r\n";
    if (!body.empty() || method == "POST") {
        req << "Content-Type: application/json\r\n";
        req << "Content-Length: " << body.size() << "\r\n";
    }
    req << "\r\n" << body;

    std::string data = req.str();
    size_t sent = 0;
    while (sent < data.size()) {
        ssize_t n = send(fd, data.data() + sent, data.size() - sent, MSG_NOSIGNAL);
        if (n < 0) {
            if (errno == EINTR) continue;
            ::close(fd);
            res.error = "Küldési hiba";
            return res;
        }
        if (n == 0) break;
        sent += (size_t)n;
    }

    std::string raw;
    char buf[4096];
    while (true) {
        ssize_t n = recv(fd, buf, sizeof(buf), 0);
        if (n > 0) {
            raw.append(buf, (size_t)n);
        } else if (n == 0) {
            break;
        } else {
            if (errno == EINTR) continue;
            break;
        }
    }
    ::close(fd);

    if (raw.empty()) {
        res.error = "Üres válasz a szervertől";
        return res;
    }
    size_t headerEnd = raw.find("\r\n\r\n");
    if (headerEnd == std::string::npos) {
        res.error = "Hibás HTTP válasz";
        return res;
    }
    std::string header = raw.substr(0, headerEnd);
    res.body = raw.substr(headerEnd + 4);
    size_t sp = header.find(' ');
    if (sp != std::string::npos) res.status = std::atoi(header.c_str() + sp + 1);
    res.ok = (res.status >= 200 && res.status < 300);
    return res;
}

// ---------------------------------------------------------------- JSON segédek
inline std::string JsonEscape(const std::string& s) {
    std::string out;
    for (char c : s) {
        switch (c) {
            case '"': out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default: out += c; break;
        }
    }
    return out;
}

inline std::string JsonValueAfterKey(const std::string& obj, const std::string& key, bool& found) {
    found = false;
    std::string pat = "\"" + key + "\"";
    size_t p = 0;
    while ((p = obj.find(pat, p)) != std::string::npos) {
        size_t q = p + pat.size();
        while (q < obj.size() && (unsigned char)obj[q] <= ' ') q++;
        if (q < obj.size() && obj[q] == ':') {
            found = true;
            return obj.substr(q + 1);
        }
        p = q;
    }
    return {};
}

inline std::string JsonGetString(const std::string& obj, const std::string& key, const std::string& def = "") {
    bool found = false;
    std::string v = JsonValueAfterKey(obj, key, found);
    if (!found) return def;
    size_t i = 0;
    while (i < v.size() && (unsigned char)v[i] <= ' ') i++;
    if (i >= v.size() || v[i] != '"') return def;
    i++;
    std::string out;
    while (i < v.size()) {
        char c = v[i++];
        if (c == '"') break;
        if (c == '\\' && i < v.size()) {
            char e = v[i++];
            switch (e) {
                case 'n': out += '\n'; break;
                case 'r': out += '\r'; break;
                case 't': out += '\t'; break;
                case 'u': {
                    if (i + 4 <= v.size()) {
                        unsigned int cp = (unsigned int)std::strtoul(v.substr(i, 4).c_str(), nullptr, 16);
                        i += 4;
                        out += (cp < 0x80) ? (char)cp : '?';
                    }
                    break;
                }
                default: out += e; break;
            }
        } else {
            out += c;
        }
    }
    return out;
}

inline int JsonGetInt(const std::string& obj, const std::string& key, int def = 0) {
    bool found = false;
    std::string v = JsonValueAfterKey(obj, key, found);
    if (!found) return def;
    size_t i = 0;
    while (i < v.size() && (unsigned char)v[i] <= ' ') i++;
    char* end = nullptr;
    long val = std::strtol(v.c_str() + i, &end, 10);
    if (end == v.c_str() + i) return def;
    return (int)val;
}

inline bool JsonGetBool(const std::string& obj, const std::string& key, bool def = false) {
    bool found = false;
    std::string v = JsonValueAfterKey(obj, key, found);
    if (!found) return def;
    size_t i = 0;
    while (i < v.size() && (unsigned char)v[i] <= ' ') i++;
    if (v.compare(i, 4, "true") == 0) return true;
    if (v.compare(i, 5, "false") == 0) return false;
    return def;
}

inline std::string JsonExtractObjectAt(const std::string& s, size_t start) {
    int depth = 0;
    bool inStr = false;
    bool esc = false;
    for (size_t i = start; i < s.size(); i++) {
        char c = s[i];
        if (inStr) {
            if (esc) esc = false;
            else if (c == '\\') esc = true;
            else if (c == '"') inStr = false;
        } else {
            if (c == '"') inStr = true;
            else if (c == '{') depth++;
            else if (c == '}') {
                depth--;
                if (depth == 0) return s.substr(start, i - start + 1);
            }
        }
    }
    return {};
}

inline std::string JsonGetObject(const std::string& obj, const std::string& key) {
    bool found = false;
    std::string rest = JsonValueAfterKey(obj, key, found);
    if (!found) return {};
    size_t b = rest.find('{');
    if (b == std::string::npos) return {};
    return JsonExtractObjectAt(rest, b);
}

inline std::vector<std::string> JsonGetObjectArray(const std::string& obj, const std::string& key) {
    std::vector<std::string> out;
    bool found = false;
    std::string rest = JsonValueAfterKey(obj, key, found);
    if (!found) return out;
    size_t lb = rest.find('[');
    if (lb == std::string::npos) return out;
    size_t i = lb + 1;
    while (i < rest.size()) {
        while (i < rest.size() && rest[i] != '{' && rest[i] != ']') i++;
        if (i >= rest.size() || rest[i] == ']') break;
        std::string o = JsonExtractObjectAt(rest, i);
        if (o.empty()) break;
        out.push_back(o);
        i += o.size();
    }
    return out;
}

// ---------------------------------------------------------------- Piac API
struct TradeListing {
    int id = 0;
    std::string seller;
    std::string haveCode;
    std::string haveName;
    int haveQty = 1;
    std::string wantCode;
    std::string wantName;
    int wantQty = 1;
    std::string status;
    std::string createdAt;
};

struct TradeClaim {
    std::string itemCode;
    std::string itemName;
    int qty = 1;
};

inline TradeListing ParseTradeListing(const std::string& obj) {
    TradeListing l;
    l.id = JsonGetInt(obj, "id", 0);
    l.seller = JsonGetString(obj, "seller");
    l.haveCode = JsonGetString(obj, "have_code");
    l.haveName = JsonGetString(obj, "have_name", l.haveCode);
    l.haveQty = JsonGetInt(obj, "have_qty", 1);
    l.wantCode = JsonGetString(obj, "want_code");
    l.wantName = JsonGetString(obj, "want_name", l.wantCode);
    l.wantQty = JsonGetInt(obj, "want_qty", 1);
    l.status = JsonGetString(obj, "status", "active");
    l.createdAt = JsonGetString(obj, "created_at");
    return l;
}

inline std::string TrimTrailingSlashes(std::string url) {
    while (!url.empty() && url.back() == '/') url.pop_back();
    return url;
}

inline std::string TradeErrorText(const HttpResult& hr) {
    std::string err = JsonGetString(hr.body, "error");
    if (!err.empty()) return err;
    if (!hr.error.empty()) return hr.error;
    if (hr.status != 0) return "HTTP hiba: " + std::to_string(hr.status);
    return "Ismeretlen hiba";
}

inline bool TradeFetchListings(const std::string& baseUrl, std::vector<TradeListing>& out, std::string& message) {
    out.clear();
    std::string base = TrimTrailingSlashes(baseUrl);
    HttpResult hr = HttpRequest("GET", base + "/api/listings");
    if (hr.status == 0) { message = hr.error; return false; }
    if (!hr.ok || !JsonGetBool(hr.body, "ok", false)) { message = TradeErrorText(hr); return false; }
    for (const auto& o : JsonGetObjectArray(hr.body, "listings")) {
        out.push_back(ParseTradeListing(o));
    }
    message = "SZERVER ELÉRVE";
    return true;
}

inline bool TradeCreateListing(const std::string& baseUrl, const std::string& seller,
                               const std::string& haveCode, int haveQty,
                               const std::string& wantCode, int wantQty,
                               TradeListing& created, std::string& message) {
    std::string base = TrimTrailingSlashes(baseUrl);
    std::ostringstream body;
    body << "{\"seller\":\"" << JsonEscape(seller) << "\""
         << ",\"have_code\":\"" << JsonEscape(haveCode) << "\""
         << ",\"have_qty\":" << haveQty
         << ",\"want_code\":\"" << JsonEscape(wantCode) << "\""
         << ",\"want_qty\":" << wantQty << "}";
    HttpResult hr = HttpRequest("POST", base + "/api/listings", body.str());
    if (hr.status == 0) { message = hr.error; return false; }
    if (!hr.ok || !JsonGetBool(hr.body, "ok", false)) { message = TradeErrorText(hr); return false; }
    std::string lo = JsonGetObject(hr.body, "listing");
    if (lo.empty()) { message = "Hibás szerverválasz (nincs listing)"; return false; }
    created = ParseTradeListing(lo);
    message = "AJÁNLAT FELADVA";
    return true;
}

inline bool TradeAcceptListing(const std::string& baseUrl, int id, const std::string& buyer,
                               TradeListing& accepted, std::string& message) {
    std::string base = TrimTrailingSlashes(baseUrl);
    std::string body = "{\"buyer\":\"" + JsonEscape(buyer) + "\"}";
    HttpResult hr = HttpRequest("POST", base + "/api/listings/" + std::to_string(id) + "/accept", body);
    if (hr.status == 0) { message = hr.error; return false; }
    if (!hr.ok || !JsonGetBool(hr.body, "ok", false)) { message = TradeErrorText(hr); return false; }
    std::string lo = JsonGetObject(hr.body, "listing");
    if (lo.empty()) { message = "Hibás szerverválasz (nincs listing)"; return false; }
    accepted = ParseTradeListing(lo);
    message = "CSERE ELFOGADVA";
    return true;
}

inline bool TradeCancelListing(const std::string& baseUrl, int id, const std::string& user, std::string& message) {
    std::string base = TrimTrailingSlashes(baseUrl);
    std::string body = "{\"user\":\"" + JsonEscape(user) + "\"}";
    HttpResult hr = HttpRequest("POST", base + "/api/listings/" + std::to_string(id) + "/cancel", body);
    if (hr.status == 0) { message = hr.error; return false; }
    if (!hr.ok || !JsonGetBool(hr.body, "ok", false)) { message = TradeErrorText(hr); return false; }
    message = "AJÁNLAT TÖRÖLVE";
    return true;
}

inline bool TradeCollectClaims(const std::string& baseUrl, const std::string& user,
                               std::vector<TradeClaim>& out, std::string& message) {
    out.clear();
    std::string base = TrimTrailingSlashes(baseUrl);
    std::string body = "{\"user\":\"" + JsonEscape(user) + "\"}";
    HttpResult hr = HttpRequest("POST", base + "/api/claims/collect", body);
    if (hr.status == 0) { message = hr.error; return false; }
    if (!hr.ok || !JsonGetBool(hr.body, "ok", false)) { message = TradeErrorText(hr); return false; }
    for (const auto& o : JsonGetObjectArray(hr.body, "claims")) {
        TradeClaim c;
        c.itemCode = JsonGetString(o, "item_code");
        c.itemName = JsonGetString(o, "item_name", c.itemCode);
        c.qty = JsonGetInt(o, "qty", 1);
        if (!c.itemCode.empty() && c.qty > 0) out.push_back(c);
    }
    message = "JÓVÁÍRÁSOK BEGYŰJTVE";
    return true;
}

// ---------------------------------------------------------------- Lobbi / klán API
inline std::string UrlEncode(const std::string& s) {
    static const char* hex = "0123456789ABCDEF";
    std::string out;
    for (unsigned char c : s) {
        if (std::isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
            out += (char)c;
        } else {
            out += '%';
            out += hex[c >> 4];
            out += hex[c & 15];
        }
    }
    return out;
}

inline std::vector<std::string> JsonGetStringArray(const std::string& obj, const std::string& key) {
    std::vector<std::string> out;
    bool found = false;
    std::string rest = JsonValueAfterKey(obj, key, found);
    if (!found) return out;
    size_t lb = rest.find('[');
    if (lb == std::string::npos) return out;
    size_t i = lb + 1;
    while (i < rest.size()) {
        while (i < rest.size() && rest[i] != '"' && rest[i] != ']') i++;
        if (i >= rest.size() || rest[i] == ']') break;
        i++;
        std::string val;
        while (i < rest.size()) {
            char c = rest[i++];
            if (c == '"') break;
            if (c == '\\' && i < rest.size()) {
                char e = rest[i++];
                switch (e) {
                    case 'n': val += '\n'; break;
                    case 'r': val += '\r'; break;
                    case 't': val += '\t'; break;
                    case 'u': {
                        if (i + 4 <= rest.size()) {
                            unsigned int cp = (unsigned int)std::strtoul(rest.substr(i, 4).c_str(), nullptr, 16);
                            i += 4;
                            val += (cp < 0x80) ? (char)cp : '?';
                        }
                        break;
                    }
                    default: val += e; break;
                }
            } else {
                val += c;
            }
        }
        out.push_back(val);
    }
    return out;
}

struct LobbyInfo {
    int id = 0;
    std::string name;
    std::string leader;
    std::vector<std::string> members;
    std::string createdAt;
};

struct LobbyInvite {
    int id = 0;
    int lobbyId = 0;
    std::string lobbyName;
    std::string from;
    std::string to;
    std::string status;
    std::string createdAt;
};

inline LobbyInfo ParseLobby(const std::string& obj) {
    LobbyInfo l;
    l.id = JsonGetInt(obj, "id", 0);
    l.name = JsonGetString(obj, "name");
    l.leader = JsonGetString(obj, "leader");
    l.members = JsonGetStringArray(obj, "members");
    l.createdAt = JsonGetString(obj, "created_at");
    return l;
}

inline LobbyInvite ParseLobbyInvite(const std::string& obj) {
    LobbyInvite i;
    i.id = JsonGetInt(obj, "id", 0);
    i.lobbyId = JsonGetInt(obj, "lobby_id", 0);
    i.lobbyName = JsonGetString(obj, "lobby_name");
    i.from = JsonGetString(obj, "from");
    i.to = JsonGetString(obj, "to");
    i.status = JsonGetString(obj, "status", "pending");
    i.createdAt = JsonGetString(obj, "created_at");
    return i;
}

inline bool TradeFetchLobbies(const std::string& baseUrl, std::vector<LobbyInfo>& out, std::string& message) {
    out.clear();
    std::string base = TrimTrailingSlashes(baseUrl);
    HttpResult hr = HttpRequest("GET", base + "/api/lobbies");
    if (hr.status == 0) { message = hr.error; return false; }
    if (!hr.ok || !JsonGetBool(hr.body, "ok", false)) { message = TradeErrorText(hr); return false; }
    for (const auto& o : JsonGetObjectArray(hr.body, "lobbies")) {
        out.push_back(ParseLobby(o));
    }
    message = "LOBBILISTA FRISSÍTVE";
    return true;
}

inline bool TradeCreateLobby(const std::string& baseUrl, const std::string& name, const std::string& leader,
                             LobbyInfo& created, std::string& message) {
    std::string base = TrimTrailingSlashes(baseUrl);
    std::string body = "{\"name\":\"" + JsonEscape(name) + "\",\"leader\":\"" + JsonEscape(leader) + "\"}";
    HttpResult hr = HttpRequest("POST", base + "/api/lobbies", body);
    if (hr.status == 0) { message = hr.error; return false; }
    if (!hr.ok || !JsonGetBool(hr.body, "ok", false)) { message = TradeErrorText(hr); return false; }
    std::string lo = JsonGetObject(hr.body, "lobby");
    if (lo.empty()) { message = "Hibás szerverválasz (nincs lobby)"; return false; }
    created = ParseLobby(lo);
    message = "LOBBI LÉTREHOZVA";
    return true;
}

inline bool TradeFetchInvites(const std::string& baseUrl, const std::string& user,
                              std::vector<LobbyInvite>& out, std::string& message) {
    out.clear();
    std::string base = TrimTrailingSlashes(baseUrl);
    HttpResult hr = HttpRequest("GET", base + "/api/invites?user=" + UrlEncode(user));
    if (hr.status == 0) { message = hr.error; return false; }
    if (!hr.ok || !JsonGetBool(hr.body, "ok", false)) { message = TradeErrorText(hr); return false; }
    for (const auto& o : JsonGetObjectArray(hr.body, "invites")) {
        out.push_back(ParseLobbyInvite(o));
    }
    message = "MEGHÍVÁSOK FRISSÍTVE";
    return true;
}

inline bool TradeInviteToLobby(const std::string& baseUrl, int lobbyId, const std::string& from,
                               const std::string& to, LobbyInvite& invite, std::string& message) {
    std::string base = TrimTrailingSlashes(baseUrl);
    std::string body = "{\"from\":\"" + JsonEscape(from) + "\",\"to\":\"" + JsonEscape(to) + "\"}";
    HttpResult hr = HttpRequest("POST", base + "/api/lobbies/" + std::to_string(lobbyId) + "/invite", body);
    if (hr.status == 0) { message = hr.error; return false; }
    if (!hr.ok || !JsonGetBool(hr.body, "ok", false)) { message = TradeErrorText(hr); return false; }
    std::string io = JsonGetObject(hr.body, "invite");
    if (io.empty()) { message = "Hibás szerverválasz (nincs invite)"; return false; }
    invite = ParseLobbyInvite(io);
    message = "MEGHÍVÁS ELKÜLDVE";
    return true;
}

inline bool TradeAcceptInvite(const std::string& baseUrl, int inviteId, const std::string& user,
                              LobbyInfo& lobby, std::string& message) {
    std::string base = TrimTrailingSlashes(baseUrl);
    std::string body = "{\"user\":\"" + JsonEscape(user) + "\"}";
    HttpResult hr = HttpRequest("POST", base + "/api/invites/" + std::to_string(inviteId) + "/accept", body);
    if (hr.status == 0) { message = hr.error; return false; }
    if (!hr.ok || !JsonGetBool(hr.body, "ok", false)) { message = TradeErrorText(hr); return false; }
    std::string lo = JsonGetObject(hr.body, "lobby");
    if (lo.empty()) { message = "Hibás szerverválasz (nincs lobby)"; return false; }
    lobby = ParseLobby(lo);
    message = "CSATLAKOZTÁL A LOBBYHOZ";
    return true;
}

inline bool TradeDeclineInvite(const std::string& baseUrl, int inviteId, const std::string& user, std::string& message) {
    std::string base = TrimTrailingSlashes(baseUrl);
    std::string body = "{\"user\":\"" + JsonEscape(user) + "\"}";
    HttpResult hr = HttpRequest("POST", base + "/api/invites/" + std::to_string(inviteId) + "/decline", body);
    if (hr.status == 0) { message = hr.error; return false; }
    if (!hr.ok || !JsonGetBool(hr.body, "ok", false)) { message = TradeErrorText(hr); return false; }
    message = "MEGHÍVÁS ELUTASÍTVA";
    return true;
}

inline bool TradeLeaveLobby(const std::string& baseUrl, int lobbyId, const std::string& user,
                            bool& deleted, std::string& message) {
    deleted = false;
    std::string base = TrimTrailingSlashes(baseUrl);
    std::string body = "{\"user\":\"" + JsonEscape(user) + "\"}";
    HttpResult hr = HttpRequest("POST", base + "/api/lobbies/" + std::to_string(lobbyId) + "/leave", body);
    if (hr.status == 0) { message = hr.error; return false; }
    if (!hr.ok || !JsonGetBool(hr.body, "ok", false)) { message = TradeErrorText(hr); return false; }
    deleted = JsonGetBool(hr.body, "deleted", false);
    message = deleted ? "LOBBI / KLÁN TÖRÖLVE" : "KILÉPTÉL A LOBBYBÓL";
    return true;
}
