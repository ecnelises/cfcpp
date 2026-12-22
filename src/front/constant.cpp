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
bool dataInit(Context& ctx, ir::Data& d, size_t pos, Ty type, Expr init) {
    if (!init) return true;
    if (type->ref() || init->text == "initializer_list" ||
        (type->object() && type->record->polymorphic()))
        return false;
    if (init->kind == N::String && type->array()) {
        auto it = std::ranges::find(ctx.strings, init->text, &ir::Data::name);
        if (it == ctx.strings.end()) return false;
        d.bytes.replace(pos, it->bytes.size(), it->bytes);
        return true;
    }
    if (init->kind == N::Init && type->aggregate()) {
        for (size_t j = 0; j < init->children.size(); ++j) {
            auto f = type->array() ? nullptr : init->var ? init->var : type->record->fields.at(j);
            auto elem = f ? f->type : type->elem;
            if (!dataInit(ctx, d, pos + (f ? size_t(f->offset) : j * elem->size()), elem,
                          init->arg(j)))
                return false;
        }
        return true;
    }
    if (type->aggregate()) return false;
    auto value = quick(init);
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
ir::Data storage(const Variable& v) {
    auto t = v.type;
    ir::Data data{v.symbol, string(t->ref() ? 8 : t->size(), '\0'), t->ref() ? 8 : t->align(),
                  v.isStatic, t->isConst || t->ref() || (t->array() && t->elem->isConst)};
    data.weak = v.inlineStorage;
    return data;
}
void addGlobals(Context& ctx, ir::Module& module, bool complete) {
    module.data = ctx.strings;
    emitExceptions(ctx, module, !complete);
    emitTables(ctx, module, !complete);
    for (auto& v : ctx.variables) {
        if (v.storage != Storage::Global || v.external || v.binding) continue;
        if (v.image) {
            auto& d = module.data.emplace_back(*v.image);
            if (!complete && !v.constant && !v.folded && !v.type->ref()) d.readonly = false;
        } else if (complete) {
            auto& d = module.data.emplace_back(storage(v));
            if (v.init) {
                d.readonly = false;
            }
        } else if (v.type && !v.type->incomplete() && v.type->size() <= 1 << 20 &&
                   !v.symbol.empty()) {
            // Addresses of static objects may participate in constant expressions
            // even when their values are not usable in constant expressions.
            module.data.emplace_back(storage(v)).readonly = false;
        }
    }
}
bool initialized(Ty t, string_view mask) {
    if (t->array()) {
        for (int i = 0; i < t->count; ++i)
            if (!initialized(t->elem, mask.substr(i * t->elem->size()))) return false;
    } else if (t->object()) {
        for (auto field : t->record->fields) {
            if (!initialized(field->type, mask.substr(field->offset))) return false;
            if (t->record->isUnion) break;
        }
    } else if (mask.substr(0, t->ref() ? 8 : t->size()).contains('\0'))
        return false;
    return true;
}
[[noreturn]] void constantFailure(const Error& cause, const Loc& use, string message) {
    bool outer = !cause.loc || (use && use.file != cause.loc.file);
    Error error(outer ? use : cause.loc, std::move(message) + cause.what(), "E.constexpr");
    if (outer && cause.loc) error.notes.emplace_back(cause.loc, "constant evaluation failed here");
    error.notes.insert(error.notes.end(), cause.notes.begin(), cause.notes.end());
    throw error;
}
ir::Module evaluationContext(Context& ctx) {
    ir::Module m;
    m.target = {Target::VM, Target::Virtual};
    m.dialect = ctx.opt.dialect;
    addGlobals(ctx, m, false);
    for (auto& fn : ctx.functions)
        if (fn.constant && fn.body) Lower(ctx, m, true).function(fn);
    return m;
}
} // namespace
void staticInitialize(Context& ctx, Variable& var, bool required) {
    auto init = var.folded ? var.folded : var.init;
    if (!init || var.external) return;
    auto d = storage(var);
    try {
        if (!dataInit(ctx, d, 0, var.type, init)) {
            auto m = evaluationContext(ctx);
            Lower evaluator(ctx, m, true);
            evaluator.out.name = ".Lcf.initialize";
            evaluator.out.constant = true;
            evaluator.out.params.push_back(ir::Ptr);
            evaluator.b.loc = var.loc;
            int dest = evaluator.b.emit(ir::Arg, ir::Ptr);
            evaluator.init(dest, var.type, init);
            evaluator.finishTemps();
            evaluator.b.emit(ir::Ret);
            m.verify();
            ir::VM vm(m, true);
            auto mask = vm.materialize(evaluator.out.name, d);
            if (required && !initialized(var.type, mask))
                fail(var.loc, "uninitialized subobject in constant initializer", "E.constexpr");
        }
        var.image = std::move(d);
    } catch (const Error& ex) {
        if (required)
            constantFailure(ex, var.loc, "constant initialization of '" + var.name + "' failed: ");
    }
}
std::optional<Constant> tryConstant(Context& ctx, Expr e, bool required) {
    if (auto c = quick(e)) return c;
    if (!e || !e->type || (!e->type->scalar() && e->type->k != K::Void)) {
        if (required)
            fail(e ? e->loc : Loc{}, "expected a scalar constant expression", "E.constexpr");
        return {};
    }
    try {
        auto m = evaluationContext(ctx);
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
        if (required) constantFailure(ex, e->loc, "not a constant expression: ");
        return {};
    }
}
uint64_t constant(Context& ctx, Expr expr) {
    auto c = tryConstant(ctx, expr, true);
    if (!c->address.empty())
        fail(expr->loc, "expected an integral constant expression", "E.constexpr");
    return c->bits;
}
namespace {
// Preserve every externally defined function or object and static lifetime
// routine. Internal entities, implicit template instantiations and inline
// definitions need code or data only if reachable (possibly via a relocation).
void selectDefinitions(ir::Module& m, const string& entry) {
    std::unordered_set<string> used;
    vector<string> pending;
    Map<const ir::Function*> functions;
    Map<const ir::Data*> data;
    auto mark = [&](const string& name) {
        if (!name.empty() && used.insert(name).second) pending.push_back(name);
    };
    mark(entry);
    for (auto& f : m.functions) {
        functions[f.name] = &f;
        if ((!f.local && !f.weak) || f.startup) mark(f.name);
    }
    for (auto& d : m.data) {
        data[d.name] = &d;
        if (!d.local && !d.weak) mark(d.name);
    }
    while (!pending.empty()) {
        auto name = std::move(pending.back());
        pending.pop_back();
        if (auto it = functions.find(name); it != functions.end())
            for (auto& insn : it->second->code)
                mark(insn.symbol);
        if (auto it = data.find(name); it != data.end())
            for (auto& fix : it->second->fixups)
                mark(fix.symbol);
    }
    auto unused = [&](const auto& def) { return !used.contains(def.name); };
    std::erase_if(m.functions, unused);
    std::erase_if(m.data, unused);
}
bool needsDestruction(Ty t) {
    if (t->array()) return needsDestruction(t->elem);
    if (!t->object()) return false;
    for (auto f : t->record->methods)
        if (f->dtor) return true;
    if (!t->record->isUnion)
        for (auto v : t->record->fields)
            if (needsDestruction(v->type)) return true;
    return false;
}
} // namespace
ir::Module lower(Context& ctx) {
    ir::Module module;
    module.target = ctx.opt.target;
    module.dialect = ctx.opt.dialect;
    addGlobals(ctx, module, true);
    Vars begin, end;
    for (auto& v : ctx.variables) {
        if (v.storage != Storage::Global || v.external || v.binding) continue;
        if (needsDestruction(v.type)) {
            v.finalizer = ".Lcf.destroy." + to_string(end.size());
            end.push_back(&v);
        }
        if ((v.init && !v.image) || !v.finalizer.empty()) {
            if (v.blockStatic || v.inlineStorage)
                module.data.push_back({v.symbol + ".guard",
                                       string(1, 0),
                                       1,
                                       !v.inlineStorage,
                                       false,
                                       {},
                                       v.inlineStorage});
            if (!v.blockStatic) begin.push_back(&v);
        }
    }
    if (!begin.empty()) Lower(ctx, module).globals(begin);
    if (!end.empty()) {
        module.data.push_back({".Lcf.registered", string(8, 0), 8, true});
        module.data.push_back({".Lcf.destructors", string(8 * end.size(), 0), 8, true});
        for (auto v : end)
            Lower(ctx, module).finalizer(*v);
        Lower(ctx, module).finalizeAll();
    }
    for (auto& f : ctx.functions)
        if (f.body && !f.immediate) Lower(ctx, module).function(f);
    module.verify();
    selectDefinitions(module, ctx.opt.entry);
    return module;
}
} // namespace cf::front
