#pragma once
#include "front/ast.hpp"

namespace cf::front {
// One source graph can compare definitions while their individual
// translation units still have ASTs. Nothing retained here points into
// a Context, whose lifetime ends before the next unit is parsed.
class DefinitionIndex {
  struct Use {
    enum Kind { Function, Object, Field } kind;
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
  static void collect(const Function &function, Definition &definition);
  void compare(const string &name, string key, Definition definition);

public:
  void add(const Function &function, const Loc &loc,
           std::span<const Token> tokens, bool attached);
  void add(const Record &record, const Loc &loc, std::span<const Token> tokens,
           bool attached);
};
} // namespace cf::front
