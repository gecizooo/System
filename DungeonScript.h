#pragma once
#include <algorithm>
#include <cmath>
#include <cctype>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

namespace dscript {

struct DungeonMap {
    static constexpr int COLS = 32;
    static constexpr int ROWS = 24;

    enum Cell : unsigned char { Empty = 0, Wall, Floor, Start, Exit, Enemy, Treasure };

    Cell cells[ROWS][COLS]{};
    int turtleX = COLS / 2;
    int turtleY = ROWS / 2;
    int dir = 0; // 0 = jobbra, 1 = le, 2 = balra, 3 = fel
    bool penDown = false;

    void Clear() {
        for (int y = 0; y < ROWS; y++)
            for (int x = 0; x < COLS; x++)
                cells[y][x] = Empty;
        Home();
        penDown = false;
    }

    void Home() {
        turtleX = COLS / 2;
        turtleY = ROWS / 2;
        dir = 0;
    }

    bool Inside(int x, int y) const {
        return x >= 0 && x < COLS && y >= 0 && y < ROWS;
    }

    void SetCell(int x, int y, Cell c) {
        if (Inside(x, y)) cells[y][x] = c;
    }

    Cell GetCell(int x, int y) const {
        if (!Inside(x, y)) return Empty;
        return cells[y][x];
    }

    void Mark(Cell c) {
        SetCell(turtleX, turtleY, c);
    }

    void TurnLeft(int degrees) {
        int q = (int)std::llround(degrees / 90.0);
        dir = ((dir - q) % 4 + 4) % 4;
    }

    void TurnRight(int degrees) {
        int q = (int)std::llround(degrees / 90.0);
        dir = ((dir + q) % 4 + 4) % 4;
    }

    void Move(int steps) {
        static const int dx[4] = {1, 0, -1, 0};
        static const int dy[4] = {0, 1, 0, -1};
        int sign = steps < 0 ? -1 : 1;
        int count = steps < 0 ? -steps : steps;

        for (int i = 0; i < count; i++) {
            turtleX = std::max(0, std::min(COLS - 1, turtleX + dx[dir] * sign));
            turtleY = std::max(0, std::min(ROWS - 1, turtleY + dy[dir] * sign));
            if (penDown) SetCell(turtleX, turtleY, Wall);
        }
    }

    int CountCells(Cell c) const {
        int n = 0;
        for (int y = 0; y < ROWS; y++)
            for (int x = 0; x < COLS; x++)
                if (cells[y][x] == c) n++;
        return n;
    }
};

struct ScriptError {
    int line;
    std::string message;
};

struct RunResult {
    bool ok = true;
    int line = 0;
    std::string message;
};

enum class Tok {
    Num, Ident, Str,
    Plus, Minus, Star, Slash,
    LParen, RParen, LBrace, RBrace,
    Assign, Eq, Ne, Lt, Gt, Le, Ge,
    Sep, Eof
};

struct Token {
    Tok type = Tok::Eof;
    std::string text;
    double num = 0.0;
    int line = 1;
};

inline std::string ToLower(std::string s) {
    for (char& c : s) c = (char)std::tolower((unsigned char)c);
    return s;
}

inline std::vector<Token> Lex(const std::string& src) {
    std::vector<Token> tokens;
    size_t i = 0;
    int line = 1;
    size_t n = src.size();

    auto push = [&](Tok t, const std::string& text = "", double num = 0.0) {
        Token tok;
        tok.type = t;
        tok.text = text;
        tok.num = num;
        tok.line = line;
        tokens.push_back(tok);
    };

    while (i < n) {
        char c = src[i];
        if (c == ' ' || c == '\t' || c == '\r') { i++; continue; }
        if (c == '\n') { push(Tok::Sep); line++; i++; continue; }
        if (c == ';') { push(Tok::Sep); i++; continue; }
        if (c == '#') {
            while (i < n && src[i] != '\n') i++;
            continue;
        }
        if (std::isdigit((unsigned char)c) || c == '.') {
            size_t start = i;
            bool dot = false;
            while (i < n && (std::isdigit((unsigned char)src[i]) || (!dot && src[i] == '.'))) {
                if (src[i] == '.') dot = true;
                i++;
            }
            std::string text = src.substr(start, i - start);
            try { push(Tok::Num, text, std::stod(text)); }
            catch (...) { throw ScriptError{line, "Hibás szám: " + text}; }
            continue;
        }
        if (std::isalpha((unsigned char)c) || c == '_') {
            size_t start = i;
            while (i < n && (std::isalnum((unsigned char)src[i]) || src[i] == '_')) i++;
            push(Tok::Ident, src.substr(start, i - start));
            continue;
        }
        if (c == '"') {
            i++;
            std::string text;
            bool closed = false;
            while (i < n) {
                char ch = src[i++];
                if (ch == '"') { closed = true; break; }
                if (ch == '\\' && i < n) {
                    char esc = src[i++];
                    if (esc == 'n') text.push_back('\n');
                    else text.push_back(esc);
                } else {
                    text.push_back(ch);
                }
            }
            if (!closed) throw ScriptError{line, "Lezáratlan szöveg"};
            push(Tok::Str, text);
            continue;
        }

        auto two = [&](char a, char b) { return i + 1 < n && src[i] == a && src[i + 1] == b; };
        if (two('=', '=')) { push(Tok::Eq); i += 2; continue; }
        if (two('!', '=')) { push(Tok::Ne); i += 2; continue; }
        if (two('<', '=')) { push(Tok::Le); i += 2; continue; }
        if (two('>', '=')) { push(Tok::Ge); i += 2; continue; }

        switch (c) {
            case '+': push(Tok::Plus); break;
            case '-': push(Tok::Minus); break;
            case '*': push(Tok::Star); break;
            case '/': push(Tok::Slash); break;
            case '(': push(Tok::LParen); break;
            case ')': push(Tok::RParen); break;
            case '{': push(Tok::LBrace); break;
            case '}': push(Tok::RBrace); break;
            case '=': push(Tok::Assign); break;
            case '<': push(Tok::Lt); break;
            case '>': push(Tok::Gt); break;
            default: throw ScriptError{line, std::string("Ismeretlen karakter: ") + c};
        }
        i++;
    }
    push(Tok::Eof);
    return tokens;
}

struct Expr {
    enum Kind { Number, Variable, Unary, Binary } kind = Number;
    double num = 0.0;
    std::string name;
    Tok op = Tok::Eof;
    std::unique_ptr<Expr> left;
    std::unique_ptr<Expr> right;
};

struct Stmt {
    enum Kind { Assign, Command, Repeat, If, Print } kind = Command;
    std::string name;
    std::unique_ptr<Expr> expr;
    std::string text;
    std::vector<std::unique_ptr<Stmt>> body;
    std::vector<std::unique_ptr<Stmt>> elseBody;
    int line = 0;
};

inline std::unique_ptr<Expr> MakeExpr(Expr::Kind kind) {
    auto e = std::make_unique<Expr>();
    e->kind = kind;
    return e;
}

class Parser {
public:
    explicit Parser(const std::string& src) : tokens(Lex(src)) {}

    std::vector<std::unique_ptr<Stmt>> ParseProgram() {
        std::vector<std::unique_ptr<Stmt>> result;
        SkipSeps();
        while (Peek().type != Tok::Eof) {
            result.push_back(ParseStmt());
            SkipSeps();
        }
        return result;
    }

private:
    std::vector<Token> tokens;
    size_t pos = 0;

    const Token& Peek(int offset = 0) const {
        size_t idx = pos + offset;
        if (idx >= tokens.size()) return tokens.back();
        return tokens[idx];
    }

    Token Advance() {
        Token t = Peek();
        if (pos < tokens.size()) pos++;
        return t;
    }

    void SkipSeps() {
        while (Peek().type == Tok::Sep) pos++;
    }

    Token Expect(Tok type, const std::string& what) {
        Token t = Advance();
        if (t.type != type) throw ScriptError{t.line, "Vártam: " + what};
        return t;
    }

    std::vector<std::unique_ptr<Stmt>> ParseBlock() {
        Expect(Tok::LBrace, "'{'");
        SkipSeps();
        std::vector<std::unique_ptr<Stmt>> block;
        while (Peek().type != Tok::RBrace && Peek().type != Tok::Eof) {
            block.push_back(ParseStmt());
            SkipSeps();
        }
        Expect(Tok::RBrace, "'}'");
        return block;
    }

    std::unique_ptr<Stmt> ParseStmt() {
        Token t = Advance();
        if (t.type != Tok::Ident) {
            throw ScriptError{t.line, "Vártam: utasítás vagy változónév"};
        }

        std::string name = ToLower(t.text);
        auto stmt = std::make_unique<Stmt>();
        stmt->line = t.line;

        if (name == "let" || name == "set") {
            Token var = Expect(Tok::Ident, "változónév");
            Expect(Tok::Assign, "'='");
            stmt->kind = Stmt::Assign;
            stmt->name = var.text;
            stmt->expr = ParseExpr();
            return stmt;
        }
        if (name == "repeat") {
            stmt->kind = Stmt::Repeat;
            stmt->expr = ParseExpr();
            stmt->body = ParseBlock();
            return stmt;
        }
        if (name == "if") {
            stmt->kind = Stmt::If;
            stmt->expr = ParseExpr();
            stmt->body = ParseBlock();
            SkipSeps();
            if (Peek().type == Tok::Ident && ToLower(Peek().text) == "else") {
                Advance();
                stmt->elseBody = ParseBlock();
            }
            return stmt;
        }
        if (name == "print") {
            stmt->kind = Stmt::Print;
            if (Peek().type == Tok::Str) {
                stmt->text = Advance().text;
            } else {
                stmt->expr = ParseExpr();
            }
            return stmt;
        }

        if (Peek().type == Tok::Assign) {
            Advance();
            stmt->kind = Stmt::Assign;
            stmt->name = t.text;
            stmt->expr = ParseExpr();
            return stmt;
        }

        stmt->kind = Stmt::Command;
        stmt->name = name;
        if (name == "forward" || name == "fd" || name == "back" || name == "bk" ||
            name == "left" || name == "lt" || name == "right" || name == "rt") {
            stmt->expr = ParseExpr();
        }
        return stmt;
    }

    std::unique_ptr<Expr> ParseExpr() { return ParseCompare(); }

    std::unique_ptr<Expr> ParseCompare() {
        auto left = ParseAdd();
        while (Peek().type == Tok::Eq || Peek().type == Tok::Ne ||
               Peek().type == Tok::Lt || Peek().type == Tok::Gt ||
               Peek().type == Tok::Le || Peek().type == Tok::Ge) {
            Token op = Advance();
            auto node = MakeExpr(Expr::Binary);
            node->op = op.type;
            node->left = std::move(left);
            node->right = ParseAdd();
            left = std::move(node);
        }
        return left;
    }

    std::unique_ptr<Expr> ParseAdd() {
        auto left = ParseMul();
        while (Peek().type == Tok::Plus || Peek().type == Tok::Minus) {
            Token op = Advance();
            auto node = MakeExpr(Expr::Binary);
            node->op = op.type;
            node->left = std::move(left);
            node->right = ParseMul();
            left = std::move(node);
        }
        return left;
    }

    std::unique_ptr<Expr> ParseMul() {
        auto left = ParseUnary();
        while (Peek().type == Tok::Star || Peek().type == Tok::Slash) {
            Token op = Advance();
            auto node = MakeExpr(Expr::Binary);
            node->op = op.type;
            node->left = std::move(left);
            node->right = ParseUnary();
            left = std::move(node);
        }
        return left;
    }

    std::unique_ptr<Expr> ParseUnary() {
        if (Peek().type == Tok::Minus || Peek().type == Tok::Plus) {
            Token op = Advance();
            auto node = MakeExpr(Expr::Unary);
            node->op = op.type;
            node->left = ParseUnary();
            return node;
        }
        return ParsePrimary();
    }

    std::unique_ptr<Expr> ParsePrimary() {
        Token t = Advance();
        if (t.type == Tok::Num) {
            auto e = MakeExpr(Expr::Number);
            e->num = t.num;
            return e;
        }
        if (t.type == Tok::Ident) {
            auto e = MakeExpr(Expr::Variable);
            e->name = t.text;
            return e;
        }
        if (t.type == Tok::LParen) {
            auto e = ParseExpr();
            Expect(Tok::RParen, "')'");
            return e;
        }
        throw ScriptError{t.line, "Hibás kifejezés"};
    }
};

class Interpreter {
public:
    Interpreter(DungeonMap& map, std::string& output) : map(map), output(output) {}

    void Run(const std::vector<std::unique_ptr<Stmt>>& program) {
        ExecBlock(program);
    }

private:
    DungeonMap& map;
    std::string& output;
    std::unordered_map<std::string, double> vars;
    long long ops = 0;
    static constexpr long long MAX_OPS = 300000;

    void Tick(int line) {
        if (++ops > MAX_OPS) throw ScriptError{line, "Túl sok művelet (végtelen ciklus?)"};
    }

    double Eval(const Expr* e, int line) {
        if (!e) return 0.0;
        Tick(line);
        switch (e->kind) {
            case Expr::Number:
                return e->num;
            case Expr::Variable: {
                auto it = vars.find(e->name);
                if (it == vars.end()) throw ScriptError{line, "Ismeretlen változó: " + e->name};
                return it->second;
            }
            case Expr::Unary: {
                double v = Eval(e->left.get(), line);
                return e->op == Tok::Minus ? -v : v;
            }
            case Expr::Binary: {
                double a = Eval(e->left.get(), line);
                double b = Eval(e->right.get(), line);
                switch (e->op) {
                    case Tok::Plus: return a + b;
                    case Tok::Minus: return a - b;
                    case Tok::Star: return a * b;
                    case Tok::Slash:
                        if (b == 0.0) throw ScriptError{line, "Nullával osztás"};
                        return a / b;
                    case Tok::Eq: return a == b ? 1.0 : 0.0;
                    case Tok::Ne: return a != b ? 1.0 : 0.0;
                    case Tok::Lt: return a < b ? 1.0 : 0.0;
                    case Tok::Gt: return a > b ? 1.0 : 0.0;
                    case Tok::Le: return a <= b ? 1.0 : 0.0;
                    case Tok::Ge: return a >= b ? 1.0 : 0.0;
                    default: return 0.0;
                }
            }
        }
        return 0.0;
    }

    void ExecBlock(const std::vector<std::unique_ptr<Stmt>>& block) {
        for (const auto& s : block) ExecStmt(s.get());
    }

    void ExecStmt(const Stmt* s) {
        Tick(s->line);
        switch (s->kind) {
            case Stmt::Assign:
                vars[s->name] = Eval(s->expr.get(), s->line);
                break;
            case Stmt::Print: {
                if (!s->text.empty()) {
                    output += s->text;
                } else {
                    double v = Eval(s->expr.get(), s->line);
                    std::ostringstream oss;
                    if (std::floor(v) == v) oss << (long long)v;
                    else oss << v;
                    output += oss.str();
                }
                output += "\n";
                if (output.size() > 1000) output.resize(1000);
                break;
            }
            case Stmt::Repeat: {
                long long count = (long long)std::llround(Eval(s->expr.get(), s->line));
                if (count < 0 || count > 100000) throw ScriptError{s->line, "Hibás ismétlésszám"};
                for (long long i = 0; i < count; i++) {
                    Tick(s->line);
                    ExecBlock(s->body);
                }
                break;
            }
            case Stmt::If: {
                double cond = Eval(s->expr.get(), s->line);
                if (cond != 0.0) ExecBlock(s->body);
                else ExecBlock(s->elseBody);
                break;
            }
            case Stmt::Command:
                ExecCommand(s);
                break;
        }
    }

    void ExecCommand(const Stmt* s) {
        int arg = 0;
        if (s->expr) arg = (int)std::llround(Eval(s->expr.get(), s->line));
        const std::string& cmd = s->name;

        if (cmd == "clear") { map.Clear(); return; }
        if (cmd == "home") { map.Home(); return; }
        if (cmd == "penup" || cmd == "pu") { map.penDown = false; return; }
        if (cmd == "pendown" || cmd == "pd") { map.penDown = true; return; }
        if (cmd == "forward" || cmd == "fd") { map.Move(arg); return; }
        if (cmd == "back" || cmd == "bk") { map.Move(-arg); return; }
        if (cmd == "left" || cmd == "lt") {
            if (arg % 90 != 0) throw ScriptError{s->line, "A fordulás csak 90 fok többszöröse lehet"};
            map.TurnLeft(arg);
            return;
        }
        if (cmd == "right" || cmd == "rt") {
            if (arg % 90 != 0) throw ScriptError{s->line, "A fordulás csak 90 fok többszöröse lehet"};
            map.TurnRight(arg);
            return;
        }
        if (cmd == "wall") { map.Mark(DungeonMap::Wall); return; }
        if (cmd == "floor") { map.Mark(DungeonMap::Floor); return; }
        if (cmd == "start") { map.Mark(DungeonMap::Start); return; }
        if (cmd == "exit") { map.Mark(DungeonMap::Exit); return; }
        if (cmd == "enemy") { map.Mark(DungeonMap::Enemy); return; }
        if (cmd == "treasure") { map.Mark(DungeonMap::Treasure); return; }

        throw ScriptError{s->line, "Ismeretlen parancs: " + cmd};
    }
};

inline RunResult RunDungeonScript(const std::string& source, DungeonMap& map) {
    RunResult result;
    map.Clear();
    std::string output;
    try {
        Parser parser(source);
        auto program = parser.ParseProgram();
        Interpreter interpreter(map, output);
        interpreter.Run(program);
        result.ok = true;
        std::string msg = output;
        while (!msg.empty() && (msg.back() == '\n' || msg.back() == '\r')) msg.pop_back();
        if (!msg.empty()) result.message = msg;
    } catch (const ScriptError& e) {
        result.ok = false;
        result.line = e.line;
        result.message = e.message;
    }
    return result;
}

inline std::string DefaultScript() {
    return
        "# KAPU TERKEP - Turtle script\n"
        "# Parancsok: fd/bk, lt/rt, pu/pd, wall, floor, start, exit, enemy, treasure\n"
        "clear\n"
        "\n"
        "# Kulso fal (32x24 racs)\n"
        "home\n"
        "left 90\n"
        "forward 12\n"
        "left 90\n"
        "forward 16\n"
        "right 180\n"
        "pendown\n"
        "wall\n"
        "forward 31\n"
        "right 90\n"
        "forward 23\n"
        "right 90\n"
        "forward 31\n"
        "right 90\n"
        "forward 23\n"
        "penup\n"
        "\n"
        "# Bal felso szoba (8x5)\n"
        "home\n"
        "left 90\n"
        "forward 10\n"
        "left 90\n"
        "forward 15\n"
        "right 180\n"
        "pendown\n"
        "repeat 2 {\n"
        "  forward 8\n"
        "  right 90\n"
        "  forward 5\n"
        "  right 90\n"
        "}\n"
        "penup\n"
        "\n"
        "# Jobb felso szoba (9x5)\n"
        "home\n"
        "left 90\n"
        "forward 10\n"
        "right 90\n"
        "forward 4\n"
        "pendown\n"
        "repeat 2 {\n"
        "  forward 9\n"
        "  right 90\n"
        "  forward 5\n"
        "  right 90\n"
        "}\n"
        "penup\n"
        "\n"
        "# Start a bal szobaban\n"
        "home\n"
        "left 90\n"
        "forward 8\n"
        "left 90\n"
        "forward 12\n"
        "start\n"
        "\n"
        "# Kijarat a jobb also sarokban\n"
        "home\n"
        "right 90\n"
        "forward 8\n"
        "left 90\n"
        "forward 12\n"
        "exit\n"
        "\n"
        "# Ellensegek es kincs\n"
        "home\n"
        "left 90\n"
        "forward 7\n"
        "right 90\n"
        "forward 9\n"
        "enemy\n"
        "right 180\n"
        "forward 21\n"
        "treasure\n"
        "back 3\n"
        "enemy\n"
        "\n"
        "home\n"
        "right 90\n"
        "forward 4\n"
        "right 90\n"
        "forward 4\n"
        "enemy\n"
        "right 180\n"
        "forward 8\n"
        "enemy\n"
        "\n"
        "# Valtozok, ciklus, elagazas\n"
        "let rooms = 2\n"
        "let i = 0\n"
        "repeat rooms {\n"
        "  i = i + 1\n"
        "}\n"
        "if i == 2 {\n"
        "  print \"KAPU TERKEP GENERALVA\"\n"
        "} else {\n"
        "  print \"HIBA\"\n"
        "}\n";
}

} // namespace dscript
