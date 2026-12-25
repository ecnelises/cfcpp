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
  struct Selection {
    Loc use, declaration;
    string symbol;
    bool local;
  };
  struct DefaultUse {
    Loc use;
    string callee;
    size_t parameter;
    DefaultSyntax syntax;
    bool template_default = false;
    string binding;
    bool local = false;
  };
  struct Definition {
    Loc loc;
    string tokens, type;
    vector<Use> uses;
    bool attached = false;
    vector<DefaultUse> defaults;
  };
  Map<Definition> definitions;
  Map<Selection> constructors;
  void select_constructor(const Record &record, const string &kind,
                          const Variable &field, size_t index, Selection next);
  void implicit_default(Expr init);
  static void collect(const Context &ctx, Expr root, Ty result,
                      Definition &definition);
  static void type_use(Definition &definition, Ty type, const Loc &loc);
  void compare(const string &name, string key, Definition definition);

public:
  static void remember_default(Context &ctx, Expr root,
                               std::span<const Token> tokens);
  void add(const Context &ctx, const Function &function, const Loc &loc,
           std::span<const Token> tokens, bool attached);
  void add(const Context &ctx, const Variable &variable,
           std::span<const Token> specifiers, std::span<const Token> declarator,
           bool attached);
  void add(const Template &pattern, std::span<const Token> tokens,
           bool attached);
  void finish_unit(const Context &ctx);
  void add_enum(Ty type, const Vars &members, const Loc &loc,
                std::span<const Token> tokens, bool attached);
  void add(const Context &ctx, const Record &record, const Loc &loc,
           std::span<const Token> tokens, bool attached);
};
} // namespace cf::front
