#include "front/match.hpp"
#include <algorithm>

namespace cf::front {
TemplateInstance templateInstance(const Template& def, const Scope& binding) {
    TemplateInstance instance{def.name};
    auto add = [&](const string& name, bool type) {
        if (type) {
            if (binding.names.contains(name)) instance.args.push_back({binding.names.at(name)});
        } else if (binding.vars.contains(name)) {
            auto var = binding.vars.at(name);
            instance.args.push_back({var->type, var->folded});
        }
    };
    for (auto& param : def.params) {
        if (param.pack) {
            if (binding.packs.contains(param.name))
                for (auto& name : binding.packs.at(param.name))
                    add(name, param.type);
        } else
            add(param.name, param.type);
    }
    return instance;
}

const TemplateParam* TemplateMatch::parameter(const Token& token) const {
    if (!token.id()) return nullptr;
    for (size_t i = 0; i < def.params.size(); ++i) {
        auto& p = def.params[i];
        if ((i >= explicitCount || p.pack) && p.name == token.text) return &p;
    }
    return nullptr;
}
bool TemplateMatch::any(const Tokens& form) const {
    return std::ranges::any_of(form, [&](auto& t) { return parameter(t) != nullptr; });
}
bool TemplateMatch::capture(const TemplateParam& param, TemplateArgument arg) {
    if (param.type == bool(arg.value)) return false;
    if (param.type) {
        if (param.pack)
            packTypes.push_back(arg.type);
        else {
            auto [it, inserted] = types.emplace(param.name, arg.type);
            if (!inserted && it->second != arg.type) return false;
        }
    } else if (param.pack)
        packValues.push_back(arg.value);
    else {
        auto [it, inserted] = values.emplace(param.name, arg.value);
        if (!inserted && constant(parser.ctx, it->second) != constant(parser.ctx, arg.value))
            return false;
    }
    return true;
}
bool TemplateMatch::fixed(Tokens form, TemplateArgument arg) {
    if (!def.partial) return true;
    Parser p(parser.ctx, std::move(form));
    p.scopes = def.environment;
    p.ns = def.scope;
    p.owner = def.owner;
    p.templateDepth = parser.templateDepth;
    ++order;
    try {
        if (arg.value) {
            auto v = p.expression();
            return p.done() && constant(p.ctx, v) == constant(p.ctx, arg.value);
        }
        auto t = p.typeId();
        return p.done() && t == arg.type;
    } catch (const Error&) {
        return false;
    }
}
bool TemplateMatch::list(const vector<Tokens>& forms, const vector<TemplateArgument>& args) {
    bool expanding = !forms.empty() && !forms.back().empty() && forms.back().back().is("...");
    auto fixed = forms.size() - size_t(expanding);
    if (args.size() < fixed || (args.size() != fixed && !expanding && def.partial)) return false;
    for (size_t i = 0; i < fixed; ++i)
        if (!argument(forms[i], args[i])) return false;
    if (expanding) {
        Tokens form = forms.back();
        form.pop_back();
        int before = order;
        for (size_t i = fixed; i < args.size(); ++i)
            if (!argument(form, args[i])) return false;
        order = before;
    }
    return true;
}
bool TemplateMatch::bindPartial(Scope& binding, const Loc& loc) const {
    auto put = [&](const string& name, Expr value) {
        auto var = parser.ctx.variable(name, value->type, loc, Storage::Enumerator);
        var->constant = true;
        var->folded = value;
        binding.vars[name] = var;
    };
    for (auto& p : def.params) {
        if (p.pack) {
            auto& keys = binding.packs[p.name];
            for (size_t i = 0; i < (p.type ? packTypes.size() : packValues.size()); ++i) {
                auto name = "__cf_pack_" + p.name + "_" + to_string(i);
                keys.push_back(name);
                if (p.type)
                    binding.names[name] = packTypes[i];
                else
                    put(name, packValues[i]);
            }
        } else if (p.type) {
            if (!types.contains(p.name)) return false;
            binding.names[p.name] = types.at(p.name);
        } else {
            if (!values.contains(p.name)) return false;
            put(p.name, values.at(p.name));
        }
    }
    return true;
}

bool TemplateMatch::argument(Tokens form, TemplateArgument arg, bool call, bool lvalue) {
    if (form.empty() || !arg.type) return false;
    auto& ty = parser.ty;
    if (!any(form)) return fixed(std::move(form), arg);
    if (arg.value) {
        if (form.size() != 1) return !def.partial;
        auto p = parameter(form[0]);
        return p && capture(*p, arg);
    }

    // Parse only the declarator layers that participate in deduction. The
    // resulting full declaration is parsed after substitution, using normal
    // lookup, conversions, and overload viability checks.
    Tokens outer;
    vector<Tokens> nested;
    string name;
    size_t left = form.size();
    for (size_t i = 0; i < form.size(); ++i) {
        if (form[i].is("=")) break;
        if (form[i].is("decltype") || form[i].is("__builtin_cfcpp_type")) return !def.partial;
        if (form[i].is("::") && i && parameter(form[i - 1])) return !def.partial;
        if (form[i].is("<") && i && form[i - 1].id()) {
            name = form[i - 1].text;
            Parser arguments(parser.ctx, Tokens(form.begin() + i, form.end()));
            nested = arguments.templateArgs();
            if (arguments.is("::")) return !def.partial;
            size_t rest = arguments.tokens.size() - arguments.pos;
            i = form.size() - rest - 1;
        } else if (form[i].is("[")) {
            left = i;
            break;
        } else
            outer.push_back(form[i]);
    }
    Ty actual = arg.type;
    auto has = [&](string_view s) {
        return std::ranges::any_of(outer, [&](auto& t) { return t.is(s); });
    };
    bool rv = has("&&"), ref = rv || has("&");
    if (call && !ref) actual = ty.decay(actual);
    if (!call && ref) {
        if (!actual->ref() || rv != (actual->k == K::RRef)) return false;
        actual = actual->elem;
        ++order;
    }

    while (left < form.size() && form[left].is("[")) {
        if (!actual->array()) return false;
        size_t right = left + 1;
        while (right < form.size() && !form[right].is("]"))
            ++right;
        if (right == form.size()) return false;
        if (right != left + 1) {
            auto width = parser.ctx.literal(form[left].loc, ty.sizeType(), actual->count);
            if (!argument(Tokens(form.begin() + left + 1, form.begin() + right),
                          {ty.sizeType(), width}))
                return false;
        } else if (def.partial && actual->count)
            return false;
        left = right + 1;
        actual = actual->elem;
        ++order;
    }

    bool cv = false;
    int stars = 0;
    // cv-qualifiers bind to the immediately preceding pointer layer or
    // to the base type. Work from the outermost layer toward the base.
    auto removeCV = [&](bool c, bool v) {
        if (!c && !v) return true;
        if (!call && ((c && !actual->isConst) || (v && !actual->isVolatile))) return false;
        order += int(actual->isConst && c) + int(actual->isVolatile && v);
        actual = ty.qualify(actual->plain, actual->isConst && !c, actual->isVolatile && !v);
        cv = true;
        return true;
    };
    bool c = false, v = false;
    for (auto it = outer.rbegin(); it != outer.rend(); ++it) {
        if (it->is("const")) c = true;
        if (it->is("volatile")) v = true;
        if (it->is("*")) {
            if (!removeCV(c, v) || !actual->ptr() || (!call && actual != actual->plain))
                return false;
            actual = actual->elem;
            c = v = false;
            ++stars;
            ++order;
        }
    }
    if (!removeCV(c, v)) return false;
    if (!name.empty()) {
        if (!call && actual != actual->plain) return false;
        auto it = parser.ctx.instances.find(actual->plain);
        if (it == parser.ctx.instances.end() || unqualified(it->second.name) != name) {
            // Implicit deduction guides for initializer-list constructors
            // receive one expression per initializer-clause.
            if (call && name == "initializer_list" && nested.size() == 1)
                return argument(nested[0], {actual});
            return false;
        }
        ++order;
        auto args = it->second.args;
        return list(nested, args);
    }
    if (call && rv && !cv && !stars && lvalue) actual = ty.ref(actual);
    for (auto& token : outer)
        if (auto p = parameter(token)) return capture(*p, {actual});
    return true;
}
} // namespace cf::front
