#include "ir/vm.hpp"
#include <algorithm>
#include <unordered_set>

namespace cf::ir {
namespace {
string pack(uint64_t v, int n) {
    string bytes;
    for (int i = 0; i < n; ++i)
        bytes += char(v >> (i * 8));
    return bytes;
}
} // namespace
[[noreturn]] void VM::error(string s) const {
    fail(loc, std::move(s), strict ? "E.constexpr" : "E.vm");
}
uint64_t VM::alloc(size_t n, bool init, bool writable) {
    if (used > memoryLimit || n > memoryLimit - used || memory.size() >= 1000000)
        error("evaluation memory limit exceeded");
    uint64_t p = next;
    next += alignUp(n, 16) + 16;
    used += n;
    memory.emplace(p, Region{string(n, '\0'), string(n, char(init)), writable});
    return p;
}
std::pair<VM::Region*, size_t> VM::resolve(uint64_t p, size_t n, bool writing) {
    auto it = memory.upper_bound(p);
    if (it == memory.begin()) error("null or invalid pointer");
    auto& r = (--it)->second;
    size_t offset = p - it->first;
    if (offset > r.bytes.size() || n > r.bytes.size() - offset)
        error("out-of-bounds access or expired storage");
    if (writing && !r.writable) error("modification of a read-only object");
    return {&r, offset};
}
string VM::read(uint64_t p, size_t n) {
    auto [r, o] = resolve(p, n);
    if (string_view(r->initialized).substr(o, n).contains('\0'))
        error("read of an uninitialized object");
    return r->bytes.substr(o, n);
}
void VM::write(uint64_t p, string_view bytes) {
    auto [r, o] = resolve(p, bytes.size(), true);
    r->bytes.replace(o, bytes.size(), bytes);
    r->initialized.replace(o, bytes.size(), bytes.size(), '\1');
}
uint64_t VM::address(const string& sym) const {
    auto it = addresses.find(sym);
    if (it == addresses.end()) error("unresolved symbol '" + sym + "'");
    return it->second;
}
VM::VM(const Module& m, bool constexprMode) : mod(m), strict(constexprMode) {
    for (auto& f : m.functions) {
        fns[f.name] = &f;
        auto p = 0x4000000000000000ull + 16 * indirect.size();
        indirect[p] = f.name;
        addresses[f.name] = p;
    }
    for (auto& d : m.data) {
        auto p = alloc(d.bytes.size(), true, !d.readonly);
        addresses[d.name] = p;
        memory.at(p).bytes = d.bytes;
    }
    for (auto& d : m.data)
        for (auto& r : d.fixups)
            memory.at(address(d.name))
                .bytes.replace(r.offset, 8, pack(address(r.symbol) + r.addend, 8));
}
uint64_t VM::run(const string& name, const vector<uint64_t>& args) {
    return invoke(name, args, 0);
}
uint64_t VM::builtin(const string& name, const vector<uint64_t>& args) {
    if (!strict && args.size() == 1 && (name == "puts" || name == "putchar" || name == "strlen")) {
        if (output.size() >= memoryLimit) error("output limit exceeded");
        if (name == "putchar") {
            output += char(args[0]);
            return uint8_t(args[0]);
        }
        uint64_t i = 0;
        while (char c = read(args[0] + i, 1)[0]) {
            if (++steps > limit) error("evaluation step limit exceeded");
            if (name == "puts") output += c;
            ++i;
        }
        if (name == "strlen") return i;
        output += '\n';
        return 0;
    }
    if (!strict && name == "malloc" && args.size() == 1) return alloc(args[0]);
    if (!strict && name == "free" && args.size() == 1) {
        if (args[0]) {
            auto it = memory.find(args[0]);
            if (it == memory.end()) error("invalid deallocation");
            used -= it->second.bytes.size();
            memory.erase(it);
        }
        return 0;
    }
    error("call to unavailable function '" + name + "'");
}
uint64_t VM::invoke(const string& name, const vector<uint64_t>& args, int depth) {
    if (depth >= depthLimit) error("evaluation call depth exceeded");
    if (!fns.contains(name)) return builtin(name, args);
    auto& f = *fns.at(name);
    if (strict && !f.constant && depth > 0) error("call to non-constexpr function '" + name + "'");
    if (args.size() < f.params.size() || (!f.variadic && args.size() != f.params.size()))
        error("argument count mismatch for '" + name + "'");
    auto labels = f.labels();
    auto types = f.types();
    vector<uint64_t> values(types.size());
    vector<uint64_t> locals;
    vector<uint64_t> slots(types.size());
    for (size_t pc = 0; pc < f.code.size();) {
        auto& x = f.code[pc++];
        loc = x.loc;
        if (++steps > limit) error("evaluation step limit exceeded");
        if (x.vol && strict) error("volatile access in a constant expression");
        int r = x.args.empty() ? 0 : x.args[0];
        int s = x.args.size() < 2 ? 0 : x.args[1];
        uint64_t a = values[r], b = values[s], v = 0;
        switch (x.op) {
        case Nop:
        case Label:
            continue;
        case Arg:
            v = args.at(x.imm);
            break;
        case Const:
            v = x.imm;
            break;
        case Alloc:
            if (!slots[x.dst]) {
                v = slots[x.dst] = alloc(x.imm);
                locals.push_back(v);
            } else {
                v = slots[x.dst];
                memory.at(v).initialized.assign(x.imm, '\0');
            }
            break;
        case Addr:
            v = address(x.symbol) + x.imm;
            break;
        case Load: {
            auto bytes = read(a, size(x.type));
            for (int i = int(bytes.size()) - 1; i >= 0; --i)
                v = (v << 8) | uint8_t(bytes[i]);
            break;
        }
        case Store:
            write(a, pack(b, size(types[s])));
            continue;
        case Copy: {
            auto [src, off] = resolve(b, x.imm);
            auto [dest, pos] = resolve(a, x.imm, true);
            dest->bytes.replace(pos, x.imm, src->bytes.substr(off, x.imm));
            dest->initialized.replace(pos, x.imm, src->initialized.substr(off, x.imm));
            continue;
        }
        case Fill:
            resolve(a, x.imm, true);
            write(a, string(x.imm, char(b)));
            continue;
        case Call:
        case Indirect: {
            vector<uint64_t> params;
            for (size_t k = x.op == Indirect; k < x.args.size(); ++k)
                params.push_back(values[x.args[k]]);
            if (x.op == Indirect && !indirect.contains(a)) error("invalid indirect call");
            v = invoke(x.op == Indirect ? indirect.at(a) : x.symbol, params, depth + 1);
            break;
        }
        case Jump:
            pc = labels.at(x.imm);
            continue;
        case Branch:
            pc = labels.at(a ? x.imm : x.extra);
            continue;
        case Ret:
            for (auto p : locals) {
                used -= memory.at(p).bytes.size();
                memory.erase(p);
            }
            return a;
        case Trap:
            error("execution reached a trap in '" + name + "'");
        default: {
            auto result = evaluate(x.op, types[r], x.type, a, b, strict);
            if (!result)
                error("invalid arithmetic in '" + string(ir::name(x.op)) +
                      "' (overflow, invalid shift, conversion or division by zero)");
            v = *result;
            break;
        }
        }
        if (x.dst) values[x.dst] = normalize(v, x.type);
    }
    error("execution reached the end of '" + name + "'");
}
} // namespace cf::ir
