#pragma once
#include "front/ast.hpp"

namespace cf::front {
// One source graph can compare definitions while their individual
// translation units still have ASTs. Nothing retained here points into
// a Context, whose lifetime ends before the next unit is parsed.
class DefinitionIndex {
  struct Use {
    enum Kind { Function, Object, Type, Enumerator } kind;
    Loc loc;
    string name, identity;
    bool local = false;
  };
  struct Definition {
    Loc loc;
    string tokens, type;
    vector<Use> uses;
    bool attached = false;
  };
  Map<Definition> definitions;
  static void collect(Expr root, Ty result, Definition &definition);
  static void type_use(Definition &definition, Ty type, const Loc &loc);
  void compare(const string &name, string key, Definition definition);

public:
  void add(const Function &function, const Loc &loc,
           std::span<const Token> tokens, bool attached);
  void add(const Variable &variable, std::span<const Token> specifiers,
           std::span<const Token> declarator, bool attached);
  void add(const Template &pattern, std::span<const Token> tokens,
           bool attached);
  void specializations(const Context &ctx);
  void add_enum(Ty type, const Vars &members, const Loc &loc,
                std::span<const Token> tokens, bool attached);
  void add(const Record &record, const Loc &loc, std::span<const Token> tokens,
           bool attached);
};
} // namespace cf::front
