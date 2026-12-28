#pragma once
#include "front/ast.hpp"
#include <unordered_set>

namespace cf::ir {
class VM;
}
namespace cf::front {
class Parser;
// A handle has meaning only within this translation. Retain semantic
// identities separately for template arguments and linkage names.
enum class Entity {
  Null,
  Type,
  Alias,
  Namespace,
  NamespaceAlias,
  Variable,
  Binding,
  Field,
  Base,
  Enumerator,
  Function,
  Template,
  Parameter,
  Value,
  Object,
  Annotation,
  MemberSpec
};
struct Reflection {
  Entity kind = Entity::Null;
  string name;
  Ty type = nullptr;
  Loc loc;
  Variable *var = nullptr;
  Function *fn = nullptr;
  const Template *pattern = nullptr;
  Record *owner = nullptr;
  uint64_t target = 0;
  size_t index = 0;
  string key;
  std::optional<ir::Data> image;
  bool represents_type() const {
    return kind == Entity::Type || kind == Entity::Alias;
  }
};
using Handles = vector<uint64_t>;
using Operands = std::span<const uint64_t>;
// [expr.const.core], [expr.const.reflect] Each VM invocation has its own
// evaluation context. A failed evaluation destroys its pending declarations.
// The scopes are those enclosing the block, even inside a called helper.
struct EvaluationContext {
  enum class Mode { Probe, Constant, Block };
  Mode mode;
  string module;
  Record *owner = nullptr;
  Function *function = nullptr;
  bool track_definition = false;
  explicit EvaluationContext(bool required = true)
      : mode(required ? Mode::Constant : Mode::Probe) {}
  EvaluationContext(Record *owner, Function *function, bool track)
      : mode(Mode::Block), owner(owner), function(function),
        track_definition(track) {}
  EvaluationContext(const EvaluationContext &) = delete;
  EvaluationContext &operator=(const EvaluationContext &) = delete;
  ~EvaluationContext();

  struct Injection {
    Record body;
    Loc loc;
    vector<std::pair<Variable, uint64_t>> fields;
    Loc observed_at;
  };
  vector<Injection> pending;
  bool staged(Ty type) const {
    if (!type || !type->plain)
      return false;
    for (auto scope = this; scope; scope = scope->outer)
      for (const auto &item : scope->pending)
        if (item.body.type == type->plain)
          return true;
    return false;
  }
  void install(Context &ctx, ir::VM &vm);

private:
  ReflectionStore *store = nullptr;
  const EvaluationContext *outer = nullptr;
  void install_reflection(Context &ctx, ir::VM &vm);
};
struct ReflectionStore {
  Context &ctx;
  explicit ReflectionStore(Context &ctx) : ctx(ctx) {}
  bool active = false;
  const EvaluationContext *evaluating = nullptr;
  std::deque<Reflection> entries{Reflection{}};
  Map<uint64_t> indices;
  Map<Loc> locations;
  std::unordered_map<Ty, std::pair<Loc, Function *>> enum_locations;
  std::unordered_map<Variable *, Function *> locals;
  std::unordered_map<uint64_t, Handles> annotations;
  std::unordered_map<Variable *, Args> parameter_annotations;
  struct MemberOptions {
    int alignment = 0, width = -1;
    bool no_unique_address = false;
    Handles values;
  };
  std::unordered_map<uint64_t, MemberOptions> descriptions;
  // An importer can replay a block to restore a provider. Keep that
  // separate from observing a new definition in the current unit.
  struct Published {
    Loc loc;
    bool attached = false;
    Handles members;
  };
  std::unordered_map<const Record *, Published> published;
  std::unordered_map<uint64_t, TemplateInstance> arguments;
  std::unordered_map<Record *, Handles> implicit;
  std::deque<Function> implicit_functions;
  std::unordered_set<const Function *> implicit_set;
  std::unordered_map<const Function *, Function *> implicit_materialized;
  Map<string> static_data;

  const Reflection &get(uint64_t id, const Loc &loc) const;
  uint64_t intern(Reflection r);
  uint64_t type(Ty t);
  uint64_t named_alias(const string &name, Ty type);
  uint64_t alias(string name, Ty t, Loc loc, const Template *pattern = nullptr);
  uint64_t local_alias(string name, uint64_t target, Loc loc, Function *fn);
  uint64_t space(string name);
  uint64_t namespace_alias(string name, string target);
  uint64_t function(Function *f);
  uint64_t variable(Variable *v, Function *fn = nullptr);
  uint64_t parameter(uint64_t parent, size_t index);
  uint64_t pattern(const Template *t);
  uint64_t parent(const Reflection &r);
  uint64_t value(Ty t, ir::Data image, Loc loc);
  uint64_t object(Ty t, string symbol, int64_t displacement, Loc loc);
  uint64_t constant(Expr e);
  uint64_t promote(ir::VM &vm, const ir::Data &image, Ty t, bool text = false);
  bool accessible(const Reflection &r, uint64_t context, Loc loc,
                  uint64_t via = 0);
  Handles list(const EvaluationContext &evaluation, string_view name,
               uint64_t id, uint64_t context, Loc loc, uint64_t via = 0);
  const Handles &implicit_members(Record *record);
  Function *materialize_implicit(Function *f, ir::VM *vm = nullptr);
  Function *materialized_implicit(const Function *f) const;
  void publish_function(ir::VM &vm, Function &f);
  uint64_t trait(const EvaluationContext &evaluation, string_view name,
                 Operands args, Loc loc);
  uint64_t query(EvaluationContext &evaluation, ir::VM &vm, string_view name,
                 Operands args, Loc loc);
  uint64_t operation(ir::VM &vm, string_view name, Operands args, Loc loc);
  uint64_t application(Parser &source, const Template &def,
                       const vector<Tokens> &args, Loc loc, uint64_t entity = 0,
                       Ty alias_type = nullptr);
  const Loc &query_site(ir::VM &vm, const Loc &loc) const;
  uint64_t substitute(const EvaluationContext &evaluation, const Reflection &r,
                      Operands args, Loc loc, SemanticEvent &event);
  uint64_t substitute_resolved(const EvaluationContext &evaluation,
                               const Template &pattern, Operands args,
                               const Loc &loc, SemanticEvent &event);
  uint64_t substitute_syntax(const EvaluationContext &evaluation,
                             const Reflection &r, Operands args,
                             const Loc &loc);
  uint64_t annotate(uint64_t target, uint64_t constant, Loc loc);
  void annotate(uint64_t target, const Args &values);
  uint64_t member_spec(ir::VM &vm, Operands args, Loc loc);
  uint64_t define(EvaluationContext &evaluation, uint64_t type,
                  Operands members, Loc loc);
  void commit(EvaluationContext &evaluation);
  Expr expression(const Reflection &r, Loc loc);
};
ReflectionStore &reflections(Context &ctx);
void evaluate_block(Context &ctx, Expr call, Record *owner, Function *function,
                    bool track_definition);
} // namespace cf::front
