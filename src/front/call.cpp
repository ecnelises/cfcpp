#include "front/parser.hpp"
#include <algorithm>

namespace cf::front {
Record* Parser::memberOwner(Record* r, const string& name, Loc loc) const {
    auto q = r->name + "::" + name;
    if (r->field(name) || ctx.names.contains(q) || ctx.globals.contains(q) ||
        ctx.overloads.contains(q) || ctx.generic.contains(q))
        return r;
    Record* result = nullptr;
    for (auto base : r->bases) {
        auto found = memberOwner(base->type->record, name, loc);
        if (!found) continue;
        if (result && result != found)
            fail(loc, "ambiguous inherited member '" + name + "'", "E.class.ambiguous");
        result = found;
    }
    return result;
}
Expr Parser::named(string name, Loc loc) {
    if (auto v = lookup(name)) {
        if (v->storage == Storage::Field) {
            if (!self) diagnostic(loc, "non-static field '" + name + "' requires an object");
            return member(ctx.use(self, loc), name, loc, true);
        }
        if (v->storage == Storage::Enumerator) return v->folded;
        return ctx.use(v, loc);
    }
    if (self && owner && !owner->bases.empty() && !name.contains("::") &&
        memberOwner(owner, name, loc))
        return member(ctx.use(self, loc), name, loc, true);
    if (owner && owner->lambda && owner->field("__cf_host")) {
        auto host = named("__cf_host", loc);
        Ty type = host->type->ptr() ? host->type->elem : host->type;
        if (type->record->field(name) || ctx.overloads.contains(type->record->name + "::" + name))
            return member(host, name, loc, host->type->ptr());
    }
    if (name == "__func__" && fn) {
        Quoted q;
        q.bytes = unqualified(fn->name);
        return ctx.stringNode({Kind::String, "", loc}, q);
    }
    Overloads set;
    bool generic = false;
    for (auto& path : paths(name)) {
        generic = ctx.generic.contains(path);
        if (ctx.overloads.contains(path)) set = ctx.overloads.at(path);
        if (generic && is("<"))
            for (auto def : ctx.generic.at(path))
                if (def->variable) return templateVariable(*def, loc);
        if (generic || !set.empty()) {
            name = path;
            break;
        }
    }
    if (generic || !set.empty()) {
        auto e = ctx.make(N::Function, loc, nullptr, {}, name);
        if (generic && is("<")) explicitTemplateArgs[e] = templateArgs();
        if (set.size() == 1) {
            e->fn = set.front();
            e->type = e->fn->type(ty);
            e->lvalue = true;
        }
        if (self && !set.empty() && set.front()->owner) {
            auto obj = deref(ctx.use(self, loc), loc);
            auto base = set.front()->owner;
            if (base != owner && owner && owner->offsetTo(base, false) >= 0) {
                obj = baseCast(obj, ty.qualify(base->type, obj->type->isConst),
                               owner->offsetTo(base, false));
                e->bits = 1;
            }
            e->children = {obj};
        }
        return e;
    }
    diagnostic(loc, "use of undeclared identifier '" + name + "'", "E.lookup.name");
}
Expr Parser::member(Expr object, string name, Loc loc, bool arrow) {
    if (arrow) {
        if (object->type && object->type->object()) {
            auto op = member(object, "operator->", loc, false);
            object = call(op, {}, loc);
        }
        object = deref(object, loc);
    }
    if (!object->type || !object->type->object())
        diagnostic(loc, "member access requires a class object");
    auto record = object->type->record;
    bool qualifiedCall = name.contains("::");
    Record* ownerType = nullptr;
    if (qualifiedCall) {
        auto selected = lookupType(scopeOf(name));
        if (!selected || !selected->object()) diagnostic(loc, "invalid member qualifier");
        ownerType = selected->record;
        name = unqualified(name);
    } else if (!record->bases.empty())
        ownerType = memberOwner(record, name, loc);
    if (ownerType && ownerType != record) {
        int delta = record->offsetTo(ownerType, owner != record);
        if (delta < 0)
            diagnostic(loc, "ambiguous or inaccessible base member", "E.class.conversion");
        object = baseCast(
            object, ty.qualify(ownerType->type, object->type->isConst, object->type->isVolatile),
            delta);
        record = ownerType;
    }
    if (auto field = record->field(name)) {
        auto type = field->type;
        if (type->ref())
            type = type->elem;
        else
            type = ty.qualify(type, object->type->isConst && !field->mutableField,
                              object->type->isVolatile);
        auto result = ctx.make(N::Field, loc, type, {object}, name);
        result->var = field;
        result->lvalue = object->lvalue || field->type->ref();
        result->xvalue = !result->lvalue;
        return result;
    }
    string qualified = record->name + "::" + name;
    if (ctx.globals.contains(qualified)) return ctx.use(ctx.globals.at(qualified), loc);
    if (!ctx.overloads.contains(qualified) && !ctx.generic.contains(qualified))
        diagnostic(loc, "'" + record->name + "' has no member named '" + name + "'",
                   "E.lookup.member");
    auto result = ctx.make(N::Function, loc, nullptr, {object}, qualified);
    result->bits = qualifiedCall;
    if (ctx.generic.contains(qualified) && is("<")) explicitTemplateArgs[result] = templateArgs();
    return result;
}
Function* Parser::resolve(const Overloads& set, const Args& args, Expr object, Loc loc,
                          string name) {
    struct Match {
        Function* fn;
        vector<int> score;
    };
    vector<Match> viable;
    for (auto f : set) {
        if (f->method() && !object && !f->ctor) continue;
        if (f->method() && object && object->type->isConst && !f->isConst && !f->ctor) continue;
        if (f->method() && object) {
            if (f->refQualifier == K::RRef && object->lvalue) continue;
            if (f->refQualifier == K::Ref && !object->lvalue && !f->isConst) continue;
        }
        if (args.size() > f->params.size() && !f->variadic) continue;
        if (args.size() < f->params.size() && !f->params[args.size()]->init) continue;
        vector<int> score;
        if (object) score.push_back(f->isConst && !object->type->isConst ? 1 : 0);
        bool ok = true;
        for (size_t i = 0; i < args.size(); ++i) {
            int r = i < f->params.size() ? rank(args[i], f->params[i]->type) : 8;
            if (r >= 99) {
                ok = false;
                break;
            }
            score.push_back(r);
        }
        if (ok) viable.push_back({f, std::move(score)});
    }
    if (viable.empty()) {
        string signature = name + "(";
        for (size_t i = 0; i < args.size(); ++i) {
            if (i) signature += ", ";
            signature += args[i]->type ? args[i]->type->name : "{...}";
        }
        diagnostic(loc, "no viable overload for '" + signature + ")'", "E.overload.none");
    }
    auto better = [&](const Match& a, const Match& b) {
        bool less = false;
        for (size_t i = 0; i < a.score.size(); ++i) {
            if (a.score[i] > b.score[i]) return false;
            if (a.score[i] < b.score[i]) {
                less = true;
                continue;
            }
            // [over.ics.rank] prefers the rvalue reference binding when
            // both candidates bind references to an rvalue object.
            K x = K::Void, y = K::Void;
            if (object && i == 0) {
                if (object->lvalue) continue;
                x = a.fn->refQualifier;
                y = b.fn->refQualifier;
            } else {
                size_t index = i - size_t(object != nullptr);
                if (args[index]->lvalue || index >= a.fn->params.size() ||
                    index >= b.fn->params.size())
                    continue;
                x = a.fn->params[index]->type->k;
                y = b.fn->params[index]->type->k;
            }
            if (x == K::Ref && y == K::RRef) return false;
            if (x == K::RRef && y == K::Ref) less = true;
        }
        if (less) return true;
        if (a.fn->instantiated != b.fn->instantiated) return !a.fn->instantiated;
        if (a.fn->templateOrder != b.fn->templateOrder)
            return a.fn->templateOrder > b.fn->templateOrder;
        return a.fn->constrained && !b.fn->constrained;
    };
    Function* best = nullptr;
    for (auto& a : viable) {
        bool wins = true;
        for (auto& b : viable)
            if (a.fn != b.fn && !better(a, b)) {
                wins = false;
                break;
            }
        if (wins) {
            best = a.fn;
            break;
        }
    }
    if (!best) diagnostic(loc, "ambiguous overload for '" + name + "'", "E.overload.ambiguous");
    if (best->isDeleted)
        diagnostic(loc, "use of deleted function '" + name + "'", "E.overload.deleted");
    return best;
}
Expr Parser::invoke(Function* f, Args args, Expr object, Loc loc) {
    if (!unevaluated || f->result->placeholder()) requireBody(f, loc);
    if (f->result->placeholder()) diagnostic(loc, "call before return type deduction");
    if (!f->defined && !f->cLink && !f->noThrow) ctx.exceptions = true;
    while (args.size() < f->params.size())
        args.push_back(f->params[args.size()]->init);
    for (size_t i = 0; i < args.size(); ++i) {
        if (i < f->params.size())
            args[i] = convert(args[i], f->params[i]->type);
        else {
            args[i] = decay(args[i]);
            auto t = args[i]->type;
            if (t->k == K::Float)
                args[i] = convert(args[i], ty[K::Double]);
            else if (t->integral())
                args[i] = convert(args[i], ty.promote(t));
            else if (t->object())
                diagnostic(loc, "unsupported class argument in ellipsis");
        }
    }
    if (f->method() && !f->ctor) {
        if (!object) diagnostic(loc, "call to non-static member requires an object");
        args.insert(args.begin(), object);
    }
    auto t = f->result;
    auto e = ctx.make(f->ctor ? N::Construct : N::Call, loc,
                      f->ctor    ? f->owner->type
                      : t->ref() ? t->elem
                                 : t,
                      std::move(args), f->name);
    e->fn = f;
    e->lvalue = t->k == K::Ref;
    e->xvalue = t->k == K::RRef;
    if (f->immediate && !unevaluated && !(fn && fn->constant)) {
        if (e->type->object()) {
            // Materialize a prvalue produced by an immediate constructor or
            // class-valued function, preserving any constant pointer fixups.
            auto v = ctx.variable("<immediate>", e->type, loc, Storage::Global);
            v->symbol = ".Lcf.immediate." + to_string(ctx.unique++);
            v->constant = true;
            v->isStatic = true;
            v->init = e;
            try {
                staticInitialize(ctx, *v, true);
            } catch (const Error& ex) {
                diagnostic(loc, ex.what(), ex.code);
            }
            v->image->readonly = true;
            auto result = ctx.use(v, loc);
            result->lvalue = false;
            return result;
        }
        auto v = constant(ctx, e);
        return ctx.literal(loc, e->type, v);
    }
    return e;
}
Overloads Parser::functions(const string& name, const Args& args, Loc loc,
                            const vector<Tokens>* explicitList) {
    if (!ctx.generic.contains(name)) return candidates(name);
    auto specialized = specialize(name, explicitList ? *explicitList : vector<Tokens>{}, args, loc);
    auto set = candidates(name);
    std::erase_if(set, [&](Function* f) { return f->instantiated || explicitList; });
    set.insert(set.end(), specialized.begin(), specialized.end());
    return set;
}
Expr Parser::call(Expr callee, Args args, Loc loc) {
    if (callee->kind == N::Function) {
        string name = callee->text;
        auto set = functions(
            name, args, loc,
            explicitTemplateArgs.contains(callee) ? &explicitTemplateArgs.at(callee) : nullptr);
        auto object = callee->children.empty() ? nullptr : callee->arg();
        auto chosen = resolve(set, args, object, loc, name);
        auto result = invoke(chosen, std::move(args), object, loc);
        if (chosen->isVirtual && result->kind == N::Call) result->bits = callee->bits;
        return result;
    }
    if (callee->type && callee->type->object()) {
        auto method = member(callee, "operator()", loc, false);
        return call(method, std::move(args), loc);
    }
    callee = decay(callee);
    if (!callee->type->ptr() || callee->type->elem->k != K::Fn)
        diagnostic(loc, "called expression is not a function");
    auto type = callee->type->elem;
    if (args.size() < type->params.size() ||
        (!type->variadic && args.size() != type->params.size()))
        diagnostic(loc, "wrong number of function pointer arguments");
    for (size_t i = 0; i < type->params.size(); ++i)
        args[i] = convert(args[i], type->params[i]);
    args.insert(args.begin(), callee);
    Ty t = type->elem;
    auto e = ctx.make(N::Indirect, loc, t->ref() ? t->elem : t, std::move(args));
    e->lvalue = t->k == K::Ref;
    e->xvalue = t->k == K::RRef;
    return e;
}
Expr Parser::construct(Ty t, Args args, Loc loc) {
    if (t->incomplete()) diagnostic(loc, "cannot construct incomplete type '" + t->name + "'");
    if (t->object()) {
        string name = t->record->name + "::" + unqualified(t->record->name);
        auto set = candidates(name);
        if (!set.empty()) {
            auto f = resolve(set, args, nullptr, loc, name);
            return invoke(f, std::move(args), nullptr, loc);
        }
    }
    return initialize(t, ctx.make(N::Init, loc, nullptr, std::move(args)), false);
}
} // namespace cf::front
