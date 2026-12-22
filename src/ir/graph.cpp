#include "ir/ir.hpp"
#include <algorithm>
#include <bit>
#include <climits>
#include <set>
#include <unordered_set>

namespace cf::ir {
Graph::Graph(const Function& fn) {
    if (fn.code.empty()) return;
    int count = int(fn.code.size());
    for (int i = 0; i < count; ++i) {
        if (i == 0 || fn.code[i].op == Label || terminal(fn.code[i - 1].op)) blocks.push_back({i});
        which.push_back(int(blocks.size()) - 1);
        blocks.back().end = i + 1;
    }
    auto labels = fn.labels();
    int n = int(blocks.size());
    for (int i = 0; i < n; ++i) {
        auto& last = fn.code[blocks[i].end - 1];
        auto edge = [&](int to) {
            blocks[i].succ.push_back(to);
            blocks[to].pred.push_back(i);
        };
        if (last.op == Jump || last.op == Branch) edge(which[labels.at(last.imm)]);
        if (last.op == Branch && last.imm != last.extra) edge(which[labels.at(last.extra)]);
        if (!terminal(last.op) && i + 1 < n) edge(i + 1);
    }
    // Iterative DFS keeps the compiler stack independent of the input's CFG depth.
    vector<int> order, rank(n, -1);
    vector<std::pair<int, size_t>> stack = {{0, 0}};
    blocks[0].live = true;
    while (!stack.empty()) {
        auto& [b, index] = stack.back();
        if (index == blocks[b].succ.size()) {
            order.push_back(b);
            stack.pop_back();
        } else {
            int to = blocks[b].succ[index++];
            if (!blocks[to].live) {
                blocks[to].live = true;
                stack.emplace_back(to, 0);
            }
        }
    }
    std::reverse(order.begin(), order.end());
    for (size_t i = 0; i < order.size(); ++i)
        rank[order[i]] = int(i);
    blocks[0].idom = 0;
    bool changed = true;
    while (changed) {
        changed = false;
        for (int b : order)
            if (b != 0) {
                int dom = -1;
                for (int p : blocks[b].pred)
                    if (blocks[p].idom != -1) {
                        if (dom == -1) dom = p;
                        while (p != dom) {
                            if (rank[p] > rank[dom])
                                p = blocks[p].idom;
                            else
                                dom = blocks[dom].idom;
                        }
                    }
                if (blocks[b].idom != dom) {
                    blocks[b].idom = dom;
                    changed = true;
                }
            }
    }
}
bool Graph::dominates(int a, int b) const {
    while (b > 0 && a != b)
        b = blocks[b].idom;
    return a == b;
}

namespace {
[[noreturn]] void reject(string msg, Loc loc = {}) {
    fail(loc, std::move(msg), "E.ir.verify");
}
void symbol(const string& s) {
    if (s.empty() || s.size() > 65535 || s.find_first_of("\r\n\t ") != string::npos ||
        s.contains('\0'))
        reject("invalid symbol name");
}
} // namespace
void Module::verify() const {
    std::unordered_set<string> defs;
    std::unordered_map<string, const Function*> decls;
    auto define = [&](const string& s) {
        symbol(s);
        if (!defs.insert(s).second) reject("duplicate definition of '" + s + "'");
    };
    for (auto& d : data) {
        define(d.name);
        if (d.local && d.weak) reject("a local data definition cannot be weak");
        if (d.align < 1 || d.align > 16 || !std::has_single_bit(unsigned(d.align)))
            reject("invalid data alignment");
        std::set<int> offsets;
        for (auto& r : d.fixups) {
            symbol(r.symbol);
            if (r.lo < 0 || r.hi < -1 || (r.hi < 0 && r.lo != 0) ||
                (r.hi >= 0 && (r.lo > r.addend || r.addend > r.hi)))
                reject("invalid relocation bounds in '" + d.name + "'");
            if (r.offset < 0 || size_t(r.offset) + 8 > d.bytes.size() ||
                !offsets.insert(r.offset).second)
                reject("invalid relocation in '" + d.name + "'");
        }
        int64_t end = 0;
        for (int p : offsets) {
            if (p < end) reject("overlapping relocations in '" + d.name + "'");
            end = int64_t(p) + 8;
        }
    }
    for (auto& f : functions) {
        define(f.name);
        decls[f.name] = &f;
        if (f.startup && ((f.startup != 1 && f.startup != -1) || f.result != Void ||
                          !f.params.empty() || f.variadic))
            reject("invalid static lifetime routine");
        if (f.local && f.weak) reject("a local definition cannot be weak");
        if (f.code.empty() || f.code.size() > 4000000)
            reject("invalid function size in '" + f.name + "'");
        if (f.params.size() > 4096 || std::ranges::find(f.params, Void) != f.params.end())
            reject("invalid parameter list in '" + f.name + "'");
    }
    for (auto& f : functions) {
        int n = int(f.code.size());
        int maxId = f.maxId();
        if (maxId > n * 16 + 1024) reject("sparse register numbers in '" + f.name + "'");
        vector<int> defsAt(maxId + 1, -1);
        auto labels = f.labels();
        int labelCount = 0;
        uint64_t frame = 0;
        for (int i = 0; i < n; ++i) {
            auto& x = f.code[i];
            auto bad = [&](string msg) {
                reject(f.name + " at instruction " + to_string(i) + ": " + msg, x.loc);
            };
            if (x.dst < 0 || (x.dst == 0) != (x.type == Void)) bad("invalid result register");
            if (x.dst && defsAt[x.dst] != -1) bad("duplicate register definition");
            if (x.dst) defsAt[x.dst] = i;
            if (x.op == Label || x.op == Jump || x.op == Branch) {
                if (x.imm < 1 || x.imm > INT_MAX || !labels.contains(x.imm)) bad("invalid label");
                if (x.op == Label) ++labelCount;
                if (x.op == Branch && !labels.contains(x.extra)) bad("invalid false label");
            }
            if (x.op >= End && x.op <= Guard && target.arch != Target::VM)
                bad("checked operation requires the VM target");
            if (x.op == Addr || x.op == Call)
                symbol(x.symbol);
            else if (!x.symbol.empty())
                bad("unexpected symbol");
            if (x.op == Alloc) {
                if (x.imm <= 0 || x.imm > INT_MAX || x.extra < 1 || x.extra > 16 ||
                    !std::has_single_bit(unsigned(x.extra)))
                    bad("invalid allocation");
                frame += alignUp(x.imm, 16);
            }
            if ((x.op == Copy || x.op == Fill) && (x.imm <= 0 || x.imm > INT_MAX))
                bad("invalid memory span");
            if (x.vol && x.op != Load && x.op != Store) bad("volatile requires a load or store");
        }
        if (frame + 8ull * maxId > INT_MAX / 2) reject("frame too large in '" + f.name + "'");
        if (size_t(labelCount) != labels.size()) reject("duplicate labels in '" + f.name + "'");
        Graph g(f);
        if (g.blocks.back().live && !terminal(f.code.back().op))
            reject("control falls off end of IR function '" + f.name + "'");
        for (int i = 0; i < n; ++i) {
            auto& x = f.code[i];
            auto check = [&](bool ok, string_view msg) {
                if (!ok)
                    reject(f.name + " at instruction " + to_string(i) + " (" + string(name(x.op)) +
                               "): " + string(msg),
                           x.loc);
            };
            for (auto a : x.args) {
                check(a > 0 && a <= maxId && defsAt[a] >= 0, "undefined register");
                int d = defsAt[a];
                if (g.blocks[g.which[i]].live) {
                    check(g.which[d] == g.which[i] ? d < i : g.dominates(g.which[d], g.which[i]),
                          "definition does not dominate use");
                }
            }
            auto arg = [&](size_t j) { return f.code[defsAt[x.args.at(j)]].type; };
            auto arity = [&](size_t k) { check(x.args.size() == k, "wrong operand count"); };
            Type t = x.type;
            switch (x.op) {
            case Nop:
            case Label:
            case Jump:
            case Trap:
                arity(0);
                check(!t, "unexpected result");
                break;
            case End:
            case Freeze:
                arity(1);
                check(!t && arg(0) == Ptr, "expected lifetime address");
                break;
            case Bounds:
                arity(1);
                check(t == Ptr && arg(0) == Ptr && x.imm > 0, "expected byte extent");
                break;
            case Distance:
                arity(2);
                check(t == I64 && arg(0) == Ptr && arg(1) == Ptr, "expected pointer difference");
                break;
            case Guard:
                arity(1);
                check(!t && arg(0) == Bool, "invalid semantic check");
                break;
            case Branch:
                arity(1);
                check(!t && arg(0) == Bool, "expected boolean condition");
                break;
            case Ret:
                arity(f.result != Void);
                check(!t && (!f.result || arg(0) == f.result), "incorrect return type");
                break;
            case Arg:
                arity(0);
                check(uint64_t(x.imm) < f.params.size() && t == f.params[x.imm],
                      "parameter mismatch");
                break;
            case Alloc:
            case Addr:
                arity(0);
                check(t == Ptr, "expected pointer result");
                break;
            case Const:
                arity(0);
                check(t, "missing constant type");
                break;
            case BitCast:
                arity(1);
                check(t && size(t) == size(arg(0)) && t != Ptr && arg(0) != Ptr,
                      "bitcast requires equal-width non-pointer representations");
                break;
            case AtomicFence:
                arity(0);
                check(!t, "atomic fence must not produce a value");
                break;
            case AtomicExchange:
            case AtomicCompare:
                arity(x.op == AtomicCompare ? 3 : 2);
                check(t && arg(0) == Ptr && arg(1) == t && (x.op != AtomicCompare || arg(2) == t),
                      "invalid atomic read-modify-write");
                break;
            case AtomicLoad:
            case Load:
                arity(1);
                check(t && arg(0) == Ptr, "invalid load");
                break;
            case AtomicStore:
            case Store:
                arity(2);
                check(!t && arg(0) == Ptr, "invalid store");
                break;
            case Copy:
            case Fill:
                arity(2);
                check(!t && arg(0) == Ptr && arg(1) == (x.op == Copy ? Ptr : U8),
                      "invalid memory operation");
                break;
            case Cast:
                arity(1);
                check(t, "missing cast type");
                break;
            case Not:
            case Neg:
                arity(1);
                check(t == arg(0) && t != Ptr && (x.op != Not || !floating(t)),
                      "invalid unary operand");
                break;
            case Call:
            case Indirect: {
                int first = x.op == Indirect;
                int argc = int(x.args.size()) - first;
                check(argc >= 0 && argc <= 4096 && (!first || arg(0) == Ptr), "invalid call");
                check(x.extra >= 0 && x.extra <= argc + 1, "invalid variadic boundary");
                if (x.op == Indirect) break;
                if (auto it = decls.find(x.symbol); it != decls.end()) {
                    auto& fn = *it->second;
                    check(fn.result == t && size_t(argc) >= fn.params.size() &&
                              (fn.variadic || size_t(argc) == fn.params.size()),
                          "call signature mismatch");
                    for (size_t k = 0; k < fn.params.size(); ++k)
                        check(fn.params[k] == arg(k), "argument type mismatch");
                } else
                    check(!defs.contains(x.symbol), "cannot call a data object");
                break;
            }
            default:
                arity(2);
                if (x.op == Add && arg(0) == Ptr) {
                    check(t == Ptr && arg(1) == I64, "pointer offset must be i64");
                    break;
                }
                check(arg(0) == arg(1) && t == (comparison(x.op) ? Bool : arg(0)), "type mismatch");
                check(!floating(arg(0)) || x.op < Mod || comparison(x.op),
                      "invalid floating-point operation");
                check(arg(0) != Ptr || comparison(x.op), "invalid pointer operation");
            }
        }
    }
}
Json analyze(const Module& m) {
    Json::Array functions;
    for (auto& f : m.functions) {
        Graph g(f);
        Json::Array blocks, calls;
        int64_t storage = 0;
        for (auto& x : f.code) {
            if (x.op == Call) calls.emplace_back(x.symbol);
            if (x.op == Alloc) storage += x.imm;
        }
        for (size_t i = 0; i < g.blocks.size(); ++i) {
            auto& b = g.blocks[i];
            Json::Array succ, back;
            for (int j : b.succ) {
                succ.emplace_back(j);
                if (b.live && g.dominates(j, i)) back.emplace_back(j);
            }
            blocks.push_back({{"id", int(i)},
                              {"begin", b.begin},
                              {"end", b.end},
                              {"reachable", b.live},
                              {"idom", b.idom},
                              {"successors", succ},
                              {"back_edges", back}});
        }
        functions.push_back({{"name", f.name},
                             {"blocks", blocks},
                             {"calls", calls},
                             {"local_bytes", storage},
                             {"instructions", int(f.code.size())}});
    }
    return m.dialect.describe({{"format", "cfcpp.analysis/1"},
                               {"functions", std::move(functions)},
                               {"target", m.target.name()}});
}
} // namespace cf::ir
