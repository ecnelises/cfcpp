#include "front/pp.hpp"
#include <algorithm>
#include <array>
#include <deque>
#include <memory>

namespace cf::front {
namespace {
[[noreturn]] void bad(const Loc& loc, string what) {
    fail(loc, std::move(what), "E.cpp.macro");
}
bool special(string_view s) {
    constexpr string_view names[] = {"__FILE__",           "__LINE__",    "__DATE__",
                                     "__TIME__",           "__COUNTER__", "__has_include",
                                     "__has_cpp_attribute"};
    return std::ranges::find(names, s) != std::end(names);
}
Tokens fragment(string_view text, const Loc& loc, Dialect d) {
    auto tokens = lex(text, loc.file, d);
    std::erase_if(tokens, [](auto& t) { return t.kind == Kind::Newline; });
    for (auto& t : tokens)
        t.loc = loc;
    return tokens;
}
} // namespace
bool Preprocessor::defined(string_view name) const {
    return macros.contains(string(name)) || special(name) ||
           (name == "__has_embed" && opt.dialect.year >= 26);
}
void Preprocessor::define(const Tokens& line) {
    if (line.empty() || !line[0].id())
        bad(line.empty() ? Loc{} : line.front().loc, "expected a macro name");
    auto& origin = line.front();
    auto& name = origin.text;
    if (name == "defined" || alternative(name) != name || special(name))
        bad(origin.loc, "invalid macro name '" + name + "'");
    Macro def;
    size_t p = 1;
    auto has = [&](string_view s) { return p < line.size() && line[p].is(s); };
    if (has("(") && !line[p].space) {
        def.function = true;
        ++p;
        if (!has(")")) {
            for (;;) {
                if (has("...")) {
                    def.variadic = true;
                    ++p;
                    break;
                }
                if (p >= line.size() || !line[p].id())
                    bad(origin.loc, "expected a macro parameter");
                auto& param = line[p++].text;
                if (std::ranges::find(def.params, param) != def.params.end())
                    bad(origin.loc, "duplicate macro parameter '" + param + "'");
                def.params.push_back(param);
                if (!has(",")) break;
                ++p;
            }
        }
        if (!has(")")) bad(origin.loc, "unterminated macro parameter list");
        ++p;
    }
    def.body = Tokens(line.begin() + p, line.end());
    if (!def.body.empty() && (def.body.front().is("##") || def.body.back().is("##")))
        bad(origin.loc, "'##' at edge of replacement list");
    for (size_t i = 0; i < def.body.size(); ++i) {
        auto& token = def.body[i];
        if (token.is("#") && def.function) {
            if (i + 1 == def.body.size() ||
                (!def.body[i + 1].is("__VA_ARGS__") && !def.body[i + 1].is("__VA_OPT__") &&
                 std::ranges::find(def.params, def.body[i + 1].text) == def.params.end()))
                bad(token.loc, "'#' must precede a macro parameter");
        }
        if ((token.is("__VA_OPT__") || token.is("__VA_ARGS__")) && !def.variadic)
            bad(token.loc, "variadic syntax outside a variadic macro");
    }
    if (auto it = macros.find(name); it != macros.end()) {
        auto& other = it->second;
        if (other.function != def.function || other.variadic != def.variadic ||
            other.params != def.params || render(other.body, true) != render(def.body, true))
            bad(origin.loc, "conflicting macro redefinition of '" + name + "'");
    }
    macros[name] = std::move(def);
}
Tokens Preprocessor::substitute(const Token& origin, const Macro& macro, const vector<Tokens>& args,
                                int depth) {
    auto count = macro.params.size();
    if (args.size() < count || (!macro.variadic && args.size() > count))
        bad(origin.loc, "wrong argument count for macro '" + origin.text + "'");
    std::unordered_map<string, Tokens> raw, expanded;
    for (size_t i = 0; i < count; ++i)
        raw.emplace(macro.params[i], args[i]);
    if (macro.variadic) {
        auto& rest = raw["__VA_ARGS__"];
        for (size_t i = count; i < args.size(); ++i) {
            if (i != count) rest.push_back({Kind::Punct, ",", origin.loc});
            rest.insert(rest.end(), args[i].begin(), args[i].end());
        }
    }
    auto prescan = [&](const string& name) -> const Tokens& {
        if (!expanded.contains(name)) expanded[name] = expand(raw.at(name), depth + 1);
        return expanded.at(name);
    };
    auto& body = macro.body;
    Tokens sequence;
    for (size_t i = 0; i < body.size(); ++i) {
        if (!body[i].is("__VA_OPT__")) {
            sequence.push_back(body[i]);
            continue;
        }
        size_t start = ++i;
        if (i == body.size() || !body[i].is("(")) bad(origin.loc, "expected '(' after __VA_OPT__");
        int nesting = 1;
        while (++i < body.size()) {
            if (body[i].is("__VA_OPT__")) bad(origin.loc, "nested __VA_OPT__");
            if (body[i].is("(")) ++nesting;
            if (body[i].is(")") && !--nesting) break;
        }
        if (nesting) bad(origin.loc, "unterminated __VA_OPT__");
        if (prescan("__VA_ARGS__").empty())
            sequence.push_back({Kind::Empty, "", origin.loc});
        else
            sequence.insert(sequence.end(), body.begin() + start + 1, body.begin() + i);
    }
    Tokens result;
    bool paste = false;
    for (size_t i = 0; i < sequence.size(); ++i) {
        Token t = sequence[i];
        t.loc = origin.loc;
        if (t.is("##")) {
            paste = true;
            continue;
        }
        Tokens part;
        if (macro.function && t.is("#")) {
            if (++i == sequence.size() || !raw.contains(sequence[i].text))
                bad(origin.loc, "invalid stringification");
            t.kind = Kind::String;
            t.text = stringLiteral(render(raw.at(sequence[i].text), true));
            part.push_back(t);
        } else if (raw.contains(t.text)) {
            bool join = paste || (i + 1 < sequence.size() && sequence[i + 1].is("##"));
            part = join ? raw.at(t.text) : prescan(t.text);
            if (part.empty() && join) part.push_back({Kind::Empty, "", t.loc});
            if (!part.empty()) part[0].space = t.space;
        } else
            part.push_back(t);
        if (paste) {
            if (result.empty() || part.empty()) bad(t.loc, "missing token paste operand");
            Token left = result.back();
            result.pop_back();
            auto& right = part.front();
            if (right.kind == Kind::Empty)
                right = left;
            else if (left.kind != Kind::Empty) {
                Tokens joined = fragment(left.text + right.text, t.loc, opt.dialect);
                if (joined.size() != 1)
                    bad(t.loc, "token paste does not form one preprocessing token");
                right = joined.front();
                right.space = left.space;
            }
            paste = false;
        }
        result.insert(result.end(), part.begin(), part.end());
    }
    if (paste) bad(origin.loc, "missing token paste operand");
    std::erase_if(result, [](auto& t) { return t.kind == Kind::Empty; });
    if (!result.empty()) result[0].space = origin.space;
    return result;
}
Tokens Preprocessor::expand(const Tokens& input, int depth) {
    if (depth > 128)
        bad(input.empty() ? Loc{} : input.front().loc, "macro argument recursion limit exceeded");
    // Rescan replacements together with the remainder of the input. The
    // disabled-name chain belongs to the token, not to the whole output line.
    struct Hide {
        string name;
        std::shared_ptr<const Hide> parent;
        int depth;
    };
    struct Item {
        Token token;
        std::shared_ptr<const Hide> hide;
    };
    std::deque<Item> todo;
    for (auto& t : input)
        todo.push_back({t, {}});
    Tokens out;
    bool space = false;
    while (!todo.empty()) {
        auto [t, hide] = std::move(todo.front());
        todo.pop_front();
        t.space |= space;
        space = false;
        bool blocked = false;
        if (t.id())
            for (auto h = hide; h; h = h->parent)
                if (h->name == t.text) {
                    blocked = true;
                    break;
                }
        auto it = macros.find(t.text);
        bool builtin = special(t.text) || (t.is("__has_embed") && opt.dialect.year >= 26);
        if (!t.id() || blocked || (it == macros.end() && !builtin)) {
            out.push_back(std::move(t));
            continue;
        }
        if (++expansions > 2000000) bad(t.loc, "macro expansion limit exceeded");
        if (builtin && !t.text.starts_with("__has_")) {
            if (t.is("__FILE__")) {
                t.kind = Kind::String;
                t.text = stringLiteral(t.loc.file);
            } else if (t.is("__DATE__") || t.is("__TIME__")) {
                t.kind = Kind::String;
                t.text = stringLiteral(t.is("__DATE__") ? date : time);
            } else {
                t.kind = Kind::Number;
                t.text = to_string(t.is("__LINE__") ? t.loc.line : counter++);
            }
            out.push_back(std::move(t));
            continue;
        }
        vector<Tokens> args;
        if (builtin || it->second.function) {
            auto open = std::find_if(todo.begin(), todo.end(),
                                     [](auto& item) { return item.token.kind != Kind::Newline; });
            if (open == todo.end() || !open->token.is("(")) {
                out.push_back(std::move(t));
                continue;
            }
            auto prefix = std::distance(todo.begin(), open) + 1;
            while (prefix--)
                todo.pop_front();
            Tokens current;
            int n = 0;
            bool closed = false;
            bool newline = false;
            while (!todo.empty()) {
                auto a = std::move(todo.front().token);
                todo.pop_front();
                if (a.kind == Kind::Newline) {
                    newline = true;
                    continue;
                }
                a.space |= newline;
                newline = false;
                if (n == 0 && (a.is(",") || a.is(")"))) {
                    if (a.is(",") || !args.empty() || !current.empty() || builtin ||
                        !it->second.params.empty())
                        args.push_back(std::move(current));
                    current.clear();
                    if (a.is(")")) {
                        closed = true;
                        break;
                    }
                    continue;
                }
                if (a.is("(")) ++n;
                if (a.is(")")) --n;
                current.push_back(std::move(a));
            }
            if (!closed) bad(t.loc, "unterminated invocation of '" + t.text + "'");
        }
        if (builtin) {
            if (args.size() != 1) bad(t.loc, "expected one argument to '" + t.text + "'");
            auto tokens = expand(args[0], depth + 1);
            int value = 0;
            if (t.is("__has_cpp_attribute")) {
                static const std::unordered_map<string, int> versions = {
                    {"deprecated", 201309},
                    {"maybe_unused", 201603},
                    {"fallthrough", 201603},
                    {"nodiscard", 201907},
                    {"likely", 201803},
                    {"unlikely", 201803},
                    {"no_unique_address", 201803},
                    {"noreturn", 200809}};
                auto key = render(tokens, true);
                if (versions.contains(key)) value = versions.at(key);
                if (key == "assume" && opt.dialect.year >= 23) value = 202207;
            } else {
                auto h = header(tokens, t.loc);
                auto path = find(h);
                if (!path.empty()) {
                    value = 1;
                    if (t.is("__has_embed") && fs::file_size(path) == 0) value = 2;
                }
            }
            t.kind = Kind::Number;
            t.text = to_string(value);
            out.push_back(std::move(t));
            continue;
        }
        auto list = substitute(t, it->second, args, depth);
        if (list.empty()) {
            space = t.space;
            continue;
        }
        int count = hide ? hide->depth + 1 : 1;
        if (count > 512 || list.size() + todo.size() + out.size() > 4000000)
            bad(t.loc, "macro rescan limit exceeded");
        auto disabled = std::make_shared<Hide>(t.text, hide, count);
        for (auto i = list.rbegin(); i != list.rend(); ++i)
            todo.push_front({std::move(*i), disabled});
    }
    return out;
}
bool Preprocessor::condition(Tokens line, const Loc& loc) {
    Tokens prepared;
    for (size_t i = 0; i < line.size(); ++i) {
        if (!line[i].is("defined")) {
            prepared.push_back(line[i]);
            continue;
        }
        bool paren = ++i < line.size() && line[i].is("(");
        if (paren) ++i;
        if (i == line.size() || !line[i].id()) bad(loc, "expected identifier after defined");
        auto& t = line[i];
        prepared.push_back({Kind::Number, defined(t.text) ? "1" : "0", t.loc});
        if (paren && (++i == line.size() || !line[i].is(")")))
            bad(loc, "expected ')' after defined");
    }
    return ppExpression(expand(prepared), opt.dialect, loc) != 0;
}
} // namespace cf::front
