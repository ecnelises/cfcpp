#pragma once
#include "front/token.hpp"
#include "tools/options.hpp"
#include <unordered_map>
#include <unordered_set>

namespace cf::front {
struct Include {
    string from, path;
    Loc loc;
    bool system = false, embedded = false;
};
struct Preprocessed {
    Tokens tokens;
    vector<Include> includes;
    vector<Json> warnings;
    string text() const { return render(tokens); }
    Tokens parserTokens() const;
};
struct Macro {
    bool function = false, variadic = false;
    vector<string> params;
    Tokens body;
};
class Preprocessor {
    const Options& opt;
    std::unordered_map<string, Macro> macros;
    std::unordered_set<string> once;
    vector<fs::path> files, search;
    Preprocessed result;
    size_t expansions = 0;
    int counter = 0;
    string date, time;
    void file(const fs::path& path, string_view source);
    void define(const Tokens& line);
    Tokens expand(const Tokens& input, int depth = 0);
    Tokens substitute(const Token& origin, const Macro& macro, const vector<Tokens>& args,
                      int depth);
    bool condition(Tokens input, const Loc& loc);
    struct Header {
        string name;
        bool system;
        size_t count;
    };
    Header header(const Tokens& line, const Loc& loc);
    fs::path find(const Header& h);
    void include(Tokens tokens, const Loc& loc, bool embed);
    void warning(const Loc& loc, string message);
    bool defined(string_view name) const;

  public:
    explicit Preprocessor(const Options& opts);
    Preprocessed run(const fs::path& path);
    Preprocessed run(const fs::path& path, string_view source);
};
int64_t ppExpression(const Tokens& tokens, Dialect dialect, const Loc& loc);
Json scan(const Options& opt);
int preprocessCommand(const Options& opt);
} // namespace cf::front
