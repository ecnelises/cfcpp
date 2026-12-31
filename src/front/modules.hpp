#pragma once
#include "front/ast.hpp"
#include "front/module_declarations.hpp"
#include "front/odr.hpp"
#include "front/pp.hpp"
#include <deque>
#include <map>
#include <set>

namespace cf::front {
struct ModuleUnit;
struct ModuleDirective {
  enum Kind { Global, Named, Private, Import } kind;
  size_t begin, end;
  Loc loc;
  bool exported = false;
  string name, lookup;
  ModuleUnit *provider = nullptr;
  string expected_provider;
};

// Shared between P1689 scanning and actual compilation.
vector<ModuleDirective> module_directives(const Tokens &tokens, bool strict);
fs::path header_path(const CompileRequest &opt,
                     const ModuleDirective &directive);

struct ModuleUnit {
  string path, name;
  Tokens tokens;
  vector<ModuleDirective> directives;
  vector<Json> warnings;
  vector<Include> includes;
  bool interface = false, header = false, primary_input = false;
  bool private_omitted = false;
  std::optional<ModuleDeclarations> declarations;
  size_t import_limit() const;
  Loc location;
  bool partition() const { return name.contains(':') && !header; }
  bool provides() const { return header || interface || partition(); }
  string primary() const { return name.substr(0, name.find(':')); }
  void check_name() const;
  void describe();
  Json summary() const;
};

struct ModuleBinding {
  Ty type = nullptr;
  Variable *value = nullptr;
  Overloads functions;
  vector<Template *> templates;
  bool is_namespace = false;
  bool is_inline = false;
  bool from_using = false;
  string namespace_alias, type_domain;
  // A missing value denotes an ordinary class. Header-backed exports
  // retain either a forward declaration or a reachable definition.
  std::optional<Loc> header_class;
};
using PublicNames = std::map<string, ModuleBinding, std::less<>>;

struct ModuleScope {
  struct UsingRecord {
    string name;
    string target;
    string kind;
    Loc loc;
    bool exported = false;
    unsigned entity = 0;
  };
  struct UsingEnumRecord {
    string space;
    string enum_name;
    Loc loc;
    bool exported = false;
  };
  struct UsingDirectiveRecord {
    string space;
    string target;
    Loc loc;
  };
  string prefix;
  bool interface = false, private_fragment = false;
  PublicNames published;
  Loc unsupported_using;
  vector<UsingRecord> using_decls;
  vector<UsingEnumRecord> using_enums;
  vector<UsingDirectiveRecord> using_directives;
  // Only imported purviews need a disambiguator for internal symbols.
  string local_suffix;

  // Partitions of the same named module share a lookup domain. Keep the
  // imported entities alive for lookup and serialize only this unit's changes.
  unsigned partition_epoch = 0;
  bool inherited(unsigned epoch) const {
    return epoch && epoch <= partition_epoch;
  }
  struct PriorFunction {
    Loc declaration;
    size_t defaults;
    bool defined, exported;
  };
  std::unordered_map<Function *, PriorFunction> partition_functions;
  FileSet partition_forwards, partition_externs;
  void remember_partition(Context &ctx);
  FileSet unnamed;
  // Visible only while binding the contents of a class template.
  const Template *defining_class = nullptr;
  void finish_import(Context &ctx, size_t vars, size_t functions,
                     size_t templates) const;

  ModuleBinding &binding(const string &name);
  void publish_function(Context &ctx, const string &name, Function &function);
  void publish_template(Context &ctx, const string &name, Template &pattern);
  void publish_type(Context &ctx, const string &name, Ty type);
  void publish_object(Context &ctx, const string &name, Variable &object);
  void expose(Context &ctx, const PublicNames &names, bool reexport, Loc loc);
};

// A graph owns the preprocessed sources for one driver invocation.
// Semantic types, template bindings and IR always belong to one Context.
class ModuleGraph {
  const CompileRequest &opt;
  HeaderCache headers;
  DefinitionIndex definitions;
  std::deque<ModuleUnit> units;
  Map<ModuleUnit *> providers;
  // The serialized names have an independent lifetime from the AST.
  std::unordered_map<const ModuleUnit *, Json> expected_exports,
      observed_exports;
  std::optional<ModuleDeclarations> boundary;
  Json export_index(const PublicNames &names, bool semantic,
                    const Map<string> &domains,
                    const vector<ir::Data> &strings) const;
  std::unordered_set<ModuleUnit *> visiting, completed;
  vector<ModuleUnit *> roots, ordered;
  ModuleUnit &register_unit(ModuleUnit unit, bool dependency = false);
  ModuleUnit &read_interface(const fs::path &path, string_view expected = {},
                             bool primary = false);
  ModuleUnit &resolve(ModuleDirective &directive);
  void visit(ModuleUnit &unit, const Loc &use);
  void translate_unit(Context &ctx, const ModuleUnit &root, bool capture,
                      bool semantic, Tokens *consumable);

public:
  explicit ModuleGraph(const CompileRequest &opts) : opt(opts) {}
  ModuleUnit &add(string path, std::optional<string_view> source = {});
  const vector<ModuleUnit *> &plan(ModuleUnit *only = nullptr);
  void translate(Context &ctx, const ModuleUnit &root, bool capture = false,
                 bool semantic = false);
  // Consume the tokens of a non-module source that will not be replayed.
  // Providers retain their input for subsequent imports.
  void translate_once(Context &ctx, ModuleUnit &root);
  Json image(const ModuleUnit &root, bool import_only = false) const;
  void import_definitions(const string &path) { definitions.read(opt, path); }
  Json definition_image() const { return definitions.image(opt); }
};
} // namespace cf::front
