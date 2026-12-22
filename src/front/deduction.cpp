#include "front/match.hpp"
#include <algorithm>
#include <climits>

namespace cf::front {
Ty Parser::instantiateClass(const Template& def, const string& key, Loc loc) {
    if (ctx.typeInstances.contains(key)) return ctx.typeInstances.at(key);
    if (ctx.names.contains(key)) return ctx.names.at(key);
    TemplateInstance instance;
    if (def.record && !def.partial) {
        instance = templateInstance(def, scopes.back());
        const Template* best = nullptr;
        Scope winning;
        bool ambiguous = false;
        int rank = -1;
        auto choices = ctx.generic.at(def.name);
        for (auto candidate : choices) {
            if (!candidate->partial) continue;
            TemplateMatch match{*this, *candidate};
            if (!match.list(candidate->pattern, instance.args)) continue;
            Scope binding;
            if (!match.bindPartial(binding, loc)) continue;
            if (!candidate->constraint.empty()) {
                scopes.push_back(binding);
                bool accepts = satisfies(*candidate);
                leave();
                if (!accepts) continue;
            }
            int quality = candidate->params.empty()
                              ? INT_MAX
                              : 2 * match.order + !candidate->constraint.empty();
            if (quality > rank) {
                rank = quality;
                best = candidate;
                winning = std::move(binding);
                ambiguous = false;
            } else if (quality == rank)
                ambiguous = true;
        }
        if (ambiguous)
            diagnostic(loc, "ambiguous partial specialization of '" + key + "'",
                       "E.template.ambiguous");
        if (best) {
            Parser p(ctx, best->body);
            p.templateDepth = templateDepth;
            p.ns = best->scope;
            p.scopes = best->environment;
            p.scopes.push_back(std::move(winning));
            p.expandPacks();
            auto t = p.instantiateClass(*best, key, loc);
            ctx.instances[t] = std::move(instance);
            return t;
        }
    }
    ns = def.scope;
    auto bindings = std::move(scopes.back());
    scopes = def.environment;
    scopes.push_back(std::move(bindings));
    auto label = unqualified(def.name) + key.substr(def.name.size());
    for (auto& token : tokens)
        if (token.is(unqualified(def.name))) {
            token.text = label;
            break;
        }
    specialization = key;
    translationUnit();
    if (!ctx.names.contains(key)) diagnostic(loc, "failed to instantiate '" + key + "'");
    auto t = ctx.names.at(key);
    if (def.record && !def.partial) ctx.instances[t] = std::move(instance);
    return ctx.typeInstances[key] = t;
}

bool Parser::deductionGuide() {
    auto name = qualify(peek().text);
    if (!ctx.generic.contains(name) ||
        !std::ranges::any_of(ctx.generic.at(name), [](auto t) { return t->record; }))
        return false;
    size_t start = pos;
    auto first = pop();
    group("(", ")");
    if (!take("->")) {
        pos = start;
        return false;
    }
    if (!is(first.text) || !is("<", 1))
        diagnostic(peek().loc, "deduction guide must name a specialization of '" + name + "'",
                   "E.template.guide");
    pop();
    templateArgs();
    need(";");
    auto& def = ctx.templates.emplace_back();
    def.name = name;
    def.loc = first.loc;
    def.scope = scopeName();
    def.guide = true;
    def.body.assign(tokens.begin() + start, tokens.begin() + pos);
    ctx.generic[name].push_back(&def);
    return true;
}

Ty Parser::deduceClass(Ty placeholder, Expr init, Loc loc) {
    if (templateDepth > 96) diagnostic(loc, "template instantiation depth exceeded");
    auto& def = *placeholder->deduction;
    auto name = unqualified(def.name);
    auto qualifyResult = [&](Ty t) {
        return ty.qualify(t, placeholder->isConst, placeholder->isVolatile);
    };
    Args args;
    bool listInit = init && init->kind == N::Init && !init->type && init->text != "direct";
    if (init) {
        if (init->kind == N::Init && !init->type)
            args = init->children;
        else
            args = {init};
    }
    if (args.size() == 1 && args[0]->type && args[0]->type->object() &&
        args[0]->type->record->name.starts_with(def.name + "<"))
        return qualifyResult(args[0]->type->plain);

    vector<Template> guides;
    for (auto t : ctx.generic.at(def.name))
        if (t->guide) guides.push_back(*t);
    bool userGuides = !guides.empty();
    auto implicit = [&](Tokens signature) {
        auto& guide = guides.emplace_back(def);
        guide.record = false;
        guide.body = std::move(signature);
    };

    // Form implicit candidates from the uninstantiated member declarations.
    // Keep the original parameter spelling for deduction and overload ranking.
    Parser scan(ctx, def.body);
    while (!scan.done() && !scan.is("{"))
        scan.pop();
    Tokens fields{{Kind::Id, name, loc}, {Kind::Punct, "(", loc}};
    bool hasCtor = false;
    if (scan.take("{")) {
        while (!scan.done() && !scan.is("}")) {
            if (scan.take(";")) continue;
            if (scan.is(":", 1) &&
                (scan.is("public") || scan.is("private") || scan.is("protected"))) {
                scan.pos += 2;
                continue;
            }
            auto start = scan.pos;
            bool field = true;
            size_t end = start;
            while (!scan.done() && !scan.is("}") && !scan.is(";")) {
                if (scan.is("static") || scan.is("using") || scan.is("template") ||
                    scan.is("friend") || scan.is("typedef"))
                    field = false;
                if (scan.is("(")) {
                    if (scan.pos > start && scan.tokens[scan.pos - 1].is(name) &&
                        (scan.pos == start + 1 || !scan.tokens[scan.pos - 2].is("~"))) {
                        hasCtor = true;
                        Tokens sig{scan.tokens[scan.pos - 1]};
                        auto params = scan.group("(", ")", true);
                        sig.insert(sig.end(), params.begin(), params.end());
                        implicit(std::move(sig));
                    } else
                        scan.group("(", ")");
                    field = false;
                    continue;
                }
                if (scan.is("{")) {
                    if (!end || end == start) end = scan.pos;
                    scan.group("{", "}");
                    break;
                }
                if (scan.is("=") && end == start) end = scan.pos;
                scan.pop();
            }
            if (end == start) end = scan.pos;
            if (field && end > start) {
                if (fields.size() > 2) fields.push_back({Kind::Punct, ",", loc});
                fields.insert(fields.end(), scan.tokens.begin() + start, scan.tokens.begin() + end);
            }
            scan.take(";");
        }
    }
    if (!hasCtor && (!userGuides || args.empty())) {
        if (args.empty()) fields.resize(2);
        fields.push_back({Kind::Punct, ")", loc});
        implicit(std::move(fields));
    }

    struct Candidate {
        string key;
        Scope bindings;
        Tokens result;
        vector<int> rank;
        int priority;
    };
    vector<Candidate> viable;
    for (auto& guide : guides) {
        Parser g(ctx, guide.body);
        g.templateDepth = templateDepth + 1;
        g.ns = guide.scope;
        g.scopes = guide.environment;
        g.push();
        bool listCtor = listInit && !args.empty() && std::ranges::any_of(guide.body, [](auto& t) {
                            return t.is("initializer_list");
                        });
        auto key = g.bind(guide, {}, args, loc);
        if (key.empty()) continue;
        g.need(name);
        g.need("(");
        bool variadic = false;
        auto params = g.parameters(variadic);
        vector<int> ranks;
        if (listCtor && params.size() == 1 && params[0]->type->object() &&
            params[0]->type->record->name.starts_with("std::initializer_list<") &&
            !params[0]->type->record->fields.empty() &&
            params[0]->type->record->fields[0]->type->ptr()) {
            Ty element = params[0]->type->record->fields[0]->type->elem;
            for (auto arg : args)
                ranks.push_back(rank(arg, element));
        } else {
            listCtor = false;
            if (args.size() > params.size() && !variadic) continue;
            if (args.size() < params.size() && !params[args.size()]->init && hasCtor) continue;
            for (size_t i = 0; i < args.size(); ++i)
                ranks.push_back(i < params.size() ? rank(args[i], params[i]->type) : 8);
        }
        if (std::ranges::any_of(ranks, [](int r) { return r >= 99; })) continue;
        Tokens result;
        if (guide.guide) {
            g.need("->");
            result.assign(g.tokens.begin() + g.pos, g.tokens.end());
        }
        int priority = int(listCtor) * 4 + int(guide.guide) * 2 + int(guide.params.empty());
        viable.push_back(
            {key, std::move(g.scopes.back()), std::move(result), std::move(ranks), priority});
    }
    auto better = [](const Candidate& a, const Candidate& b) {
        if ((a.priority >= 4) != (b.priority >= 4)) return a.priority >= 4;
        bool less = false;
        for (size_t i = 0; i < a.rank.size(); ++i) {
            if (a.rank[i] > b.rank[i]) return false;
            less |= a.rank[i] < b.rank[i];
        }
        return less || a.priority > b.priority;
    };
    for (auto& candidate : viable) {
        if (!std::ranges::all_of(viable,
                                 [&](auto& b) { return &candidate == &b || better(candidate, b); }))
            continue;
        bool explicitGuide = !candidate.result.empty();
        Parser p(ctx, explicitGuide ? candidate.result : def.body);
        p.templateDepth = templateDepth + 1;
        p.scopes = def.environment;
        p.scopes.push_back(std::move(candidate.bindings));
        p.ns = def.scope;
        if (explicitGuide) {
            auto type = p.typeId();
            p.need(";");
            if (!type->object() || !type->record->name.starts_with(def.name + "<"))
                diagnostic(loc, "wrong return type in deduction guide", "E.template.guide");
            return qualifyResult(type);
        }
        p.expandPacks();
        return qualifyResult(p.instantiateClass(def, candidate.key, loc));
    }
    diagnostic(loc,
               "class template argument deduction " +
                   string(viable.empty() ? "failed" : "is ambiguous") + " for '" + def.name + "'",
               "E.template.deduction");
}
} // namespace cf::front
