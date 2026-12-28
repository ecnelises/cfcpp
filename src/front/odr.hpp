#pragma once
#include "front/ast.hpp"

namespace cf::front {
// The same comparison handles a source graph and independently compiled
// units. The evidence owns its data after the AST and Context are gone.
class DefinitionIndex {
  struct Use {
    enum Kind { Function, Object, Type, Enumerator } kind;
    Loc loc;
    string name, identity;
    bool local = false;
  };
  enum class Operation { Default, Copy, Move, CopyAssign, MoveAssign };
  struct Selection {
    Loc use, declaration;
    string symbol;
    bool local;
    string owner, subobject;
    Operation operation = Operation::Default;
    bool declared = false;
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
  struct Layout {
    struct Field {
      int offset, shift, width, link;
      int vbtable_index = 0;
      bool operator==(const Field &) const = default;
    };
    int size = 0, alignment = 0, base_size = 0;
    vector<Field> fields;
    void observe(const Record &r);
    bool operator==(const Layout &) const = default;
  };
  struct Definition {
    Loc loc;
    string tokens, type;
    vector<Use> uses;
    bool attached = false;
    vector<DefaultUse> defaults;
    DefaultSyntax::Sites sites;
    std::map<unsigned, vector<DefaultUse>> arguments;
    string name;
    Layout layout;
    // An empty injected class still has a characteristic sequence.
    std::optional<vector<string>> characteristic;
  };
  Map<Definition> definitions;
  Map<Selection> selections;
  void select_subobject(const Record &record, Operation operation,
                        const Variable &field, size_t index, Selection next,
                        const Function *declaration = nullptr);
  void implicit_default(Expr init);
  static void collect_function(const Context &ctx, const Function &f,
                               Definition &definition);
  static void collect(const Context &ctx, Expr root, Ty result,
                      Definition &definition, bool argument = false);
  static bool template_default(vector<DefaultUse> &out, const Template &pattern,
                               const TemplateDefault &used, const Loc &loc,
                               const string &key);
  static void collect_ids(const Context &ctx, Definition &definition);
  static void type_use(Definition &definition, Ty type, const Loc &loc);
  void compare(const Context &ctx, const string &name, string key,
               Definition definition);

  void merge(string key, Definition current);
  void merge(string key, Selection next);

public:
  Json image(const CompileRequest &request) const;
  void read(const CompileRequest &request, const string &path);
  static void remember_template_id(Context &ctx, unsigned site, const Loc &loc,
                                   const Template &pattern,
                                   vector<TemplateDefault> arguments);
  static void remember_default(Context &ctx, Expr root,
                               std::span<const Token> tokens);
  void add(const Context &ctx, const Function &function, const Loc &loc,
           std::span<const Token> tokens, bool attached);
  void add(const Context &ctx, const Variable &variable,
           std::span<const Token> specifiers, std::span<const Token> declarator,
           bool attached);
  void add(const Context &ctx, const Template &pattern,
           std::span<const Token> tokens, bool attached);
  void finish_unit(const Context &ctx);
  void add_enum(const Context &ctx, Ty type, const Vars &members,
                const Loc &loc, std::span<const Token> tokens, bool attached);
  void add(const Context &ctx, const Record &record, const Loc &loc,
           std::span<const Token> tokens, bool attached);
};
} // namespace cf::front
