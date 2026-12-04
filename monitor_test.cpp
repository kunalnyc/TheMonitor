// monitor_test.cpp - chhota test harness for The Monitor (tere files ko nahi chhuta)
// Use karta hai: transformer.h (SymbolicNode, NodeData) + data/observations.json
//
// Commands:
//   monitor_test facts                      -> graph ka summary + saare triples
//   monitor_test ask  <entity>              -> us entity ke direct links (out + in)
//   monitor_test path <from> <to> [maxhop]  -> sabse chhota raasta, relation ke naam ke saath
//   monitor_test set  <key> <value>         -> value store (int/double/bool/string auto-detect)
//   monitor_test get  <key>                 -> value wapas, type ke saath
// Flags (kisi bhi jagah): --alias   "Planet X" ko "X" ki tarah treat karo (entity merge)

#include <algorithm>
#include <cstdio>
#include <deque>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

#include "transformer.h"

// ---------------- JSON triple reading (tera extractJsonString idea) ----------------
static std::string extractJsonString(const std::string& line, const std::string& key) {
    std::string searchKey = "\"" + key + "\"";
    size_t keyPos = line.find(searchKey);
    if (keyPos == std::string::npos) return "";
    size_t colonPos = line.find(':', keyPos + searchKey.size());
    if (colonPos == std::string::npos) return "";
    size_t firstQuote = line.find('"', colonPos + 1);
    if (firstQuote == std::string::npos) return "";
    size_t secondQuote = line.find('"', firstQuote + 1);
    if (secondQuote == std::string::npos) return "";
    return line.substr(firstQuote + 1, secondQuote - firstQuote - 1);
}

// ---------------- Graph ----------------
struct Edge { std::string relation; int to; };

struct Graph {
    std::vector<SymbolicNode> nodes;               // information = label (string)
    std::vector<std::vector<Edge>> out, in;
    std::map<std::string, int> index;
    bool alias = false;

    std::string norm(std::string s) const {
        if (alias && s.rfind("Planet ", 0) == 0) s = s.substr(7);
        return s;
    }
    int node(const std::string& raw) {
        std::string name = norm(raw);
        auto it = index.find(name);
        if (it != index.end()) return it->second;
        SymbolicNode n;
        n.nodeID = nodes.size();
        n.information = name;
        nodes.push_back(n);
        out.emplace_back();
        in.emplace_back();
        index[name] = (int)nodes.size() - 1;
        return (int)nodes.size() - 1;
    }
    int find(const std::string& raw) const {
        auto it = index.find(norm(raw));
        return it == index.end() ? -1 : it->second;
    }
    std::string label(int i) const { return std::get<std::string>(nodes[i].information); }
    void add(const std::string& s, const std::string& r, const std::string& o) {
        int a = node(s), b = node(o);
        out[a].push_back({r, b});
        in[b].push_back({r, a});
        nodes[a].children.push_back(&nodes[b]);   // NOTE: vector realloc ke baad ye pointers invalid ho sakte hain
        nodes[a].activationLevel += 1.0;
        nodes[b].activationLevel += 1.0;
    }
};

static int loadTriples(Graph& g, const std::string& path) {
    std::ifstream f(path);
    if (!f) return -1;
    std::string line, s, r, o;
    int count = 0;
    while (std::getline(f, line)) {
        std::string v;
        if (!(v = extractJsonString(line, "subject")).empty()) s = v;
        else if (!(v = extractJsonString(line, "relation")).empty()) r = v;
        else if (!(v = extractJsonString(line, "object")).empty()) {
            o = v;
            g.add(s, r, o);
            count++;
        }
    }
    return count;
}

// ---------------- value store (NodeData variant) ----------------
static NodeData parseValue(const std::string& t) {
    if (t == "true") return true;
    if (t == "false") return false;
    try {
        size_t used = 0;
        int i = std::stoi(t, &used);
        if (used == t.size()) return i;
    } catch (...) {}
    try {
        size_t used = 0;
        double d = std::stod(t, &used);
        if (used == t.size()) return d;
    } catch (...) {}
    return t;
}
static std::string typeName(const NodeData& v) {
    switch (v.index()) {
        case 0: return "int";
        case 1: return "long long";
        case 2: return "double";
        case 3: return "bool";
        case 4: return "char";
        default: return "string";
    }
}
static std::string valueText(const NodeData& v) {
    std::ostringstream s;
    std::visit([&](auto&& x) {
        if constexpr (std::is_same_v<std::decay_t<decltype(x)>, bool>) s << (x ? "true" : "false");
        else s << x;
    }, v);
    return s.str();
}

static const char* STATE_FILE = "monitor_state.txt";

static std::map<std::string, std::pair<std::string, std::string>> loadState() {
    std::map<std::string, std::pair<std::string, std::string>> m;   // key -> (type, text)
    std::ifstream f(STATE_FILE);
    std::string k, t, v;
    while (std::getline(f, k, '\t') && std::getline(f, t, '\t') && std::getline(f, v)) m[k] = {t, v};
    return m;
}

int main(int argc, char** argv) {
    Graph g;
    std::vector<std::string> args;
    for (int i = 1; i < argc; i++) {
        std::string a = argv[i];
        if (a == "--alias") g.alias = true;
        else args.push_back(a);
    }
    if (args.empty()) {
        std::cout << "commands: facts | ask <entity> | path <from> <to> [maxhop] | set <key> <value> | get <key>   (flag: --alias)\n";
        return 0;
    }
    const std::string cmd = args[0];

    if (cmd == "set" || cmd == "get") {
        if (args.size() < 2) { std::cout << "key missing\n"; return 1; }
        auto state = loadState();
        if (cmd == "set") {
            if (args.size() < 3) { std::cout << "value missing\n"; return 1; }
            std::string text;
            for (size_t i = 2; i < args.size(); i++) text += (i > 2 ? " " : "") + args[i];
            NodeData v = parseValue(text);
            auto old = state.find(args[1]);
            if (old != state.end())
                std::cout << "(purani value " << old->second.second << " [" << old->second.first << "] overwrite hui, history nahi rakhi)\n";
            state[args[1]] = {typeName(v), valueText(v)};
            std::ofstream f(STATE_FILE);
            for (auto& [k, tv] : state) f << k << '\t' << tv.first << '\t' << tv.second << '\n';
            std::cout << "stored: " << args[1] << " = " << valueText(v) << " [" << typeName(v) << "]\n";
        } else {
            auto it = state.find(args[1]);
            if (it == state.end()) std::cout << "'" << args[1] << "' ke baare mein kuch pata nahi\n";
            else std::cout << args[1] << " = " << it->second.second << " [" << it->second.first << "]\n";
        }
        return 0;
    }

    int n = loadTriples(g, "data/observations.json");
    if (n < 0) { std::cout << "data/observations.json nahi mili (project folder se chala)\n"; return 1; }

    if (cmd == "facts") {
        std::cout << n << " triples, " << g.nodes.size() << " nodes" << (g.alias ? " (alias on)" : "") << "\n\n";
        for (size_t a = 0; a < g.nodes.size(); a++)
            for (auto& e : g.out[a])
                std::cout << "  " << g.label((int)a) << " --" << e.relation << "--> " << g.label(e.to) << "\n";
        // entity-mismatch check: node jo kabhi subject nahi bana (sirf object) par naam doosre node mein chhupa hai
        std::cout << "\nchecks:\n";
        bool warned = false;
        for (size_t a = 0; a < g.nodes.size(); a++) {
            std::string l = g.label((int)a);
            for (size_t b = 0; b < g.nodes.size(); b++) {
                if (a == b) continue;
                std::string m = g.label((int)b);
                if (l.size() > m.size() && l.size() - m.size() >= 1 &&
                    l.compare(l.size() - m.size(), m.size(), m) == 0) {
                    std::cout << "  ? '" << l << "' aur '" << m << "' alag nodes hain, shayad ek hi cheez (try --alias)\n";
                    warned = true;
                }
            }
        }
        if (!warned) std::cout << "  koi duplicate-jaisa naam nahi mila\n";
    } else if (cmd == "ask") {
        if (args.size() < 2) { std::cout << "entity missing\n"; return 1; }
        int a = g.find(args[1]);
        if (a < 0) { std::cout << "'" << args[1] << "' ke baare mein kuch pata nahi\n"; return 0; }
        std::cout << g.label(a) << " (activation " << g.nodes[a].activationLevel << ")\n";
        for (auto& e : g.out[a]) std::cout << "  " << g.label(a) << " --" << e.relation << "--> " << g.label(e.to) << "\n";
        for (auto& e : g.in[a])  std::cout << "  " << g.label(e.to) << " --" << e.relation << "--> " << g.label(a) << "\n";
    } else if (cmd == "path") {
        if (args.size() < 3) { std::cout << "path <from> <to> [maxhop]\n"; return 1; }
        int s = g.find(args[1]), t = g.find(args[2]);
        int maxhop = args.size() > 3 ? std::stoi(args[3]) : 4;
        if (s < 0 || t < 0) { std::cout << "entity nahi mili: " << (s < 0 ? args[1] : args[2]) << "\n"; return 0; }
        // BFS, direction follow karte hue (sirf subject -> object)
        std::vector<int> prev(g.nodes.size(), -1), dist(g.nodes.size(), -1);
        std::vector<std::string> prevRel(g.nodes.size());
        std::deque<int> q{s};
        dist[s] = 0;
        while (!q.empty()) {
            int u = q.front(); q.pop_front();
            if (u == t || dist[u] >= maxhop) continue;
            for (auto& e : g.out[u])
                if (dist[e.to] < 0) { dist[e.to] = dist[u] + 1; prev[e.to] = u; prevRel[e.to] = e.relation; q.push_back(e.to); }
        }
        if (dist[t] < 0) { std::cout << "koi raasta nahi mila (" << maxhop << " hop ke andar, direction follow karke)\n"; return 0; }
        std::vector<int> chain;
        for (int x = t; x != -1; x = prev[x]) chain.push_back(x);
        std::reverse(chain.begin(), chain.end());
        std::cout << dist[t] << " hop:  " << g.label(chain[0]);
        for (size_t i = 1; i < chain.size(); i++) std::cout << " --" << prevRel[chain[i]] << "--> " << g.label(chain[i]);
        std::cout << "\n";
    } else {
        std::cout << "unknown command\n";
    }
    return 0;
}