#include "backend/backend.hpp"
#include <bit>
#include <climits>

namespace cf::backend {
namespace {
struct X64 : Encoder {
    using Encoder::Encoder;
    static constexpr int ax = 0, cx = 1, dx = 2, sp = 4, bp = 5;
    void bytes(std::initializer_list<unsigned> data) {
        for (auto b : data)
            out.u8(b);
    }
    void rex(bool wide, int reg, int rm) {
        unsigned p = 0x40 | (wide ? 8 : 0) | (reg & 8 ? 4 : 0) | (rm & 8 ? 1 : 0);
        if (p != 0x40) out.u8(p);
    }
    void modrm(int mod, int reg, int rm) { out.u8((mod << 6) | ((reg & 7) << 3) | (rm & 7)); }
    void memory(int reg, int base, int disp) {
        bool shortDisp = disp >= -128 && disp <= 127;
        modrm(shortDisp ? 1 : 2, reg, base);
        if ((base & 7) == 4) out.u8(0x24);
        if (shortDisp)
            out.u8(disp);
        else
            out.u32(disp);
    }
    void stack(bool load, int reg, int offset, int base = sp) {
        rex(true, reg, base);
        out.u8(load ? 0x8b : 0x89);
        memory(reg, base, offset);
    }
    void fpStack(bool load, int reg, int offset, Type t) {
        out.u8(t == F32 ? 0xf3 : 0xf2);
        rex(false, reg, sp);
        bytes({0x0f, load ? 0x10u : 0x11u});
        memory(reg, sp, offset);
    }
    void get(int v, int reg = ax) { stack(true, reg, frame.value[v]); }
    void save(int v) { stack(false, ax, frame.value[v]); }
    void literal(uint64_t v, int reg = ax) {
        if (v <= UINT32_MAX) {
            rex(false, 0, reg);
            out.u8(0xb8 + (reg & 7));
            out.u32(v);
        } else if (uint64_t(int64_t(int32_t(v))) == v) {
            rex(true, 0, reg);
            out.u8(0xc7);
            modrm(3, 0, reg);
            out.u32(v);
        } else {
            rex(true, 0, reg);
            out.u8(0xb8 + (reg & 7));
            out.u64(v);
        }
    }
    void extend(Type t) {
        switch (t) {
        case Bool:
            bytes({0x48, 0x85, 0xc0, 0x0f, 0x95, 0xc0, 0x0f, 0xb6, 0xc0});
            break;
        case I8:
            bytes({0x48, 0x0f, 0xbe, 0xc0});
            break;
        case U8:
            bytes({0x0f, 0xb6, 0xc0});
            break;
        case I16:
            bytes({0x48, 0x0f, 0xbf, 0xc0});
            break;
        case U16:
            bytes({0x0f, 0xb7, 0xc0});
            break;
        case I32:
            bytes({0x48, 0x63, 0xc0});
            break;
        case U32:
        case F32:
            bytes({0x89, 0xc0});
            break;
        default:
            break;
        }
    }
    void load(Type t) {
        switch (t) {
        case Bool:
        case U8:
            bytes({0x0f, 0xb6, 0x00});
            break;
        case I8:
            bytes({0x48, 0x0f, 0xbe, 0x00});
            break;
        case U16:
            bytes({0x0f, 0xb7, 0x00});
            break;
        case I16:
            bytes({0x48, 0x0f, 0xbf, 0x00});
            break;
        case I32:
            bytes({0x48, 0x63, 0x00});
            break;
        case U32:
        case F32:
            bytes({0x8b, 0x00});
            break;
        default:
            bytes({0x48, 0x8b, 0x00});
            break;
        }
    }
    void atomicWrite(const Inst& x) {
        bool compare = x.op == AtomicCompare;
        Type type = types[x.args[1]];
        int width = size(type);
        get(x.args[0], cx);
        get(x.args[1]);
        if (compare) {
            get(x.args[2], dx);
            out.u8(0xf0); // lock cmpxchg [rcx],rdx
        }
        if (width == 2) out.u8(0x66);
        if (width == 8) out.u8(0x48);
        if (compare) {
            bytes({0x0f, width == 1 ? 0xb0u : 0xb1u});
            modrm(0, dx, cx);
        } else {
            // xchg with a memory operand is implicitly locked.
            out.u8(width == 1 ? 0x86 : 0x87);
            modrm(0, ax, cx);
        }
        if (x.dst) {
            if (type == Bool)
                bytes({0x0f, 0xb6, 0xc0});
            else
                extend(type);
            save(x.dst);
        }
    }
    void store(Type t) {
        if (size(t) == 2) out.u8(0x66);
        if (size(t) == 8) out.u8(0x48);
        bytes({size(t) == 1 ? 0x88u : 0x89u, 0x08}); // mov [rax],rcx
    }
    void branch(int label, bool conditional = false) {
        if (conditional)
            bytes({0x0f, 0x85});
        else
            out.u8(0xe9);
        branches.emplace_back(out.pos(), label);
        out.u32(0);
    }
    int skip(int cc) {
        out.u8(cc);
        int p = out.pos();
        out.u8(0);
        return p;
    }
    void here(int p) {
        if (out.pos() - p - 1 > 127) fail("internal x64 short jump out of range");
        out.patch(p, out.pos() - p - 1, 1);
    }
    void copy(const Inst& x) {
        get(x.args[0]);
        get(x.args[1], cx);
        literal(x.imm, dx);
        int loop = out.pos();
        if (x.op == Copy)
            bytes({0x44, 0x8a, 0x11, 0x44, 0x88, 0x10, 0x48, 0xff, 0xc1});
        else
            bytes({0x88, 0x08});
        bytes({0x48, 0xff, 0xc0, 0x48, 0xff, 0xca, 0x75});
        out.u8(loop - int(out.pos()) - 1);
    }
    void arguments() {
        for (auto& x : frame.fn.code)
            if (x.op == Arg) {
                auto& p = frame.incoming.args[x.imm];
                int to = frame.value[x.dst];
                if (p.reg == -1) {
                    stack(true, ax, 16 + p.stack, bp);
                    stack(false, ax, to);
                } else if (p.fp)
                    fpStack(false, p.reg, to, x.type);
                else
                    stack(false, p.reg, to);
            }
        for (auto& x : frame.fn.code)
            if (x.op == Arg && size(x.type) < 8) {
                get(x.dst);
                extend(x.type == Bool ? U8 : x.type);
                save(x.dst);
            }
    }
    void call(const Inst& x) {
        auto sig = frame.call(x);
        bool win = target.os == Target::Windows;
        static constexpr int winRegs[] = {1, 2, 8, 9};
        for (size_t i = 0; i < sig.args.size(); ++i) {
            int a = x.args[i + (x.op == Indirect)];
            auto& p = sig.args[i];
            if (p.reg < 0) {
                get(a);
                stack(false, ax, p.stack);
            } else if (p.fp) {
                fpStack(true, p.reg, frame.value[a], types[a]);
                if (win && x.extra) get(a, winRegs[i]);
            } else
                get(a, p.reg);
        }
        if (!win && x.extra) literal(sig.fp);
        if (x.op == Call) {
            out.u8(0xe8);
            out.ref(CallTarget, x.symbol);
            out.u32(0);
        } else {
            get(x.args[0], 11);
            bytes({0x41, 0xff, 0xd3});
        }
        if (floating(x.type))
            fpStack(false, 0, frame.value[x.dst], x.type);
        else if (x.dst) {
            extend(x.type == Bool ? U8 : x.type);
            save(x.dst);
        }
    }
    void fpOp(Op op, Type t) {
        if (comparison(op)) {
            if (t == F64) out.u8(0x66);
            bytes({0x0f, 0x2e, 0xc1}); // unordered sets ZF, PF and CF
            constexpr unsigned cc[] = {4, 5, 2, 6, 7, 3};
            bytes({0x0f, 0x90 + cc[op - Eq], 0xc0});
            if (op <= Le) {
                bytes({0x0f, op == Ne ? 0x9au : 0x9bu, 0xc1, op == Ne ? 0x08u : 0x20u, 0xc8});
            }
            bytes({0x0f, 0xb6, 0xc0});
            return;
        }
        constexpr unsigned ins[] = {0x58, 0x5c, 0x59, 0x5e};
        bytes({t == F32 ? 0xf3u : 0xf2u, 0x0f, ins[op - Add], 0xc1});
    }
    void cast(const Inst& x) {
        int a = x.args[0];
        Type from = types[a], to = x.type;
        if (floating(from)) {
            fpStack(true, 0, frame.value[a], from);
            unsigned prefix = from == F32 ? 0xf3 : 0xf2;
            if (floating(to)) {
                if (from != to) bytes({prefix, 0x0f, 0x5a, 0xc0});
            } else if (to == Bool) {
                bytes({0x0f, 0x57, 0xc9}); // xorps xmm1,xmm1
                fpOp(Ne, from);
            } else {
                if (to == U64 || to == Ptr) {
                    literal(from == F32 ? 0x5f000000ull : 0x43e0000000000000ull, cx);
                    bytes({0x66, 0x48, 0x0f, 0x6e, 0xc9});
                    if (from == F64) out.u8(0x66);
                    bytes({0x0f, 0x2e, 0xc1});
                    int below = skip(0x72);
                    bytes({prefix, 0x0f, 0x5c, 0xc1, prefix, 0x48, 0x0f, 0x2c, 0xc0, 0x48, 0x0f,
                           0xba, 0xe8, 63});
                    int done = skip(0xeb);
                    here(below);
                    bytes({prefix, 0x48, 0x0f, 0x2c, 0xc0});
                    here(done);
                } else
                    bytes({prefix, 0x48, 0x0f, 0x2c, 0xc0});
                extend(to);
            }
        } else {
            get(a);
            if (!floating(to))
                extend(to);
            else {
                unsigned prefix = to == F32 ? 0xf3 : 0xf2;
                if (from == U64 || from == Ptr) {
                    bytes({0x48, 0x85, 0xc0});
                    int small = skip(0x79);
                    bytes({0x48, 0x89,   0xc1, 0x48, 0xd1, 0xe8, 0x83,   0xe1, 1,    0x48, 0x09,
                           0xc8, prefix, 0x48, 0x0f, 0x2a, 0xc0, prefix, 0x0f, 0x58, 0xc0});
                    int done = skip(0xeb);
                    here(small);
                    bytes({prefix, 0x48, 0x0f, 0x2a, 0xc0});
                    here(done);
                } else
                    bytes({prefix, 0x48, 0x0f, 0x2a, 0xc0});
            }
        }
        if (floating(to))
            fpStack(false, 0, frame.value[x.dst], to);
        else
            save(x.dst);
    }
    void arithmetic(const Inst& x) {
        int a = x.args[0];
        Type t = types[a];
        if (floating(t) && binary(x.op)) {
            fpStack(true, 0, frame.value[a], t);
            fpStack(true, 1, frame.value[x.args[1]], t);
            fpOp(x.op, t);
            if (comparison(x.op))
                save(x.dst);
            else
                fpStack(false, 0, frame.value[x.dst], t);
            return;
        }
        get(a);
        if (binary(x.op)) get(x.args[1], cx);
        switch (x.op) {
        case Neg:
            if (floating(t))
                bytes({0x48, 0x0f, 0xba, 0xf8, t == F32 ? 31u : 63u});
            else
                bytes({0x48, 0xf7, 0xd8});
            break;
        case Not:
            bytes({0x48, 0xf7, 0xd0});
            break;
        case Add:
            bytes({0x48, 0x01, 0xc8});
            break;
        case Sub:
            bytes({0x48, 0x29, 0xc8});
            break;
        case Mul:
            bytes({0x48, 0x0f, 0xaf, 0xc1});
            break;
        case Div:
        case Mod:
            if (sign(t))
                bytes({0x48, 0x99, 0x48, 0xf7, 0xf9});
            else
                bytes({0x31, 0xd2, 0x48, 0xf7, 0xf1});
            if (x.op == Mod) bytes({0x48, 0x89, 0xd0});
            break;
        case BitAnd:
            bytes({0x48, 0x21, 0xc8});
            break;
        case BitOr:
            bytes({0x48, 0x09, 0xc8});
            break;
        case BitXor:
            bytes({0x48, 0x31, 0xc8});
            break;
        case Shl:
            bytes({0x48, 0xd3, 0xe0});
            break;
        case Shr:
            bytes({0x48, 0xd3, sign(t) ? 0xf8u : 0xe8u});
            break;
        default: {
            constexpr unsigned sc[] = {4, 5, 12, 14, 15, 13}, uc[] = {4, 5, 2, 6, 7, 3};
            auto cc = (sign(t) ? sc : uc)[x.op - Eq];
            bytes({0x48, 0x39, 0xc8, 0x0f, 0x90 + cc, 0xc0, 0x0f, 0xb6, 0xc0});
        }
        }
        if (!comparison(x.op)) extend(t);
        save(x.dst);
    }
    void run() {
        bytes({0x55, 0x48, 0x89, 0xe5}); // push rbp; mov rbp,rsp
        if (frame.bytes) {
            if (target.os == Target::Windows && frame.bytes >= 4096) {
                literal(frame.bytes, 11);
                auto loop = out.pos();
                bytes({0x49, 0x81, 0xfb, 0, 0x10, 0, 0});
                int small = skip(0x72);
                bytes({0x48, 0x81, 0xec, 0, 0x10, 0, 0, 0x85, 0x04, 0x24, 0x49, 0x81, 0xeb, 0, 0x10,
                       0, 0, 0xeb});
                out.u8(loop - out.pos() - 1);
                here(small);
                bytes({0x4c, 0x29, 0xdc});
            } else {
                bytes({0x48, 0x81, 0xec});
                out.u32(frame.bytes);
            }
        }
        arguments();
        for (auto& x : frame.fn.code) {
            note(x);
            switch (x.op) {
            case Nop:
            case Arg:
                break;
            case Label:
                labels[x.imm] = out.pos();
                break;
            case Const:
                literal(normalize(x.imm, x.type));
                save(x.dst);
                break;
            case Alloc:
                bytes({0x48, 0x8d});
                memory(ax, sp, frame.object[x.dst]);
                save(x.dst);
                break;
            case Addr:
                bytes({0x48, 0x8d, 0x05});
                out.ref(Pc32, x.symbol);
                out.u32(0);
                if (x.imm) {
                    literal(x.imm, cx);
                    bytes({0x48, 0x01, 0xc8});
                }
                save(x.dst);
                break;
            case BitCast:
                get(x.args[0]);
                extend(x.type);
                save(x.dst);
                break;
            case AtomicStore:
            case AtomicExchange:
            case AtomicCompare:
                atomicWrite(x);
                break;
            case AtomicFence:
                bytes({0x0f, 0xae, 0xf0});
                break;
            case AtomicLoad:
            case Load:
                get(x.args[0]);
                load(x.type);
                save(x.dst);
                break;
            case Store:
                get(x.args[0]);
                get(x.args[1], cx);
                store(types[x.args[1]]);
                break;
            case Copy:
            case Fill:
                copy(x);
                break;
            case Jump:
                branch(x.imm);
                break;
            case Branch:
                get(x.args[0]);
                bytes({0x48, 0x85, 0xc0});
                branch(x.imm, true);
                branch(x.extra);
                break;
            case Trap:
                bytes({0x0f, 0x0b});
                break;
            case Ret:
                if (!x.args.empty()) {
                    Type t = types[x.args[0]];
                    if (floating(t))
                        fpStack(true, 0, frame.value[x.args[0]], t);
                    else
                        get(x.args[0]);
                }
                bytes({0xc9, 0xc3});
                break;
            case Cast:
                cast(x);
                break;
            case Call:
            case Indirect:
                call(x);
                break;
            default:
                arithmetic(x);
            }
        }
        for (auto [offset, label] : branches)
            out.patch(offset, labels.at(label) - offset - 4);
    }
};
} // namespace
void x64(Image& im, const Function& f) {
    X64(im, f).run();
}
} // namespace cf::backend
