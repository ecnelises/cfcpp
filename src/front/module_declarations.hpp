#pragma once
#include "front/ast.hpp"
#include <map>

namespace cf::front {
struct ModuleScope;
struct ModuleUnit;

// Owned declarations at a module boundary. Names are relative to the
// owning module. Types contain neither source tokens nor addresses in the
// producing Context. An importer interns them in its own TypeSystem.
struct ModuleDeclarations {
  static constexpr size_t max_layers = 512;
  struct Type {
    struct Layer {
      K kind;
      bool constant, vol;
    };
    string base;
    bool constant = false, vol = false;
    vector<Layer> layers;
    Ty intern(TypeSystem &types, const Loc &loc) const;
  };
  struct Parameter {
    string name;
    Loc location;
    Type type;
  };
  struct Signature {
    string name;
    Loc location;
    Type result;
    vector<Parameter> parameters;
    bool exported, defined, variadic, no_throw, explicit_noexcept, no_return;
  };
  struct Alias {
    Loc location;
    Type target;
    bool exported;
  };
  struct Import {
    string name;
    Loc location;
    bool reexport;
  };
  struct Space {
    Loc location;
    bool exported, imported;
  };

  Loc location;
  vector<Import> imports;
  std::map<string, Space> spaces;
  std::map<string, Alias> aliases;
  vector<Signature> functions;

  static ModuleDeclarations capture(const Context &ctx, const ModuleUnit &unit,
                                    const ModuleScope &scope);
  void restore(Context &ctx, ModuleScope &scope) const;
  Json json() const;
  static ModuleDeclarations read(const Json &stored, const string &name,
                                 const Dialect &dialect);
};
} // namespace cf::front
