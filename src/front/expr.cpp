#include "front/parser.hpp"
#include <algorithm>
#include <bit>
#include <cerrno>
#include <cmath>
#include <cstdlib>

namespace cf::front {
namespace {
int precedence(string_view op) {
    if (op == ",") return 1;
    if (op == "=" || op == "+=" || op == "-=" || op == "*=" || op == "/=" || op == "%=" ||
        op == "&=" || op == "|=" || op == "^=" || op == "<<=" || op == ">>=" || op == "?")
        return 2;
    if (op == "||") return 3;
    if (op == "&&") return 4;
    if (op == "|") return 5;
    if (op == "^") return 6;
    if (op == "&") return 7;
    if (op == "==" || op == "!=") return 8;
    if (op == "<" || op == "<=" || op == ">" || op == ">=") return 9;
    if (op == "<=>") return 10;
    if (op == "<<" || op == ">>") return 11;
    if (op == "+" || op == "-") return 12;
    if (op == "*" || op == "/" || op == "%") return 13;
    return 0;
}
} // namespace
Args Parser::list(string_view end, bool trailing) {
    Args args;
    if (take(end)) return args;
    for (;;) {
        args.push_back(is("{") ? braced() : expression(2));
        if (take(end)) return args;
        need(",");
        if (trailing && take(end)) return args;
    }
}
Expr Parser::braced() {
    Depth guard(*this);
    auto loc = need("{").loc;
    if (!is(".")) return ctx.make(N::Init, loc, nullptr, list("}", true));
    Args members;
    for (;;) {
        if (!take("."))
            diagnostic(peek().loc, "cannot mix designated and positional initializers",
                       "E.init.designator");
        auto field = identifier();
        if (!is("{")) need("=");
        auto value = is("{") ? braced() : expression(2);
        members.push_back(ctx.make(N::Init, field.loc, nullptr, {value}, field.text));
        if (take("}")) break;
        need(",");
        if (take("}")) break;
    }
    return ctx.make(N::Init, loc, nullptr, std::move(members), "designated");
}
Expr Parser::expression(int min) {
    Depth guard(*this);
    auto a = prefix();
    for (;;) {
        int prec = precedence(peek().text);
        if (prec < min) break;
        auto op = pop();
        if (op.is("?")) {
            auto yes = expression();
            need(":");
            a = conditional(a, yes, expression(2), op.loc);
        } else if (prec == 2)
            a = assign(op.text, a, is("{") ? braced() : expression(2), op.loc);
        else
            a = binary(op.text, a, expression(prec + 1), op.loc);
    }
    return a;
}
Expr Parser::number(const Token& t) {
    auto s = t.text;
    bool hex = s.starts_with("0x") || s.starts_with("0X");
    if (!s.contains('.') && s.find_first_of(hex ? "pP" : "eE") == s.npos) {
        auto n = integerLiteral(t, ctx.opt.dialect);
        return ctx.literal(t.loc, ty.integer(n, t.loc), n.value);
    }
    std::erase(s, '\'');
    bool small = s.ends_with('f') || s.ends_with('F'),
         extended = s.ends_with('l') || s.ends_with('L');
    if (small || extended) s.pop_back();
    if (hex && s.find_first_of("pP") == s.npos)
        diagnostic(t.loc, "hexadecimal floating literal requires a binary exponent");
    char* end = nullptr;
    errno = 0;
    uint64_t bits = small ? std::bit_cast<uint32_t>(std::strtof(s.c_str(), &end))
                          : std::bit_cast<uint64_t>(std::strtod(s.c_str(), &end));
    if (end != s.data() + s.size() || errno == ERANGE)
        diagnostic(t.loc, "invalid or out-of-range floating literal");
    return literal(t.loc, bits, small ? K::Float : extended ? K::LongDouble : K::Double);
}
Expr Parser::stringValue() {
    auto first = pop();
    auto joined = decode(first, ctx.opt.dialect);
    while (peek().kind == Kind::String) {
        auto next = decode(pop(), ctx.opt.dialect);
        if (joined.prefix.empty()) joined.prefix = next.prefix;
        if (!next.prefix.empty() && next.prefix != joined.prefix)
            diagnostic(first.loc, "incompatible string encodings");
        joined.units.insert(joined.units.end(), next.units.begin(), next.units.end());
        joined.bytes += next.bytes;
        if (!next.suffix.empty()) joined.suffix = next.suffix;
    }
    if (!joined.suffix.empty())
        diagnostic(first.loc, "unknown string literal suffix '" + joined.suffix + "'");
    return ctx.stringNode(first, joined);
}
// A type name alone does not distinguish a cast from the beginning of a
// parenthesized expression, e.g. (Widget{1}, Widget{2}). Prefer the type-id
// interpretation only when it consumes the complete operand.
Ty Parser::enclosedType() {
    if (!typeStart()) return nullptr;
    size_t saved = pos;
    try {
        auto type = typeId();
        if (is(")")) return type;
    } catch (const Error& ex) {
        if (ex.code != "E.parse" && ex.code != "E.lookup.type") throw;
    }
    pos = saved;
    return nullptr;
}
Expr Parser::prefix() {
    Depth guard(*this);
    auto t = peek();
    if (is("+") || is("-") || is("!") || is("~") || is("*") || is("&") || is("++") || is("--")) {
        pop();
        return unary(t.text, prefix(), t.loc);
    }
    if (is("sizeof") && is("...", 1)) {
        pos += 2;
        need("(");
        auto id = identifier();
        need(")");
        auto entries = pack(id.text);
        if (!entries) diagnostic(id.loc, "expected a parameter pack", "E.template.pack");
        return ctx.literal(id.loc, ty.sizeType(), entries->size());
    }
    if (take("sizeof") || take("alignof")) {
        Ty type = nullptr;
        if (take("(")) {
            type = enclosedType();
            if (!type) {
                ++unevaluated;
                type = expression()->type;
                --unevaluated;
            }
            need(")");
        } else {
            ++unevaluated;
            type = prefix()->type;
            --unevaluated;
        }
        if (!type || type->incomplete()) diagnostic(t.loc, t.text + " requires a complete type");
        return ctx.literal(t.loc, ty.sizeType(), t.is("sizeof") ? type->size() : type->align());
    }
    if (take("noexcept")) {
        need("(");
        ++unevaluated;
        auto value = expression();
        --unevaluated;
        need(")");
        return literal(t.loc, !canThrow(value), K::Bool);
    }
    if (take("throw")) return throwExpression(t.loc);
    if (take("__builtin_cfcpp_exception")) {
        need("(");
        auto action = identifier().text;
        auto type = ty[K::Void];
        Args args;
        if (action == "count")
            type = ty[K::Int];
        else if (action == "current")
            type = ty.ptr(ty[K::Void]);
        else if (action == "retain" || action == "release" || action == "rethrow") {
            need(",");
            args.push_back(convert(expression(2), ty.ptr(ty[K::Void])));
        } else if (action != "terminate")
            diagnostic(t.loc, "invalid exception operation");
        need(")");
        ctx.exceptions = true;
        return ctx.make(N::ExceptionOp, t.loc, type, std::move(args), action);
    }
    if (take("typeid")) return postfix(typeIdExpression(t.loc));
    if (take("dynamic_cast")) {
        need("<");
        Ty target = typeId();
        need(">");
        need("(");
        auto e = expression();
        need(")");
        return postfix(dynamicCast(e, target, t.loc));
    }
    if (take("static_cast") || take("reinterpret_cast") || take("const_cast")) {
        need("<");
        Ty target = typeId();
        need(">");
        need("(");
        auto e = expression();
        need(")");
        if (t.is("static_cast") && ((target->ptr() && e->type->integral()) ||
                                    (target->integral() && target->k != K::Bool && e->type->ptr())))
            diagnostic(t.loc, "invalid static_cast involving a pointer");
        return postfix(convert(e, target, true));
    }
    if (is("(")) {
        ++pos;
        if (auto type = enclosedType()) {
            need(")");
            return convert(prefix(), type, true);
        }
        --pos;
    }
    if (take("new")) {
        Spec spec;
        auto type = pointerOps(specifiers(spec));
        if (type->incomplete() || type->ref()) diagnostic(t.loc, "invalid allocated type");
        if (type->object() && type->record->abstract)
            diagnostic(t.loc, "cannot allocate abstract class", "E.class.abstract");
        bool array = take("[");
        Expr count = nullptr;
        if (array) {
            count = convert(expression(), ty.sizeType());
            need("]");
        }
        Expr init = nullptr;
        if (is("{") || is("(")) {
            if (array) {
                init = braced();
                if (!init->children.empty())
                    diagnostic(t.loc, "explicit array new elements not supported");
            } else
                init = initializer(type, true);
        } else if (type->object())
            init = construct(type, {}, t.loc);
        auto n = ctx.make(N::New, t.loc, ty.ptr(type), {count, init});
        n->bits = array;
        return n;
    }
    if (take("delete")) {
        bool array = take("[");
        if (array) need("]");
        auto arg = decay(prefix());
        if (!arg->type->ptr()) diagnostic(t.loc, "delete requires a pointer");
        auto n = ctx.make(N::Delete, t.loc, ty[K::Void], {arg});
        n->bits = array;
        return n;
    }
    return postfix(primary());
}
Expr Parser::primary() {
    Token t = peek();
    if (is("[")) return lambda();
    if (is("requires")) return requiresExpression();
    if (t.kind == Kind::Number) return number(pop());
    if (t.kind == Kind::Character) {
        auto q = decode(pop(), ctx.opt.dialect);
        if (q.units.size() != 1 || !q.suffix.empty())
            diagnostic(t.loc, "unsupported character literal");
        K kind = q.prefix == "u8"  ? K::Char8
                 : q.prefix == "u" ? K::Char16
                 : q.prefix == "U" ? K::Char32
                 : q.prefix == "L" ? K::WChar
                                   : K::Char;
        return literal(t.loc, q.units[0], kind);
    }
    if (t.kind == Kind::String) return stringValue();
    if (take("true") || take("false")) return literal(t.loc, t.is("true"), K::Bool);
    if (take("nullptr")) return literal(t.loc, 0, K::Null);
    if (take("this")) {
        if (!self) diagnostic(t.loc, "invalid use of 'this'");
        if (owner && owner->lambda) {
            if (!owner->field("__cf_host")) diagnostic(t.loc, "'this' is not captured");
            auto host = named("__cf_host", t.loc);
            return host->type->ptr() ? host : address(host, t.loc);
        }
        return ctx.use(self, t.loc);
    }
    if (take("(")) {
        auto e = expression();
        need(")");
        if (e->kind == N::Name || e->kind == N::Field) e->parenthesized = true;
        return e;
    }
    if (take("__builtin_cfcpp_atomic")) return atomicExpression(t.loc);
    if (take("__builtin_cfcpp_bit_cast")) return bitCast(t.loc);
    if (is("__builtin_cfcpp_trait")) return trait();
    if (take("__builtin_cfcpp_constexpr_error")) {
        need("(");
        auto message = convert(expression(2), ty.ptr(ty.qualify(ty[K::Char], true)));
        need(")");
        return ctx.make(N::Trap, t.loc, ty[K::Void], {message}, "constant-diagnostic");
    }
    if (take("__builtin_cfcpp_precondition")) {
        need("(");
        auto cond = boolean(expression());
        need(")");
        return ctx.make(N::Trap, t.loc, ty[K::Void], {cond}, "precondition");
    }
    if (take("__builtin_is_constant_evaluated")) {
        need("(");
        need(")");
        return ctx.make(N::IsConstant, t.loc, ty[K::Bool]);
    }
    if (take("__builtin_trap") || take("__builtin_unreachable")) {
        need("(");
        need(")");
        return ctx.make(N::Trap, t.loc, ty[K::Void]);
    }
    if (typeStart() && (is("::", 1) || is("::") || is("<", 1))) {
        auto start = pos;
        auto name = qualifiedId(true);
        if (lookup(name) || !candidates(name).empty()) return named(name, t.loc);
        pos = start;
    }
    if (typeStart()) {
        Spec spec;
        auto type = specifiers(spec);
        if (type->k == K::Deduced) {
            bool listInit = is("{");
            Expr init;
            if (listInit)
                init = braced();
            else {
                need("(");
                init = ctx.make(N::Init, t.loc, nullptr, list(")"), "direct");
            }
            return initialize(deduceClass(type, init, t.loc), init, listInit);
        }
        if (is("{")) return initialize(type, braced(), true);
        if (take("(")) {
            auto args = list(")");
            if (type->object()) return construct(type, args, t.loc);
            if (args.empty()) return ctx.literal(t.loc, type, 0);
            if (args.size() != 1) diagnostic(t.loc, "expected a single expression");
            return convert(args[0], type, true);
        }
        error("expected a functional cast or braced initialization");
    }
    if (!t.id() && !is("::")) error("expected an expression");
    auto name = qualifiedId(true);
    return named(name, t.loc);
}
Expr Parser::postfix(Expr e) {
    for (;;) {
        auto t = peek();
        if (take("("))
            e = call(e, list(")"), t.loc);
        else if (take("[")) {
            auto index = expression();
            need("]");
            if (e->type && e->type->object()) {
                auto op = member(e, "operator[]", t.loc, false);
                e = call(op, {index}, t.loc);
            } else
                e = deref(binary("+", e, index, t.loc), t.loc);
        } else if (take(".") || take("->")) {
            take("template");
            auto id = is("operator") ? operatorId() : identifier().text;
            while (take("::"))
                id += "::" + identifier().text;
            e = member(e, id, t.loc, t.is("->"));
        } else if (take("++") || take("--"))
            e = unary(t.text, e, t.loc, true);
        else
            break;
    }
    return e;
}
} // namespace cf::front
