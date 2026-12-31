#pragma once
#include "engine/options.hpp"
#include "front/token.hpp"
#include <deque>
#include <memory>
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
  // Conditional input probes can change when no previously opened file
  // changed. Dependency scans retain their results, including misses.
  vector<Json> queries;
  bool windows_x64 = false;
  // Offsets after macro expansion. Keep original spellings for -E.
  vector<size_t> system_throws;
  string text() const { return render(tokens, false, true); }
  Tokens parser_tokens() const &;
  Tokens parser_tokens() &&;
};
struct Macro {
  bool function = false, variadic = false;
  vector<string> params;
  Tokens body;
  bool compatible(const Macro &other) const;
};
// [cpp.import] Each #define denotes a distinct definition. Multiple paths
// through a diamond import the same definition and its first #undef.
struct MacroHistory {
  using Definition = std::shared_ptr<const Macro>;
  std::unordered_set<Definition> active, removed;
  void merge(const MacroHistory &from);
};
using MacroTable = std::unordered_map<string, MacroHistory>;
struct HeaderSource {
  Preprocessed source;
  MacroTable macros;
  string path;
};
struct HeaderCache {
  std::unordered_map<string, HeaderSource> sources;
  std::unordered_set<string> active;
};
class Preprocessor {
  const CompileRequest &opt;
  using Definition = MacroHistory::Definition;
  std::unordered_map<string, Definition> macros;
  struct SavedMacro {
    Definition definition;
    std::unordered_set<Definition> active;
    bool conflict = false;
  };
  std::unordered_map<string, vector<SavedMacro>> saved_macros;
  struct PackState {
    string name;
    uint8_t alignment;
  };
  vector<PackState> pack_stack;
  uint8_t packing = 0;
  void pack_pragma(const Tokens &args, const Loc &loc);
  std::unordered_set<string> once, conflicts;
  MacroTable definitions;
  HeaderCache local_cache;
  HeaderCache &headers;
  void undefine(const string &id);
  void merge_macros(const MacroTable &table);
  bool import_header(const Tokens &tokens, size_t begin, size_t end);
  vector<fs::path> files, search;
  bool system_header() const;
  bool system_dependency = false;
  Preprocessed result;
  size_t expansions = 0;
  bool in_condition = false, in_embed_query = false;
  int counter = 0;
  string date, time;
  void file(const fs::path &path, string_view source);
  void define(const Tokens &line);
  void pragma(Tokens line, const Loc &loc, int depth = 0,
              bool expanded = false);
  void pragma_operator(const Token &op, Tokens argument, int depth);
  Tokens expand(const Tokens &input, int depth = 0);
  struct ScanToken;
  using Replacement = vector<ScanToken>;
  Replacement rescan(std::deque<ScanToken> input, int depth,
                     Tokens *output = nullptr);
  Replacement substitute(const Token &origin, const Macro &macro,
                         const vector<Replacement> &args, int depth);
  bool condition(Tokens input, const Loc &loc);
  struct Header {
    string name;
    bool system;
    size_t count;
    bool system_path = false;
    bool working_directory = false;
  };
  Header header(const Tokens &line, const Loc &loc);
  fs::path find(Header &h, bool opening = false);
  int resource(Tokens tokens, const Loc &loc, bool query, int depth);
  void include(Tokens tokens, const Loc &loc, bool embed);
  void include_file(Header h, const Loc &loc);
  void warning(const Loc &loc, string message);
  bool defined(string_view name) const;

public:
  explicit Preprocessor(const CompileRequest &opts,
                        HeaderCache *cache = nullptr);
  Preprocessed primary(const fs::path &path,
                       std::optional<string_view> source = {});
  Preprocessed run(const fs::path &path);
  Preprocessed run(const fs::path &path, string_view source);
};
uint64_t pp_expression(const Tokens &tokens, const CompileRequest &options,
                       const Loc &loc, bool limit = false);
Json scan(const CompileRequest &opt, string_view format,
          string_view primary_output = {});
vector<fs::path> header_search(const CompileRequest &opt);
} // namespace cf::front
