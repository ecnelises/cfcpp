#pragma once
#include "front/dependent.hpp"
#include "front/parser.hpp"

namespace cf::front {
std::optional<vector<Tokens>> parameter_forms(const Template &def,
                                              Tokens *result = nullptr);
size_t parameter_id(std::span<const Token> form);
void check_template_binding(const Template &def, const Token &name);
void adjust_array_parameter(Tokens &form, bool conversion = false);
Tokens::iterator parameter_default(Tokens &form);
Loc strip_parameter_attributes(Tokens &form);
size_t specifier_end(std::span<const Token> body, size_t start);
bool corresponding_templates(Context &ctx, const Template &a,
                             const Template &b);
std::optional<string> template_identity(const Template &def);
bool equivalent_parameters(const vector<TemplateParam> &a,
                           const vector<TemplateParam> &b);
string_view class_template_key(const Template &def);
std::optional<string>
canonical_value_type(const TemplateParam &param, const Parser *parser,
                     const Template *owner, const Map<string> &names,
                     const Map<Tokens> *bindings = nullptr);
bool equivalent_heads(const Template &a, const Template &b,
                      const Parser *parser = nullptr);
void rename_parameters(Tokens &tokens, const Map<string> &renames);
void merge_template_defaults(Template &target, const Template &source, Loc loc);
void rebind_parameters(Scope &scope, const vector<TemplateParam> &from,
                       const vector<TemplateParam> &to);

// [temp.constr.atomic] Keep the elements of a mapped pack separate from
// its spelling. A mapped argument may itself end in an unexpanded ellipsis.
struct NormalizedArguments {
  Map<Tokens> tokens;
  Map<vector<Tokens>> packs;
  // Fixed types and converted constants remain available to later defaults and
  // to expressions in an alias or concept composed with this mapping.
  Map<Ty> types;
  Map<vector<Ty>> type_packs;
  Map<Variable *> constants;
  Map<vector<Variable *>> constant_packs;
  // [temp.dep.type] Lookup in the current instantiation uses the whole
  // symbolic type. The selected record alone loses the argument order.
  struct Instance {
    const Record *record;
    Tokens type;
    Map<Tokens> members;
    Map<string> variables;
  };
  vector<Instance> enclosing;
  // A member or constant parameter can have a dependent value but a
  // fixed type for an unevaluated operand.
  Map<Ty> object_types;
  void parameter_type(const TemplateParam &param) {
    if (param.value_type && !param.pack)
      object_types[param.name] = param.value_type;
    else
      object_types.erase(param.name);
  }
};

struct TemplateValue {
  Expr expression;
  string key;
  bool unit_local = false;
};
TemplateValue template_value(Context &ctx, Expr expression);
TemplateValue parameter_image(Context &ctx, Variable temp);
bool equivalent_values(Context &ctx, Expr left, Expr right);

// Ordinary call parameters permit implicit conversions. The arguments
// inside a deduced template-id must match the corresponding specialization.
struct TemplateMatch {
  // Scope of an explicitly written argument, or the declaring scope
  // of a default. The destination accumulates earlier parameters.
  struct Normalizer {
    const Parser &parser;
    const Template &head;
    const Template *target;
    NormalizedArguments &mapped;
    unsigned depth = 0;

    bool fixed_input(Parser &input, const NormalizedArguments &source) const;
    Ty fixed_type(const Tokens &tokens, const NormalizedArguments &source,
                  const TemplateParam &param) const;
    std::optional<Token> constant(const Tokens &tokens,
                                  const NormalizedArguments &source,
                                  const TemplateParam &param) const;
    Tokens project(const Tokens &tokens, const NormalizedArguments &source,
                   const TemplateParam *param) const;
    void append(const Tokens &arg, const NormalizedArguments &source,
                const TemplateParam *param, vector<Tokens> &result) const;
  };

  // The guide matcher still consumes declarator tokens. Project only
  // the bound type it needs, independently of a source template body.
  static std::optional<Tokens>
  project(const DependentType &type, const Template &def,
          const DependentClass::Field *field = nullptr);

  Parser &parser;
  const Template &def;
  size_t explicit_count = 0;
  int order = 0;
  // A deduction from any other position takes precedence over the
  // type implied by an array bound, independent of deduction order.
  vector<string> bound_types;
  Map<Ty> types;
  Map<Expr> values;
  struct DeducedPack {
    vector<TemplateArgument> elements;
    std::optional<size_t> size;
  };
  Map<DeducedPack> packs;
  size_t pack_position = 0;
  struct PendingArgument {
    Tokens pattern;
    TemplateArgument actual;
    size_t index;
    std::optional<DependentApplication> alias;
    const TemplateParam *slot = nullptr;
  };
  Json *last_substitution = nullptr;
  vector<PendingArgument> pending_arguments;
  bool expansion(const Tokens &form, size_t size);
  bool convertible(const Tokens &form, Expr argument) const;

  const TemplateParam *parameter(const Token &token) const;
  const TemplateParam *parameter_at(std::span<const Token> form,
                                    size_t pos) const;
  bool any(std::span<const Token> form) const;
  const TemplateInstance *instance(Ty type) const;
  bool has_deducible_parameter(const Tokens &form) const;
  static Result<Ty> form_array(Context &ctx, Ty element, Expr bound,
                               const Loc &loc, bool field = false);
  static Ty bound_type(Context &ctx, const Scope &scope, const string &name,
                       const Loc &loc, bool as_template = false);
  static Result<Ty> member_type(Context &ctx, Ty owner, const string &name,
                                const Loc &loc, const Parser *access = nullptr);
  static std::optional<DependentType>
  template_reference(Context &ctx, const Template &def,
                     const TemplateParam &param, std::span<const Token> tokens,
                     size_t visible);
  static Expr convert_value(Context &ctx, Ty type, Expr value);
  static Ty fixed_named_type(Context &ctx, const Template &def,
                             std::span<const Token> &tokens,
                             const ValueScope *names = nullptr);
  // Form an empty parameter list at the declaration, before deduction,
  // redeclaration matching or substitution can change its arity.
  static void normalize_void_parameter(Context &ctx, Template &def);
  static bool void_parameter(Context &ctx, const Template &def,
                             std::span<const Token> form);
  static bool fixed_void(Context &ctx, const DependentType &type);
  static bool substituted_void(const Parser &parser,
                               std::span<const Token> form);
  static bool resolved_arguments(const Template &def, size_t arity);
  static Result<string>
  bind_resolved(Parser &binding, const Template &def,
                const vector<TemplateArgument> &arguments, const Loc &loc,
                vector<TemplateDefault> *defaults = nullptr);
  static Result<vector<TemplateArgument>>
  resolve_head(Context &ctx, const TemplateParam &head,
               const vector<TemplateArgument> &arguments, const Loc &loc,
               const Scope *outer);
  static Result<Ty> apply_type(Context &ctx, const Template &def,
                               const vector<TemplateArgument> &arguments,
                               const Loc &loc,
                               const TemplateParam *head = nullptr,
                               const Scope *outer = nullptr,
                               vector<TemplateDefault> *defaults = nullptr);
  static vector<Tokens> take_arguments(Context &ctx,
                                       std::span<const Token> &tokens);
  static const Template *primary(Parser &scope, std::span<const Token> name);
  static std::shared_ptr<const DependentApplication>
  nested_application(Context &ctx, const Template &def,
                     std::span<const Token> &tokens, unsigned depth,
                     PackExpansion *expansion, const ValueScope *names);
  const Template *expand_alias(Tokens &form,
                               PendingArgument *written = nullptr) const;
  enum class Use {
    Type,
    // A component of a call argument can undergo qualification
    // conversion but does not receive top-level decay.
    Qualified,
    ArrayBound,
    Exact,
    Call,
    Conversion,
    ReferenceConversion
  };
  bool overload_argument(const Parser &use, Tokens form, Expr arg);
  std::optional<bool> function_pattern(const Tokens &form, Ty actual, Use use,
                                       bool trial = false);
  bool argument(Tokens form, TemplateArgument arg, Use use = Use::Type,
                bool lvalue = false, const TemplateParam *slot = nullptr);
  bool list(const vector<Tokens> &forms, std::span<const TemplateArgument> args,
            bool exact = false, const Template *primary = nullptr);
  bool template_id(const vector<Tokens> &forms,
                   const TemplateInstance &instance, bool exact = false);
  bool accepts(const TemplateParam &param, Ty argument,
               const Scope &binding) const;
  Ty declared_type(Parser &type, const TemplateParam &param,
                   const Scope &binding) const;
  bool capture(const TemplateParam &param, TemplateArgument arg);
  bool bind_value(const TemplateParam &param, const string &name, Expr expr,
                  const Loc &loc, string &key, Vars *pending = nullptr) const;
  bool default_arguments(const Template &primary,
                         const vector<TemplateArgument> &args, size_t count);
  bool bind_partial(Scope &binding, const Loc &loc,
                    std::optional<Error> *reason = nullptr) const;
  bool check_arguments(const Scope &binding,
                       std::optional<Error> *reason = nullptr) const;
  static bool select_pack_element(Parser &input, size_t position);
  static bool matches_constant(Parser &input, TemplateArgument actual,
                               const TemplateParam *slot);
  bool fixed(Tokens form, TemplateArgument arg, const TemplateParam *slot);
};
vector<std::span<const Token>>
split_argument_views(std::span<const Token> tokens);
vector<Tokens> split_arguments(const Tokens &tokens);
TemplateInstance template_instance(const Template &def, const Scope &binding);
void check_instantiation(Instantiation previous, Instantiation next, Loc loc);
Template &declare_specialization(Context &ctx, Ty type, const Loc &loc,
                                 bool forward);
} // namespace cf::front
