#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Solo System - Online Piac / Csere API szerver
Csak Python standard library-t használ. Indítás:

    python3 server/trade_server.py
    # vagy más porttal:
    TRADE_PORT=9090 python3 server/trade_server.py

A szerver a 0.0.0.0:8080 címen figyel, a weblap: http://localhost:8080/
Az adatbázis: server/trade_db.json (TRADE_DB env változóval átírható).
"""
import json
import os
import re
import threading
from datetime import datetime
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from urllib.parse import urlparse, parse_qs

BASE_DIR = Path(__file__).resolve().parent
ROOT_DIR = BASE_DIR.parent
DB_FILE = Path(os.environ.get("TRADE_DB", str(BASE_DIR / "trade_db.json")))
ITEMS_FILE = ROOT_DIR / "items.tsv"
PORT = int(os.environ.get("TRADE_PORT", "8080"))

LOCK = threading.Lock()


def load_items():
    items = {}
    if ITEMS_FILE.exists():
        for line in ITEMS_FILE.read_text(encoding="utf-8").splitlines():
            fields = line.split("\t")
            if len(fields) < 8:
                continue
            code, name, itype, rarity, price = fields[0], fields[1], fields[2], fields[3], fields[4]
            try:
                price = int(price)
            except ValueError:
                price = 0
            items[code] = {"code": code, "name": name, "type": itype, "rarity": rarity, "price": price}
    return items


ITEMS = load_items()


def now_iso():
    return datetime.now().strftime("%Y-%m-%d %H:%M:%S")


def empty_db():
    return {
        "next_listing_id": 1, "next_claim_id": 1, "listings": [], "claims": [],
        "next_lobby_id": 1, "next_invite_id": 1, "lobbies": [], "invites": [],
        "next_duel_id": 1, "duels": [],
    }


def load_db():
    if not DB_FILE.exists():
        return empty_db()
    try:
        data = json.loads(DB_FILE.read_text(encoding="utf-8"))
        if not isinstance(data, dict):
            return empty_db()
        data.setdefault("next_listing_id", 1)
        data.setdefault("next_claim_id", 1)
        data.setdefault("listings", [])
        data.setdefault("claims", [])
        data.setdefault("next_lobby_id", 1)
        data.setdefault("next_invite_id", 1)
        data.setdefault("lobbies", [])
        data.setdefault("invites", [])
        data.setdefault("next_duel_id", 1)
        data.setdefault("duels", [])
        return data
    except Exception:
        return empty_db()


def save_db(db):
    try:
        DB_FILE.parent.mkdir(parents=True, exist_ok=True)
        tmp = DB_FILE.with_suffix(".tmp")
        tmp.write_text(json.dumps(db, ensure_ascii=False, indent=2), encoding="utf-8")
        tmp.replace(DB_FILE)
    except Exception as exc:
        print("FIGYELEM: nem sikerült menteni az adatbázist:", exc)


DB = load_db()


def active_listings(db):
    return [l for l in db["listings"] if l.get("status") == "active"]


def public_listing(l):
    out = dict(l)
    out.setdefault("have_name", ITEMS.get(l.get("have_code"), {}).get("name", l.get("have_code", "")))
    out.setdefault("want_name", ITEMS.get(l.get("want_code"), {}).get("name", l.get("want_code", "")))
    return out


def public_lobby(l):
    out = dict(l)
    out["members"] = list(l.get("members", []))
    return out


def duel_score(attack, defense, hp, speed, crit, level):
    return int(attack) * 2 + int(defense) + int(hp) // 5 + int(speed) + int(crit) * 3 + int(level) * 10


def public_duel(d):
    out = dict(d)
    return out


INDEX_HTML = """<!doctype html>
<html lang="hu">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Solo System // Online Piac API</title>
<style>
  body { margin: 0; background: #060c18; color: #e6ecf5; font-family: system-ui, sans-serif; }
  .wrap { max-width: 1000px; margin: 0 auto; padding: 28px 18px 60px; }
  h1 { color: #5cbeff; letter-spacing: 1px; margin: 0 0 4px; }
  h2 { color: #ffcb00; font-size: 18px; margin: 28px 0 10px; }
  .sub { color: #879bb9; font-size: 13px; margin-bottom: 22px; }
  .box { background: #0a1220; border: 1px solid #1d3658; border-radius: 8px; padding: 14px; }
  table { width: 100%; border-collapse: collapse; font-size: 14px; }
  th, td { text-align: left; padding: 8px 10px; border-bottom: 1px solid #16294a; }
  th { color: #5cbeff; font-size: 12px; text-transform: uppercase; }
  .id { color: #ffcb00; font-weight: 700; }
  .empty { color: #879bb9; padding: 14px 4px; }
  code { background: #111c30; padding: 2px 6px; border-radius: 4px; color: #ffd76a; }
  pre { background: #081120; border: 1px solid #16294a; border-radius: 8px; padding: 14px; overflow: auto; font-size: 13px; }
  .status { color: #00e448; font-weight: 600; }
  button { background: #12233c; color: #5cbeff; border: 1px solid #5cbeff; border-radius: 6px; padding: 8px 14px; cursor: pointer; font-weight: 700; }
  button:hover { background: #1b3358; }
</style>
</head>
<body>
<div class="wrap">
  <h1>SOLO SYSTEM // ONLINE PIAC API</h1>
  <div class="sub">Élő cserepiac és REST API a Solo System alkalmazáshoz.</div>

  <h2>Aktív ajánlatok</h2>
  <div class="box">
    <div id="listings" class="empty">Betöltés...</div>
    <p><button onclick="loadListings()">Frissítés</button></p>
  </div>

  <h2>Aktív lobbik / klánok</h2>
  <div class="box">
    <div id="lobbies" class="empty">Betöltés...</div>
  </div>

  <h2>API végpontok</h2>
  <div class="box">
    <p><code>GET /api/status</code> – szerver állapota</p>
    <p><code>GET /api/items</code> – tárgykatalógus</p>
    <p><code>GET /api/listings</code> – aktív ajánlatok listája</p>
    <p><code>POST /api/listings</code> – új ajánlat: <code>{"seller":"név","have_code":"IT-003","have_qty":1,"want_code":"IT-007","want_qty":1}</code></p>
    <p><code>POST /api/listings/&lt;id&gt;/accept</code> – ajánlat elfogadása: <code>{"buyer":"név"}</code></p>
    <p><code>POST /api/listings/&lt;id&gt;/cancel</code> – saját ajánlat törlése: <code>{"user":"név"}</code></p>
    <p><code>GET /api/claims?user=név</code> – jóváírások lekérése</p>
    <p><code>POST /api/claims/collect</code> – jóváírások begyűjtése: <code>{"user":"név"}</code></p>
    <p><code>GET /api/lobbies</code> – lobbik / klánok listája</p>
    <p><code>POST /api/lobbies</code> – új lobbi / klán: <code>{"name":"Klán név","leader":"név"}</code></p>
    <p><code>POST /api/lobbies/&lt;id&gt;/invite</code> – meghívás: <code>{"from":"név","to":"másik név"}</code></p>
    <p><code>GET /api/invites?user=név</code> – beérkező meghívások</p>
    <p><code>POST /api/invites/&lt;id&gt;/accept</code> – meghívás elfogadása: <code>{"user":"név"}</code></p>
    <p><code>POST /api/invites/&lt;id&gt;/decline</code> – meghívás elutasítása: <code>{"user":"név"}</code></p>
    <p><code>POST /api/lobbies/&lt;id&gt;/leave</code> – kilépés / vezérnél törlés: <code>{"user":"név"}</code></p>
  </div>
</div>
<script>
async function loadListings() {
  const box = document.getElementById('listings');
  try {
    const r = await fetch('/api/listings');
    const d = await r.json();
    const ls = d.listings || [];
    if (!ls.length) { box.className = 'empty'; box.textContent = 'Nincs aktív ajánlat.'; return; }
    box.className = '';
    let h = '<table><tr><th>#</th><th>Eladó</th><th>Felajánl</th><th>Kér</th><th>Állapot</th><th>Létrehozva</th></tr>';
    for (const l of ls) {
      h += '<tr><td class="id">#' + l.id + '</td><td>' + l.seller + '</td><td>' + l.have_name + ' x' + l.have_qty +
           '</td><td>' + l.want_name + ' x' + l.want_qty + '</td><td class="status">' + l.status + '</td><td>' + (l.created_at || '') + '</td></tr>';
    }
    h += '</table>';
    box.innerHTML = h;
  } catch (e) {
    box.className = 'empty';
    box.textContent = 'Hiba az ajánlatok betöltésekor.';
  }
}
async function loadLobbies() {
  const box = document.getElementById('lobbies');
  try {
    const r = await fetch('/api/lobbies');
    const d = await r.json();
    const ls = d.lobbies || [];
    if (!ls.length) { box.className = 'empty'; box.textContent = 'Nincs aktív lobbi / klán.'; return; }
    box.className = '';
    let h = '<table><tr><th>#</th><th>Klán név</th><th>Vezér</th><th>Tagok</th><th>Létrehozva</th></tr>';
    for (const l of ls) {
      h += '<tr><td class="id">#' + l.id + '</td><td>' + l.name + '</td><td>' + l.leader +
           '</td><td>' + (l.members || []).join(', ') + '</td><td>' + (l.created_at || '') + '</td></tr>';
    }
    h += '</table>';
    box.innerHTML = h;
  } catch (e) {
    box.className = 'empty';
    box.textContent = 'Hiba a lobbik betöltésekor.';
  }
}
loadListings();
setInterval(loadListings, 5000);
loadLobbies();
setInterval(loadLobbies, 5000);
</script>
</body>
</html>
"""


class TradeHandler(BaseHTTPRequestHandler):
    protocol_version = "HTTP/1.1"

    def log_message(self, fmt, *args):
        print("[%s] %s" % (now_iso(), fmt % args))

    # ---------- segédek ----------
    def cors_headers(self):
        self.send_header("Access-Control-Allow-Origin", "*")
        self.send_header("Access-Control-Allow-Methods", "GET, POST, OPTIONS")
        self.send_header("Access-Control-Allow-Headers", "Content-Type")
        self.send_header("Cache-Control", "no-store")
        self.send_header("Connection", "close")

    def send_json(self, obj, status=200):
        body = json.dumps(obj, ensure_ascii=False).encode("utf-8")
        self.send_response(status)
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Content-Length", str(len(body)))
        self.cors_headers()
        self.end_headers()
        self.wfile.write(body)
        self.close_connection = True

    def send_html(self, html, status=200):
        body = html.encode("utf-8")
        self.send_response(status)
        self.send_header("Content-Type", "text/html; charset=utf-8")
        self.send_header("Content-Length", str(len(body)))
        self.cors_headers()
        self.end_headers()
        self.wfile.write(body)
        self.close_connection = True

    def send_error_json(self, message, status=400):
        self.send_json({"ok": False, "error": message}, status)

    def read_json(self):
        try:
            length = int(self.headers.get("Content-Length", "0"))
        except ValueError:
            length = 0
        if length <= 0 or length > 100000:
            return {}
        try:
            data = json.loads(self.rfile.read(length).decode("utf-8"))
            return data if isinstance(data, dict) else {}
        except Exception:
            return {}

    @staticmethod
    def valid_text(value, max_len=32):
        return isinstance(value, str) and 1 <= len(value) <= max_len

    @staticmethod
    def valid_qty(value):
        return isinstance(value, int) and 1 <= value <= 99

    # ---------- GET ----------
    def do_GET(self):
        parsed = urlparse(self.path)
        path = parsed.path
        query = parse_qs(parsed.query)

        if path == "/" or path == "/index.html":
            self.send_html(INDEX_HTML)
            return

        if path == "/api/status":
            with LOCK:
                data = {
                    "ok": True,
                    "server": "Solo System Trade API",
                    "time": now_iso(),
                    "active_listings": len(active_listings(DB)),
                    "pending_claims": len([c for c in DB["claims"] if c.get("status") == "pending"]),
                }
            self.send_json(data)
            return

        if path == "/api/items":
            self.send_json({"ok": True, "items": list(ITEMS.values())})
            return

        if path == "/api/listings":
            with LOCK:
                show_all = query.get("all", ["0"])[0] in ("1", "true", "yes")
                items = DB["listings"] if show_all else active_listings(DB)
                out = [public_listing(l) for l in items]
            self.send_json({"ok": True, "listings": out})
            return

        if path == "/api/duels":
            user = query.get("user", [""])[0]
            if not user:
                self.send_error_json("Hiányzó user paraméter")
                return
            with LOCK:
                out = [public_duel(d) for d in DB["duels"]
                       if d.get("status") == "pending" and (d.get("from") == user or d.get("to") == user)]
            self.send_json({"ok": True, "duels": out})
            return

        if path == "/api/duels/results":
            user = query.get("user", [""])[0]
            if not user:
                self.send_error_json("Hiányzó user paraméter")
                return
            with LOCK:
                out = [public_duel(d) for d in DB["duels"]
                       if d.get("status") == "accepted" and (d.get("from") == user or d.get("to") == user)]
            self.send_json({"ok": True, "results": out[-20:]})
            return

        if path == "/api/lobbies":
            with LOCK:
                out = [public_lobby(l) for l in DB["lobbies"]]
            self.send_json({"ok": True, "lobbies": out})
            return

        if path == "/api/invites":
            user = query.get("user", [""])[0]
            if not user:
                self.send_error_json("Hiányzó user paraméter")
                return
            with LOCK:
                lobby_ids = {int(l.get("id", -1)) for l in DB["lobbies"]}
                out = [dict(i) for i in DB["invites"]
                       if i.get("to") == user and i.get("status") == "pending"
                       and int(i.get("lobby_id", -1)) in lobby_ids]
            self.send_json({"ok": True, "invites": out})
            return

        if path == "/api/claims":
            user = query.get("user", [""])[0]
            if not user:
                self.send_error_json("Hiányzó user paraméter")
                return
            with LOCK:
                out = [dict(c) for c in DB["claims"] if c.get("user") == user and c.get("status") == "pending"]
            self.send_json({"ok": True, "claims": out})
            return

        self.send_error_json("Ismeretlen végpont: " + path, 404)

    # ---------- POST ----------
    def do_POST(self):
        parsed = urlparse(self.path)
        path = parsed.path
        body = self.read_json()

        if path == "/api/listings":
            self.create_listing(body)
            return

        m = re.fullmatch(r"/api/listings/(\d+)/accept", path)
        if m:
            self.accept_listing(int(m.group(1)), body)
            return

        m = re.fullmatch(r"/api/listings/(\d+)/cancel", path)
        if m:
            self.cancel_listing(int(m.group(1)), body)
            return

        if path == "/api/claims/collect":
            self.collect_claims(body)
            return

        if path == "/api/duels":
            self.create_duel(body)
            return

        m = re.fullmatch(r"/api/duels/(\d+)/accept", path)
        if m:
            self.accept_duel(int(m.group(1)), body)
            return

        m = re.fullmatch(r"/api/duels/(\d+)/decline", path)
        if m:
            self.resolve_simple_duel(int(m.group(1)), body, "decline")
            return

        m = re.fullmatch(r"/api/duels/(\d+)/cancel", path)
        if m:
            self.resolve_simple_duel(int(m.group(1)), body, "cancel")
            return

        if path == "/api/lobbies":
            self.create_lobby(body)
            return

        m = re.fullmatch(r"/api/lobbies/(\d+)/invite", path)
        if m:
            self.invite_to_lobby(int(m.group(1)), body)
            return

        m = re.fullmatch(r"/api/lobbies/(\d+)/leave", path)
        if m:
            self.leave_lobby(int(m.group(1)), body)
            return

        m = re.fullmatch(r"/api/invites/(\d+)/accept", path)
        if m:
            self.accept_invite(int(m.group(1)), body)
            return

        m = re.fullmatch(r"/api/invites/(\d+)/decline", path)
        if m:
            self.decline_invite(int(m.group(1)), body)
            return

        self.send_error_json("Ismeretlen végpont: " + path, 404)

    def do_OPTIONS(self):
        self.send_response(204)
        self.cors_headers()
        self.send_header("Content-Length", "0")
        self.end_headers()
        self.close_connection = True

    def create_listing(self, body):
        seller = body.get("seller", "")
        have_code = body.get("have_code", "")
        want_code = body.get("want_code", "")
        have_qty = body.get("have_qty", 1)
        want_qty = body.get("want_qty", 1)

        if not self.valid_text(seller, 32):
            self.send_error_json("Hibás eladó név")
            return
        if not (self.valid_qty(have_qty) and self.valid_qty(want_qty)):
            self.send_error_json("A mennyiség 1 és 99 között legyen")
            return
        if not self.valid_text(have_code, 16) or not self.valid_text(want_code, 16):
            self.send_error_json("Hiányzó tárgykód")
            return
        if ITEMS:
            if have_code not in ITEMS:
                self.send_error_json("Ismeretlen felajánlott tárgy: " + have_code)
                return
            if want_code not in ITEMS:
                self.send_error_json("Ismeretlen kért tárgy: " + want_code)
                return
        if have_code == want_code:
            self.send_error_json("Ugyanazt a tárgyat nem lehet felajánlani")
            return

        with LOCK:
            lid = int(DB["next_listing_id"])
            DB["next_listing_id"] = lid + 1
            listing = {
                "id": lid,
                "seller": seller,
                "have_code": have_code,
                "have_name": ITEMS.get(have_code, {}).get("name", have_code),
                "have_qty": have_qty,
                "want_code": want_code,
                "want_name": ITEMS.get(want_code, {}).get("name", want_code),
                "want_qty": want_qty,
                "status": "active",
                "created_at": now_iso(),
                "accepted_by": None,
                "accepted_at": None,
            }
            DB["listings"].append(listing)
            save_db(DB)
        self.send_json({"ok": True, "listing": public_listing(listing), "message": "Ajánlat létrehozva"}, 201)

    def accept_listing(self, listing_id, body):
        buyer = body.get("buyer", "")
        if not self.valid_text(buyer, 32):
            self.send_error_json("Hibás vevő név")
            return
        with LOCK:
            listing = next((l for l in DB["listings"] if int(l.get("id", -1)) == listing_id), None)
            if listing is None:
                self.send_error_json("Nem létező ajánlat", 404)
                return
            if listing.get("status") != "active":
                self.send_error_json("Ez az ajánlat már nem aktív", 409)
                return
            if listing.get("seller") == buyer:
                self.send_error_json("A saját ajánlatodat nem fogadhatod el")
                return
            listing["status"] = "accepted"
            listing["accepted_by"] = buyer
            listing["accepted_at"] = now_iso()
            cid = int(DB["next_claim_id"])
            DB["next_claim_id"] = cid + 1
            claim = {
                "id": cid,
                "user": listing["seller"],
                "item_code": listing["want_code"],
                "item_name": listing.get("want_name") or ITEMS.get(listing["want_code"], {}).get("name", listing["want_code"]),
                "qty": int(listing.get("want_qty", 1)),
                "from_listing": listing_id,
                "status": "pending",
                "created_at": now_iso(),
            }
            DB["claims"].append(claim)
            save_db(DB)
        self.send_json({"ok": True, "listing": public_listing(listing), "claim": claim,
                        "message": "Csere elfogadva"})

    def cancel_listing(self, listing_id, body):
        user = body.get("user", "")
        if not self.valid_text(user, 32):
            self.send_error_json("Hibás felhasználónév")
            return
        with LOCK:
            listing = next((l for l in DB["listings"] if int(l.get("id", -1)) == listing_id), None)
            if listing is None:
                self.send_error_json("Nem létező ajánlat", 404)
                return
            if listing.get("status") != "active":
                self.send_error_json("Ez az ajánlat már nem aktív", 409)
                return
            if listing.get("seller") != user:
                self.send_error_json("Csak a saját ajánlatodat törölheted", 403)
                return
            listing["status"] = "cancelled"
            listing["cancelled_at"] = now_iso()
            save_db(DB)
        self.send_json({"ok": True, "listing": public_listing(listing), "message": "Ajánlat törölve"})

    def collect_claims(self, body):
        user = body.get("user", "")
        if not self.valid_text(user, 32):
            self.send_error_json("Hibás felhasználónév")
            return
        with LOCK:
            out = []
            for claim in DB["claims"]:
                if claim.get("user") == user and claim.get("status") == "pending":
                    claim["status"] = "collected"
                    claim["collected_at"] = now_iso()
                    out.append(dict(claim))
            if out:
                save_db(DB)
        self.send_json({"ok": True, "claims": out, "message": "Jóváírások begyűjtve"})


    # ---------- Párbaj ----------
    @staticmethod
    def _int_field(body, key, default=0):
        try:
            return int(body.get(key, default))
        except Exception:
            return default

    def create_duel(self, body):
        sender = body.get("from", "")
        target = str(body.get("to", "")).strip()
        if not self.valid_text(sender, 32) or not self.valid_text(target, 32):
            self.send_error_json("Hibás kihívó vagy kihívott név")
            return
        if sender == target:
            self.send_error_json("Saját magadat nem hívhatod ki párbajra")
            return
        with LOCK:
            for d in DB["duels"]:
                if d.get("status") == "pending" and {d.get("from"), d.get("to")} == {sender, target}:
                    self.send_error_json("Már van folyamatban lévő párbajkihívás közöttetek", 409)
                    return
            did = int(DB["next_duel_id"])
            DB["next_duel_id"] = did + 1
            duel = {
                "id": did,
                "from": sender,
                "to": target,
                "status": "pending",
                "created_at": now_iso(),
                "from_level": self._int_field(body, "from_level", 1),
                "from_class": str(body.get("from_class", ""))[:64],
                "from_attack": self._int_field(body, "from_attack", 0),
                "from_defense": self._int_field(body, "from_defense", 0),
                "from_hp": self._int_field(body, "from_hp", 0),
                "from_speed": self._int_field(body, "from_speed", 0),
                "from_crit": self._int_field(body, "from_crit", 0),
                "to_level": 1, "to_class": "",
                "to_attack": 0, "to_defense": 0, "to_hp": 0, "to_speed": 0, "to_crit": 0,
                "winner": "", "from_score": 0, "to_score": 0, "resolved_at": "",
            }
            DB["duels"].append(duel)
            save_db(DB)
        self.send_json({"ok": True, "duel": public_duel(duel), "message": "Párbajkihívás elküldve"}, 201)

    def accept_duel(self, duel_id, body):
        user = body.get("user", "")
        if not self.valid_text(user, 32):
            self.send_error_json("Hibás felhasználónév")
            return
        with LOCK:
            duel = next((d for d in DB["duels"] if int(d.get("id", -1)) == duel_id), None)
            if duel is None:
                self.send_error_json("Nem létező párbajkihívás", 404)
                return
            if duel.get("status") != "pending":
                self.send_error_json("Ez a párbajkihívás már nem aktív", 409)
                return
            if duel.get("to") != user:
                self.send_error_json("Ez a párbajkihívás nem neked szól", 403)
                return
            duel["to_level"] = self._int_field(body, "level", 1)
            duel["to_class"] = str(body.get("class", ""))[:64]
            duel["to_attack"] = self._int_field(body, "attack", 0)
            duel["to_defense"] = self._int_field(body, "defense", 0)
            duel["to_hp"] = self._int_field(body, "hp", 0)
            duel["to_speed"] = self._int_field(body, "speed", 0)
            duel["to_crit"] = self._int_field(body, "crit", 0)
            fs = duel_score(duel["from_attack"], duel["from_defense"], duel["from_hp"], duel["from_speed"], duel["from_crit"], duel["from_level"])
            ts = duel_score(duel["to_attack"], duel["to_defense"], duel["to_hp"], duel["to_speed"], duel["to_crit"], duel["to_level"])
            duel["from_score"] = fs
            duel["to_score"] = ts
            if fs > ts:
                winner = duel["from"]
            elif ts > fs:
                winner = duel["to"]
            elif duel["from_speed"] >= duel["to_speed"]:
                winner = duel["from"]
            else:
                winner = duel["to"]
            duel["winner"] = winner
            duel["status"] = "accepted"
            duel["resolved_at"] = now_iso()
            save_db(DB)
        self.send_json({"ok": True, "duel": public_duel(duel), "message": "Párbaj lefolyt"})

    def resolve_simple_duel(self, duel_id, body, action):
        user = body.get("user", "")
        if not self.valid_text(user, 32):
            self.send_error_json("Hibás felhasználónév")
            return
        with LOCK:
            duel = next((d for d in DB["duels"] if int(d.get("id", -1)) == duel_id), None)
            if duel is None:
                self.send_error_json("Nem létező párbajkihívás", 404)
                return
            if duel.get("status") != "pending":
                self.send_error_json("Ez a párbajkihívás már nem aktív", 409)
                return
            if action == "decline":
                if duel.get("to") != user:
                    self.send_error_json("Ezt a kihívást csak a kihívott utasíthatja el", 403)
                    return
                duel["status"] = "declined"
                duel["resolved_at"] = now_iso()
                message = "Párbajkihívás elutasítva"
            else:
                if duel.get("from") != user:
                    self.send_error_json("Csak a kihívó vonhatja vissza a kihívást", 403)
                    return
                duel["status"] = "cancelled"
                duel["resolved_at"] = now_iso()
                message = "Párbajkihívás visszavonva"
            save_db(DB)
        self.send_json({"ok": True, "duel": public_duel(duel), "message": message})

    # ---------- Lobbi / klán ----------
    def create_lobby(self, body):
        name = str(body.get("name", "")).strip()
        leader = body.get("leader", "")
        if not self.valid_text(name, 32):
            self.send_error_json("A klán / lobbi név 1-32 karakter legyen")
            return
        if not self.valid_text(leader, 32):
            self.send_error_json("Hibás vezér név")
            return
        with LOCK:
            if any(l.get("name", "").lower() == name.lower() for l in DB["lobbies"]):
                self.send_error_json("Már van ilyen nevű lobbi / klán", 409)
                return
            lid = int(DB["next_lobby_id"])
            DB["next_lobby_id"] = lid + 1
            lobby = {
                "id": lid,
                "name": name,
                "leader": leader,
                "members": [leader],
                "created_at": now_iso(),
            }
            DB["lobbies"].append(lobby)
            save_db(DB)
        self.send_json({"ok": True, "lobby": public_lobby(lobby), "message": "Lobbi / klán létrehozva"}, 201)

    def invite_to_lobby(self, lobby_id, body):
        sender = body.get("from", "")
        target = str(body.get("to", "")).strip()
        if not self.valid_text(sender, 32) or not self.valid_text(target, 32):
            self.send_error_json("Hibás meghívó vagy meghívott név")
            return
        if sender == target:
            self.send_error_json("Saját magadat nem hívhatod meg")
            return
        with LOCK:
            lobby = next((l for l in DB["lobbies"] if int(l.get("id", -1)) == lobby_id), None)
            if lobby is None:
                self.send_error_json("Nem létező lobbi", 404)
                return
            if sender not in lobby.get("members", []):
                self.send_error_json("Csak a lobbi tagja hívhat meg játékost", 403)
                return
            if target in lobby.get("members", []):
                self.send_error_json("Ez a játékos már tagja a lobbinak", 409)
                return
            duplicate = any(i for i in DB["invites"]
                            if int(i.get("lobby_id", -1)) == lobby_id and i.get("to") == target
                            and i.get("status") == "pending")
            if duplicate:
                self.send_error_json("Ez a játékos már meg van hívva ebbe a lobbiba", 409)
                return
            iid = int(DB["next_invite_id"])
            DB["next_invite_id"] = iid + 1
            invite = {
                "id": iid,
                "lobby_id": lobby_id,
                "lobby_name": lobby["name"],
                "from": sender,
                "to": target,
                "status": "pending",
                "created_at": now_iso(),
            }
            DB["invites"].append(invite)
            save_db(DB)
        self.send_json({"ok": True, "invite": invite, "message": "Meghívás elküldve"}, 201)

    def accept_invite(self, invite_id, body):
        user = body.get("user", "")
        if not self.valid_text(user, 32):
            self.send_error_json("Hibás felhasználónév")
            return
        with LOCK:
            invite = next((i for i in DB["invites"] if int(i.get("id", -1)) == invite_id), None)
            if invite is None:
                self.send_error_json("Nem létező meghívás", 404)
                return
            if invite.get("status") != "pending":
                self.send_error_json("Ez a meghívás már nem aktív", 409)
                return
            if invite.get("to") != user:
                self.send_error_json("Ez a meghívás nem neked szól", 403)
                return
            lobby = next((l for l in DB["lobbies"] if int(l.get("id", -1)) == int(invite.get("lobby_id", -1))), None)
            if lobby is None:
                self.send_error_json("A lobbi már nem létezik", 404)
                return
            members = lobby.setdefault("members", [])
            if user not in members:
                members.append(user)
            invite["status"] = "accepted"
            invite["accepted_at"] = now_iso()
            save_db(DB)
        self.send_json({"ok": True, "invite": invite, "lobby": public_lobby(lobby),
                        "message": "Csatlakoztál a lobbihoz"})

    def decline_invite(self, invite_id, body):
        user = body.get("user", "")
        if not self.valid_text(user, 32):
            self.send_error_json("Hibás felhasználónév")
            return
        with LOCK:
            invite = next((i for i in DB["invites"] if int(i.get("id", -1)) == invite_id), None)
            if invite is None:
                self.send_error_json("Nem létező meghívás", 404)
                return
            if invite.get("status") != "pending":
                self.send_error_json("Ez a meghívás már nem aktív", 409)
                return
            if invite.get("to") != user:
                self.send_error_json("Ez a meghívás nem neked szól", 403)
                return
            invite["status"] = "declined"
            invite["declined_at"] = now_iso()
            save_db(DB)
        self.send_json({"ok": True, "invite": invite, "message": "Meghívás elutasítva"})

    def leave_lobby(self, lobby_id, body):
        user = body.get("user", "")
        if not self.valid_text(user, 32):
            self.send_error_json("Hibás felhasználónév")
            return
        with LOCK:
            lobby = next((l for l in DB["lobbies"] if int(l.get("id", -1)) == lobby_id), None)
            if lobby is None:
                self.send_error_json("Nem létező lobbi", 404)
                return
            if user not in lobby.get("members", []):
                self.send_error_json("Nem vagy tagja ennek a lobbinak", 403)
                return
            deleted = (lobby.get("leader") == user)
            if deleted:
                DB["lobbies"] = [l for l in DB["lobbies"] if int(l.get("id", -1)) != lobby_id]
                for inv in DB["invites"]:
                    if int(inv.get("lobby_id", -1)) == lobby_id and inv.get("status") == "pending":
                        inv["status"] = "cancelled"
                message = "Lobbi / klán törölve"
            else:
                lobby["members"] = [m for m in lobby.get("members", []) if m != user]
                message = "Kiléptél a lobbiból"
            save_db(DB)
        self.send_json({"ok": True, "deleted": deleted, "message": message})


def main():
    server = ThreadingHTTPServer(("0.0.0.0", PORT), TradeHandler)
    server.daemon_threads = True
    print("Solo System Trade API fut: http://0.0.0.0:%d/" % PORT)
    print("Weboldal: http://localhost:%d/  |  API: http://localhost:%d/api/status" % (PORT, PORT))
    print("Adatbázis:", DB_FILE)
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        print("\nLeállítás...")


if __name__ == "__main__":
    main()
