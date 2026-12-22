#include "front/match.hpp"
#include <algorithm>

namespace cf::front {
namespace {
vector<Tokens> split(const Tokens& ts) {
    if (ts.empty()) return {};
    vector<Tokens> result(1);
    int depth = 0;
    for (auto& t : ts) {
        if (t.is(",") && !depth) {
            result.emplace_back();
            continue;
        }
        if (t.is("(") || t.is("[") || t.is("<") || t.is("{")) ++depth;
        if (t.is(")") || t.is("]") || t.is(">") || t.is("}")) --depth;
        if (t.is(">>") && depth >= 2) depth -= 2;
        result.back().push_back(t);
    }
    return result;
}
} // namespace
vector<Tokens> Parser::templateArgs() {
    need("<");
    Tokens result;
    int nesting = 0;
    while (!done()) {
        if (is(">>")) {
            Token more = peek();
            more.text = ">";
            ++more.loc.column;
            tokens[pos].text = ">";
            tokens.insert(tokens.begin() + pos + 1, more);
        }
        if (is(">") && nesting == 0) {
            pop();
            return split(result);
        }
        if (is("(") || is("{") || is("[")) {
            auto g = is("(")   ? group("(", ")", true)
                     : is("{") ? group("{", "}", true)
                               : group("[", "]", true);
            result.insert(result.end(), g.begin(), g.end());
            continue;
        }
        if (is("<")) ++nesting;
        if (is(">")) --nesting;
        result.push_back(pop());
    }
    error("unterminated template argument list");
}
void Parser::templateParameters(Template& def) {
    auto loc = def.loc;
    auto parameters = templateArgs();
    for (auto& part : parameters) {
        if (part.empty()) diagnostic(loc, "empty template parameter");
        TemplateParam param;
        param.type = part[0].is("class") || part[0].is("typename");
        size_t end = 0;
        while (end < part.size() && !part[end].is("="))
            ++end;
        if (end == 0) diagnostic(loc, "invalid template parameter");
        if (end > 1 && part[end - 1].id()) param.name = part[end - 1].text;
        if (!param.type && end >= 2 && !param.name.empty()) {
            string name;
            for (size_t k = 0; k + 1 < end; ++k)
                name += part[k].text;
            for (auto& path : paths(name))
                if (ctx.generic.contains(path) && ctx.generic.at(path).front()->isConcept) {
                    param.type = true;
                    Tokens predicate(part.begin(), part.begin() + end - 1);
                    predicate.push_back({Kind::Punct, "<", loc});
                    predicate.push_back(part[end - 1]);
                    predicate.push_back({Kind::Punct, ">", loc});
                    addConstraint(def, std::move(predicate));
                    break;
                }
        }
        param.pack = std::ranges::any_of(part, [](auto& t) { return t.is("..."); });
        if (!param.type && !param.name.empty()) {
            param.declared = Tokens(part.begin(), part.begin() + end - 1);
            std::erase_if(param.declared, [](auto& t) { return t.is("..."); });
        }
        if (param.name.empty()) param.name = "__cf_unnamed_" + to_string(def.params.size());
        if (end < part.size()) param.fallback = Tokens(part.begin() + end + 1, part.end());
        def.params.push_back(std::move(param));
    }
}
void Parser::inventParameters(Template& def) {
    if (def.record || def.variable || def.alias) return;
    auto& tokens = def.body;
    auto name = unqualified(def.name);
    for (size_t i = 0; i + 1 < tokens.size(); ++i)
        if (tokens[i].is(name) && tokens[i + 1].is("(")) {
            int depth = 1;
            for (i += 2; i < tokens.size() && depth; ++i) {
                auto& t = tokens[i];
                if (t.is("(")) ++depth;
                if (t.is(")")) --depth;
                if (depth != 1 || !t.is("auto")) continue;
                t.text = "__cf_auto_" + to_string(def.params.size());
                bool pack = (i + 1 < tokens.size() && tokens[i + 1].is("...")) ||
                            (i + 2 < tokens.size() && tokens[i + 2].is("..."));
                def.params.push_back({t.text, true, pack});
            }
            break;
        }
}
void Parser::templateDecl() {
    auto loc = need("template").loc;
    auto& def = ctx.templates.emplace_back();
    def.scope = scopeName();
    def.loc = loc;
    def.owner = owner;
    if (owner) def.environment = scopes;
    templateParameters(def);
    if (is("requires")) addConstraint(def, requiresClause());
    size_t start = pos, omit = 0, omitted = 0;
    attributes();
    def.record = is("struct") || is("class") || is("union");
    def.alias = is("using");
    if (def.record || def.alias) {
        pop();
        def.name = qualify(qualifiedId());
        if (def.record && is("<")) {
            def.partial = true;
            omit = pos - start;
            def.pattern = templateArgs();
            omitted = pos - start - omit;
        }
        while (!is(";")) {
            if (is("{"))
                group("{", "}");
            else
                pop();
        }
        need(";");
    } else {
        size_t match = pos;
        while (!is(";") && !is("{") && !is("=")) {
            if (is("operator") && peek(1).kind == Kind::Punct) {
                // Store the full operator-function-id as one name, just as
                // for the synthesized call operator of a generic lambda.
                size_t first = pos;
                auto id = operatorId();
                tokens[first].text = std::move(id);
                tokens.erase(tokens.begin() + first + 1, tokens.begin() + pos);
                pos = first + 1;
                continue;
            }
            if (is("(")) {
                if (pos > start && tokens[pos - 1].id() && tokens[pos - 1].text != "decltype") {
                    match = pos - 1;
                    break;
                }
                group("(", ")");
                continue;
            }
            pop();
        }
        if (!is("(")) {
            if (pos == start) error("expected template name");
            match = pos - 1;
            def.variable = true;
        }
        if (!tokens.at(match).id()) error("expected template name");
        def.name = qualify(tokens[match].text);
        while (!is(";") && (def.variable || !is("{"))) {
            if (is("requires") && !def.variable) {
                omit = pos - start;
                addConstraint(def, requiresClause());
                omitted = pos - start - omit;
            } else if (is("("))
                group("(", ")");
            else if (is("{"))
                group("{", "}");
            else
                pop();
        }
        if (is("{"))
            group("{", "}");
        else
            need(";");
    }
    def.body = Tokens(tokens.begin() + start, tokens.begin() + pos);
    if (omitted) def.body.erase(def.body.begin() + omit, def.body.begin() + omit + omitted);
    if (def.variable && !def.body.empty() && def.body.front().is("concept")) {
        def.isConcept = true;
        def.body.front().text = "bool";
        def.body.insert(def.body.begin(), Token{Kind::Id, "constexpr", def.loc});
    }
    def.guide = def.body.size() >= 4 && def.body.front().is(unqualified(def.name)) &&
                def.body[1].is("(") &&
                std::ranges::any_of(def.body, [](auto& t) { return t.is("->"); });
    inventParameters(def);
    ctx.generic[def.name].push_back(&def);
}
string Parser::bind(const Template& def, vector<Tokens> args, const Args& callArgs, Loc loc) {
    bool variadic = !def.params.empty() && def.params.back().pack;
    if (!variadic && args.size() > def.params.size()) return {};
    TemplateMatch deduction{*this, def, args.size()};
    auto& deduced = deduction.types;
    auto& packTypes = deduction.packTypes;
    if (!def.record && !def.alias && !def.variable &&
        (variadic || args.size() < def.params.size())) {
        Parser pattern(ctx, def.body);
        while (!pattern.done() && !(pattern.is(unqualified(def.name)) && pattern.is("(", 1)))
            pattern.pop();
        if (pattern.done()) return {};
        pattern.pop();
        auto forms = split(pattern.group("(", ")"));
        bool expanding = !forms.empty() &&
                         std::ranges::any_of(forms.back(), [](auto& t) { return t.is("..."); });
        size_t count = expanding ? callArgs.size() : std::min(callArgs.size(), forms.size());
        for (size_t i = 0; i < count; ++i) {
            auto& form = forms[std::min(i, forms.size() - 1)];
            if (form.empty() || !callArgs[i]->type) continue;
            if (!deduction.argument(form, {callArgs[i]->type}, true, callArgs[i]->lvalue))
                return {};
        }
        templateOrder = deduction.order;
    }
    string key = def.name + "<";
    for (size_t i = 0; i < def.params.size(); ++i) {
        auto& param = def.params[i];
        if (param.pack) {
            if (i + 1 != def.params.size())
                diagnostic(loc, "only a trailing template parameter pack is supported",
                           "E.template.pack");
            size_t inferred = param.type ? packTypes.size() : deduction.packValues.size();
            size_t count = std::max(inferred, args.size() > i ? args.size() - i : 0);
            auto& names = scopes.back().packs[param.name];
            key += "...";
            for (size_t j = 0; j < count; ++j) {
                string name = "__cf_pack_" + param.name + "_" + to_string(j);
                names.push_back(name);
                if (j) key += ",";
                Parser input(ctx, i + j < args.size() ? args[i + j] : Tokens{});
                input.scopes = scopes;
                // Explicit arguments are looked up at the point of use. Earlier
                // parameter bindings belong only to the template definition.
                input.scopes.pop_back();
                input.ns = ns;
                input.templateDepth = templateDepth;
                if (param.type) {
                    auto type = !input.done() ? input.typeId() : packTypes.at(j);
                    scopes.back().names[name] = type;
                    key += type->name;
                } else {
                    auto expr = input.done() ? deduction.packValues.at(j) : input.expression();
                    auto number = constant(ctx, expr);
                    auto v = ctx.variable(name, expr->type, loc, Storage::Enumerator);
                    v->constant = true;
                    v->folded = ctx.literal(loc, expr->type, number);
                    scopes.back().vars[name] = v;
                    key += to_string(number);
                }
                if (!input.done()) input.error("unexpected tokens in template pack argument");
            }
            break;
        }
        auto input = i < args.size() ? args[i] : param.fallback;
        if (i) key += ",";
        Parser value(ctx, std::move(input));
        if (i < args.size()) {
            value.ns = ns;
            value.scopes = scopes;
            value.scopes.pop_back();
        } else {
            // Defaults are written in the template's lexical context and
            // may refer to parameters already bound on the left.
            value.ns = def.scope;
            value.owner = def.owner;
            value.scopes = def.environment;
            value.scopes.push_back(scopes.back());
        }
        value.templateDepth = templateDepth;
        if (i < args.size() && !def.record && !def.variable && !def.alias) {
            // An explicit type cannot supply a non-type template parameter,
            // nor can a literal supply a type. Discard the candidate only.
            if (param.type && !value.typeStart()) return {};
            if (!param.type && value.typeStart() && value.tokens.size() == 1) return {};
        }
        if (param.type) {
            Ty type = i >= args.size() && deduced.contains(param.name) ? deduced.at(param.name)
                      : !value.done()                                  ? value.typeId()
                                                                       : nullptr;
            if (!type) return {};
            scopes.back().names[param.name] = type;
            key += type->name;
        } else {
            Expr expression = nullptr;
            if (i >= args.size() && deduction.values.contains(param.name))
                expression = deduction.values.at(param.name);
            else if (!value.done())
                expression = value.expression();
            if (!expression) return {};
            if (!param.declared.empty() && !param.declared.front().is("auto")) {
                Parser type(ctx, param.declared);
                type.ns = def.scope;
                type.owner = def.owner;
                type.scopes = def.environment;
                type.scopes.push_back(scopes.back());
                type.templateDepth = templateDepth;
                auto t = type.typeId();
                if (t->integral() || t->k == K::Enum)
                    expression = type.initialize(t, expression, true);
            }
            auto number = constant(ctx, expression);
            auto v = ctx.variable(param.name, expression->type, loc, Storage::Enumerator);
            v->constant = true;
            v->folded = ctx.literal(loc, v->type, number);
            scopes.back().vars[param.name] = v;
            if (!param.declared.empty() && param.declared.front().is("auto"))
                key += expression->type->name + "=";
            key += to_string(number);
        }
    }
    if (variadic) expandPacks();
    if (!def.constraint.empty()) {
        if (!satisfies(def)) return {};
        constrained = true;
    }
    return key + ">";
}
Expr Parser::templateVariable(Template& def, Loc loc) {
    if (templateDepth > 96) diagnostic(loc, "template instantiation depth exceeded");
    auto args = templateArgs();
    Parser p(ctx, def.body);
    p.scopes = scopes;
    p.ns = scopeName();
    p.templateDepth = templateDepth + 1;
    p.push();
    auto key = p.bind(def, args, {}, loc);
    if (key.empty())
        diagnostic(loc, "no matching variable template '" + def.name + "'", "E.template");
    if (!ctx.globals.contains(key)) {
        auto binding = std::move(p.scopes.back());
        p.scopes = def.environment;
        p.scopes.push_back(std::move(binding));
        p.ns = def.scope;
        p.specialization = key;
        for (auto& t : p.tokens)
            if (t.is(unqualified(def.name))) {
                t.text += key.substr(def.name.size());
                break;
            }
        p.translationUnit();
    }
    if (!ctx.globals.contains(key))
        diagnostic(loc, "failed to instantiate '" + key + "'", "E.template");
    auto v = ctx.globals.at(key);
    if (!v->inlineStorage) {
        v->isStatic = true;
        if (v->image) v->image->local = true;
    }
    return ctx.use(v, loc);
}
Ty Parser::templateType(string name, Loc loc) {
    if (templateDepth > 96) diagnostic(loc, "template instantiation depth exceeded");
    auto args = templateArgs();
    for (auto& path : paths(name))
        if (ctx.generic.contains(path)) {
            auto patterns = ctx.generic.at(path);
            for (auto def : patterns)
                if ((def->record && !def->partial) || def->alias) {
                    Parser p(ctx, def->body);
                    p.templateDepth = templateDepth + 1;
                    p.scopes = scopes;
                    p.ns = scopeName();
                    p.push();
                    auto key = p.bind(*def, args, {}, loc);
                    if (key.empty()) continue;
                    return p.instantiateClass(*def, key, loc);
                }
        }
    diagnostic(loc, "no matching class template '" + name + "'", "E.template");
}
Overloads Parser::specialize(const string& name, const vector<Tokens>& explicitArgs,
                             const Args& args, Loc loc) {
    if (templateDepth > 96) diagnostic(loc, "template instantiation depth exceeded");
    Overloads result;
    auto patterns = ctx.generic.at(name);
    for (auto def : patterns)
        if (!def->record && !def->alias && !def->variable && !def->guide) {
            Parser p(ctx, def->body);
            p.templateDepth = templateDepth + 1;
            p.scopes = scopes;
            p.ns = scopeName();
            p.push();
            // Only the immediate substitution context participates here.
            // Bodies are instantiated by requireBody after overload selection.
            try {
                auto key = p.bind(*def, explicitArgs, args, loc);
                if (key.empty()) continue;
                key += "@" + to_string(def->loc.line) + "." + to_string(def->loc.column);
                if (!ctx.instantiated.contains(key)) {
                    p.ns = def->scope;
                    p.owner = def->owner;
                    auto bindings = std::move(p.scopes.back());
                    p.scopes = def->environment;
                    p.scopes.push_back(std::move(bindings));
                    p.specialization = key;
                    p.translationUnit();
                }
                if (ctx.instantiated.contains(key)) result.push_back(ctx.instantiated.at(key));
            } catch (const Error& e) {
                if (!e.notes.empty() ||
                    !(e.code == "E.template.disabled" || e.code == "E.lookup.type" ||
                      e.code == "E.type.array" || e.code == "E.type.reference" ||
                      e.code == "E.type.conversion" || e.code == "E.trait"))
                    throw;
            }
        }
    return result;
}
} // namespace cf::front
