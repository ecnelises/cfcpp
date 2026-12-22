#include "front/ast.hpp"
#include <algorithm>
#include <array>

namespace cf::front {
string_view nodeName(N n) {
    static constexpr string_view table[] = {"literal",
                                            "name",
                                            "string",
                                            "function",
                                            "this",
                                            "unary",
                                            "binary",
                                            "assign",
                                            "update",
                                            "conditional",
                                            "cast",
                                            "address",
                                            "deref",
                                            "field",
                                            "call",
                                            "indirect",
                                            "init",
                                            "construct",
                                            "new",
                                            "delete",
                                            "is_constant_evaluated",
                                            "unresolved",
                                            "empty",
                                            "block",
                                            "declaration",
                                            "return",
                                            "if",
                                            "for",
                                            "while",
                                            "do",
                                            "switch",
                                            "case",
                                            "break",
                                            "continue",
                                            "goto",
                                            "label",
                                            "set_dynamic_type",
                                            "typeid",
                                            "try",
                                            "handler",
                                            "throw",
                                            "exception_operation",
                                            "atomic",
                                            "bit_cast",
                                            "trap"};
    static_assert(std::size(table) == int(N::Trap) + 1);
    return table[int(n)];
}
static size_t lastScope(string_view name) {
    size_t p = string_view::npos;
    int depth = 0;
    for (size_t i = 0; i + 1 < name.size(); ++i) {
        if (name[i] == '<')
            ++depth;
        else if (name[i] == '>' && depth)
            --depth;
        else if (depth == 0 && name[i] == ':' && name[i + 1] == ':')
            p = i++;
    }
    return p;
}
string unqualified(string_view name) {
    auto p = lastScope(name);
    return string(p == string_view::npos ? name : name.substr(p + 2));
}
string scopeOf(string_view name) {
    auto p = lastScope(name);
    return p == string_view::npos ? "" : string(name.substr(0, p));
}
Ty Function::type(TypeSystem& ts) const {
    Types types;
    for (auto v : params)
        types.push_back(v->type);
    return ts.function(result, types, variadic);
}
Variable* Record::field(string_view s) const {
    for (auto* v : fields)
        if (v->name == s) return v;
    return nullptr;
}
Expr Context::make(N k, Loc loc, Ty t, Args children, string text) {
    return &nodes.emplace_back(k, std::move(loc), t, std::move(children), std::move(text));
}
Expr Context::literal(Loc loc, Ty type, uint64_t n) {
    auto e = make(N::Literal, std::move(loc), type);
    e->bits = ir::normalize(n, type->irType());
    return e;
}
Expr Context::use(Variable* v, Loc loc) {
    auto t = v->type;
    auto e = make(N::Name, std::move(loc), t->ref() ? t->elem : t, {}, v->name);
    e->var = v;
    e->lvalue = v->storage != Storage::Enumerator;
    return e;
}
Variable* Context::variable(string name, Ty type, Loc loc, Storage storage) {
    return &variables.emplace_back(std::move(name), type, std::move(loc), storage);
}
Expr Context::stringNode(const Token& t, const Quoted& q) {
    K k = q.prefix == "u8"  ? K::Char8
          : q.prefix == "u" ? K::Char16
          : q.prefix == "U" ? K::Char32
          : q.prefix == "L" ? K::WChar
                            : K::Char;
    auto elem = types.qualify(types[k], true);
    string bytes;
    if (elem->size() == 1)
        bytes = q.bytes;
    else {
        auto append = [&](uint32_t cp) {
            for (int i = 0; i < elem->size(); ++i)
                bytes += char(cp >> (i * 8));
        };
        for (auto cp : q.units) {
            if (elem->size() == 2 && cp >= 0x10000) {
                cp -= 0x10000;
                append(0xd800 + (cp >> 10));
                append(0xdc00 + (cp & 1023));
            } else
                append(cp);
        }
    }
    bytes.append(elem->size(), '\0');
    auto type = types.array(elem, int(bytes.size() / elem->size()), t.loc);
    auto& name = literals[q.prefix + "\n" + bytes];
    if (name.empty()) {
        name = ".Lcf.str." + to_string(strings.size());
        strings.push_back({name, bytes, elem->align(), true, true});
    }
    auto n = make(N::String, t.loc, type, {}, name);
    n->lvalue = true;
    return n;
}
namespace {
string component(string_view s) {
    static const Map<string> op = {
        {"operator+", "pl"},  {"operator-", "mi"},  {"operator*", "ml"},  {"operator/", "dv"},
        {"operator==", "eq"}, {"operator!=", "ne"}, {"operator[]", "ix"}, {"operator()", "cl"},
        {"operator<", "lt"},  {"operator>", "gt"},  {"operator<<", "ls"}, {"operator>>", "rs"},
        {"operator=", "aS"},  {"operator++", "pp"}, {"operator--", "mm"}, {"operator+=", "pL"},
        {"operator-=", "mI"}, {"operator<=>", "ss"}};
    if (op.contains(string(s))) return op.at(string(s));
    string safe;
    for (unsigned char c : s) {
        if (std::isalnum(c) || c == '_')
            safe += c;
        else
            safe += "$" + hexBytes(string_view(reinterpret_cast<const char*>(&c), 1));
    }
    return to_string(safe.size()) + safe;
}
string path(string_view name, bool c = false, bool ctor = false, bool dtor = false,
            K refQualifier = K::Void) {
    if (!name.contains("::")) return component(name);
    string out = c ? "NK" : "N";
    if (refQualifier == K::Ref) out += "R";
    if (refQualifier == K::RRef) out += "O";
    while (name.contains("::")) {
        auto pos = name.find("::");
        out += component(name.substr(0, pos));
        name.remove_prefix(pos + 2);
    }
    return out + (ctor ? "C1" : dtor ? "D1" : component(name)) + "E";
}
} // namespace
string typeCode(Ty t) {
    if (t->isConst || t->isVolatile)
        return string(t->isVolatile ? "V" : "") + (t->isConst ? "K" : "") + typeCode(t->plain);
    static constexpr string_view builtin[] = {"v", "b", "c", "a", "h",  "Du", "Ds", "Di",
                                              "w", "s", "t", "i", "j",  "l",  "m",  "x",
                                              "y", "f", "d", "e", "Dn", "Da"};
    if (t->k <= K::Auto) return string(builtin[int(t->k)]);
    if (t->ptr()) return "P" + typeCode(t->elem);
    if (t->ref()) return (t->k == K::Ref ? "R" : "O") + typeCode(t->elem);
    if (t->array()) return "A" + to_string(t->count) + "_" + typeCode(t->elem);
    if (t->k == K::Fn) {
        string s = "F" + typeCode(t->elem);
        for (auto a : t->params)
            s += typeCode(a);
        return s + (!t->params.empty() ? "" : "v") + (t->variadic ? "z" : "") + "E";
    }
    return path(t->name);
}
string Context::mangle(const Function& f) const {
    if (f.cLink || f.name == "main") return unqualified(f.name);
    string s = "_Z" + path(f.name, f.isConst, f.ctor, f.dtor, f.refQualifier);
    if (f.params.empty() && !f.variadic) s += "v";
    for (auto v : f.params)
        s += typeCode(v->type->plain);
    if (f.variadic) s += "z";
    return s;
}
Json Variable::json() const {
    Json obj{{"name", name}, {"type", type->name}, {"location", loc.json()}};
    if (!symbol.empty()) obj["symbol"] = symbol;
    if (storage == Storage::Field) obj["offset"] = offset;
    if (constant) obj["constexpr"] = true;
    return obj;
}
Json Node::json() const {
    Json j{{"kind", nodeName(kind)}, {"location", loc.json()}};
    if (type) {
        j["type"] = type->name;
        j["category"] = lvalue ? "lvalue" : xvalue ? "xvalue" : "prvalue";
    }
    if (kind == N::Literal || kind == N::Case) j["bits"] = int64_t(bits);
    if (!text.empty()) j["text"] = text;
    if (var) j["variable"] = var->json();
    if (fn) j["callee"] = fn->symbol;
    if (!children.empty()) {
        Json::Array a;
        for (auto child : children)
            a.push_back(child ? child->json() : Json());
        j["children"] = std::move(a);
    }
    return j;
}
Json Function::json() const {
    Json::Array parameters;
    for (auto p : params)
        parameters.push_back(p->json());
    Json j{{"name", name},
           {"symbol", symbol},
           {"location", loc.json()},
           {"return", result->name},
           {"params", std::move(parameters)},
           {"constexpr", constant},
           {"consteval", immediate},
           {"variadic", variadic}};
    if (refQualifier != K::Void) j["ref_qualifier"] = refQualifier == K::Ref ? "&" : "&&";
    if (body) j["body"] = body->json();
    return j;
}
Json Record::json() const {
    Json::Array members;
    for (auto f : fields)
        members.push_back(f->json());
    return {{"name", name},       {"location", loc.json()},       {"size", size},
            {"alignment", align}, {"polymorphic", polymorphic()}, {"abstract", abstract},
            {"fields", members}};
}
Json Context::json() const {
    Json::Array funcs, objects, classes, patterns;
    for (auto& f : functions)
        funcs.push_back(f.json());
    for (auto& v : variables)
        if (v.storage == Storage::Global) {
            auto j = v.json();
            if (v.init) j["initializer"] = v.init->json();
            objects.push_back(std::move(j));
        }
    for (auto& r : records)
        classes.push_back(r.json());
    for (auto& t : templates)
        patterns.push_back(
            {{"name", t.name}, {"location", t.loc.json()}, {"definition", render(t.body)}});
    return opt.dialect.describe({{"format", "cfcpp.front/1"},
                                 {"target", opt.target.name()},
                                 {"functions", std::move(funcs)},
                                 {"objects", std::move(objects)},
                                 {"records", std::move(classes)},
                                 {"templates", std::move(patterns)}});
}
} // namespace cf::front
