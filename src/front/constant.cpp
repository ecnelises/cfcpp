#include "front/lower.hpp"
#include "ir/vm.hpp"
#include <algorithm>

namespace cf::front {
namespace {
using Maybe = std::optional<Constant>;
Maybe quick(Expr e) {
    if (!e) return {};
    auto t = e->type ? e->type->irType() : ir::Void;
    switch (e->kind) {
    case N::Literal:
        return Constant{e->bits};
    case N::Name:
        if (e->var->folded && !e->type->isVolatile) return quick(e->var->folded);
        return {};
    case N::IsConstant:
        return Constant{1};
    case N::Address: {
        auto child = e->arg();
        if (child->kind == N::String) return Constant{0, child->text};
        if (child->kind == N::Name && child->var->storage == Storage::Global)
            return Constant{0, child->var->symbol};
        if (child->kind == N::Function && child->fn) return Constant{0, child->fn->symbol};
        return {};
    }
    case N::Cast:
    case N::Unary: {
        auto a = quick(e->arg());
        if (!a || !a->address.empty()) return {};
        if (e->text == "+") return a;
        if (e->text == "!") return Constant{uint64_t(!a->bits)};
        auto op = e->kind == N::Cast ? ir::Cast : e->text == "-" ? ir::Neg : ir::Not;
        auto bits = ir::evaluate(op, e->arg()->type->irType(), t, a->bits, 0, true);
        if (bits) return Constant{*bits};
        return {};
    }
    case N::Conditional: {
        auto c = quick(e->arg());
        if (c && c->address.empty()) return quick(e->arg(c->bits ? 1 : 2));
        return {};
    }
    case N::Binary: {
        auto a = quick(e->arg());
        if (!a) return {};
        if (e->text == "&&" && !a->bits) return Constant{0};
        if (e->text == "||" && a->bits) return Constant{1};
        auto b = quick(e->arg(1));
        if (!b) return {};
        if (e->text == "," || e->text == "&&" || e->text == "||") return b;
        if (!a->address.empty() || !b->address.empty() || e->arg()->type->ptr()) return {};
        auto op = operation(e->text);
        auto bits = ir::evaluate(op, e->arg()->type->irType(), t, a->bits, b->bits, true);
        if (bits) return Constant{*bits};
        return {};
    }
    default:
        return {};
    }
}
bool dataInit(Context& ctx, ir::Data& d, size_t pos, Ty type, Expr init, bool complete) {
    if (!init) return true;
    if (init->kind == N::String && type->array()) {
        auto it = std::ranges::find(ctx.strings, init->text, &ir::Data::name);
        if (it == ctx.strings.end()) return false;
        d.bytes.replace(pos, it->bytes.size(), it->bytes);
        return true;
    }
    if (init->kind == N::Init && type->aggregate()) {
        for (size_t j = 0; j < init->children.size(); ++j) {
            auto f = type->array() ? nullptr : type->record->fields.at(j);
            auto elem = f ? f->type : type->elem;
            if (!dataInit(ctx, d, pos + (f ? size_t(f->offset) : j * elem->size()), elem,
                          init->arg(j), complete))
                return false;
        }
        return true;
    }
    if (type->aggregate()) return false;
    auto value = quick(init);
    if (!value && complete) value = tryConstant(ctx, init);
    if (!value) return false;
    if (!value->address.empty()) {
        if (type->size() != 8) return false;
        d.fixups.push_back({int(pos), value->address, value->offset});
        return true;
    }
    for (int i = 0; i < std::min(type->size(), 8); ++i)
        d.bytes.at(pos + i) = char(value->bits >> (8 * i));
    return true;
}
void addGlobals(Context& ctx, ir::Module& module, bool complete) {
    module.data = ctx.strings;
    for (auto& v : ctx.variables)
        if (v.storage == Storage::Global && !v.external) {
            if (!complete && (!v.init || (!v.constant && !v.folded))) continue;
            auto t = v.type;
            ir::Data d{v.symbol, string(t->ref() ? 8 : t->size(), '\0'), t->ref() ? 8 : t->align(),
                       v.isStatic, t->isConst};
            auto init = v.folded ? v.folded : v.init;
            if (t->ref() || !dataInit(ctx, d, 0, t, init, complete)) {
                if (complete)
                    fail(v.loc, "unsupported dynamic initialization of '" + v.name + "'",
                         "E.init.dynamic");
                continue;
            }
            module.data.push_back(std::move(d));
        }
}
} // namespace
std::optional<Constant> tryConstant(Context& ctx, Expr e, bool required) {
    if (auto c = quick(e)) return c;
    if (!e || !e->type || (!e->type->scalar() && e->type->k != K::Void)) {
        if (required)
            fail(e ? e->loc : Loc{}, "expected a scalar constant expression", "E.constexpr");
        return {};
    }
    try {
        ir::Module m;
        m.target = {Target::VM, Target::Virtual};
        m.dialect = ctx.opt.dialect;
        addGlobals(ctx, m, false);
        for (auto& fn : ctx.functions)
            if (fn.constant && fn.body) Lower(ctx, m, true).function(fn);
        Lower evaluator(ctx, m, true);
        evaluator.out.name = ".Lcf.evaluate";
        evaluator.out.constant = true;
        evaluator.out.result = e->type->irType();
        auto id = evaluator.fullExpression(e);
        evaluator.b.emit(ir::Ret, ir::Void, id ? vector<int>{id} : vector<int>{});
        m.verify();
        ir::VM vm(m, true);
        uint64_t value = vm.run(".Lcf.evaluate");
        if (e->type->ptr() && value) {
            for (auto& d : m.data) {
                uint64_t addr = vm.address(d.name);
                if (value >= addr && value - addr <= d.bytes.size())
                    return Constant{0, d.name, int64_t(value - addr)};
            }
            fail(e->loc, "pointer is not a constant address", "E.constexpr");
        }
        return Constant{value};
    } catch (const Error& ex) {
        if (required)
            fail(ex.loc ? ex.loc : e->loc, "not a constant expression: " + string(ex.what()),
                 "E.constexpr");
        return {};
    }
}
uint64_t constant(Context& ctx, Expr expr) {
    auto c = tryConstant(ctx, expr, true);
    if (!c->address.empty())
        fail(expr->loc, "expected an integral constant expression", "E.constexpr");
    return c->bits;
}
ir::Module lower(Context& ctx) {
    ir::Module module;
    module.target = ctx.opt.target;
    module.dialect = ctx.opt.dialect;
    addGlobals(ctx, module, true);
    for (auto& f : ctx.functions)
        if (f.body && !f.immediate) Lower(ctx, module).function(f);
    module.verify();
    return module;
}
} // namespace cf::front
