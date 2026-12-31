#pragma once
#include "front/ast.hpp"
#include <functional>
#include <variant>

namespace cf::front {
bool supported_template_parameters(std::span<const TemplateParam> params,
                                   bool function = false);

struct DependentApplication;
struct ValueScope;
struct ValueSubstitution;
class Parser;
// One ellipsis can expand template and function parameters together.
// Indices belong to their respective parameter lists.
struct PackExpansion {
  struct Slot {
    size_t index;
    bool method;
    bool operator==(const Slot &) const = default;
  };
  vector<Slot> slots;
  void add(size_t index, bool method = false);
  bool empty() const { return slots.empty(); }
  bool operator==(const PackExpansion &) const = default;
  size_t width(const Template &def, const Scope &scope, const Loc &loc,
               const FunctionBindings *arguments = nullptr) const;
  void select(const Template &def, Scope &scope, size_t position, const Loc &loc,
              vector<TemplateArgument> *bindings = nullptr) const;
};
enum class DeducedType { None, Auto, DecltypeAuto };
// A type-id starts with a fixed type, a positional parameter or a bound
// template-id. Each declarator operator retains its own source site.
struct DependentType {
  struct Cv {
    bool constant = false, vol = false, unaligned = false;
    bool operator==(const Cv &) const = default;
  };
  struct Layer {
    K kind;
    Loc loc;
    Cv cv;
    ValuePattern bound;
  };
  Loc loc;
  Ty fixed = nullptr;
  std::optional<size_t> parameter;
  ValuePattern pack_index;
  ValuePattern decltype_expr;
  std::optional<size_t> ttp_param;
  vector<PackExpansion> ttp_expansions;
  vector<std::variant<DependentType, ValuePattern>> ttp_args;
  std::shared_ptr<const DependentApplication> nested;
  bool self_type = false;
  vector<string> member_path;
  Cv cv;
  vector<Layer> layers;
  DeducedType placeholder = DeducedType::None;
  bool deduced() const { return placeholder != DeducedType::None; }
  bool plain_auto() const {
    return placeholder == DeducedType::Auto && cv == Cv{} && layers.empty();
  }
  static std::optional<DependentType>
  parse(Context &ctx, const Template &def, std::span<const Token> tokens,
        unsigned depth = 0, string_view self_name = {},
        PackExpansion *expansion = nullptr, bool allow_placeholder = false,
        const ValueScope *names = nullptr, DependentType *specifiers = nullptr);
  static std::optional<DependentType>
  declarator(Context &ctx, const Template &def, DependentType specifiers,
             std::span<const Token> operators,
             PackExpansion *expansion = nullptr,
             const ValueScope *names = nullptr);
  Result<Ty>
  substitute(Context &ctx, const Template &def, const Scope &scope,
             Ty self = nullptr, const Parser *access = nullptr,
             const vector<TemplateArgument> *bindings = nullptr) const;
  Result<Ty> substitute_field(Context &ctx, const Template &def,
                              const Scope &scope, Ty self,
                              const Parser &access) const;
  Result<Ty> substitute(const ValueSubstitution &env,
                        const Parser &access) const;
  std::optional<DependentType> projection(Context &ctx, const Template &def,
                                          size_t arity) const;
  bool equivalent(Context &ctx, const DependentType &other) const;
  bool dependent(const Template &def) const;
  Tokens canonical_tokens(const Template &def) const;
};

// A member object (including a constexpr static data member) cannot
// contain the incomplete class itself. A pointer or reference to that
// class, or a type selected through it, is a different case.
template <class Pattern> bool incomplete_self_member(const Pattern &type) {
  if (!type.self_type || !type.member_path.empty())
    return false;
  for (const auto &layer : type.layers)
    if (layer.kind != K::Array)
      return false;
  return true;
}

// Distinguish the permitted parameter forms in both the source parser
// and the declaration image reader.
enum class ParameterForm {
  Ordinary,
  ExplicitObject,
  FreeTemplate,
  MemberTemplate
};
constexpr bool allows_parameter_pack(ParameterForm form) {
  return form == ParameterForm::FreeTemplate ||
         form == ParameterForm::MemberTemplate;
}

struct DependentParameter {
  string name;
  Loc loc;
  DependentType type;
  ValuePattern default_value;
  bool is_object_param = false;
  PackExpansion expansion;
};

enum class MemberUsingKind { Name, Type, Constructor };

// Template arguments remain positional until a specialization needs its
// class layout, member declarations or a particular definition.
struct DependentClass {
  struct Base {
    DependentType type;
    Loc loc;
    Access access = Access::Public;
    bool is_virtual = false;
  };
  // Transient scopes for definition-time lookup. Only type patterns
  // that are independent of these scopes can be bound in the namespace.
  struct Lookup {
    const Lookup *outer;
    const FileSet &members;
    std::span<const Base> bases;
  };
  struct NestedClass {
    string name;
    Loc loc;
    Access access = Access::Public;
    std::shared_ptr<const DependentClass> pattern;
  };
  struct Alias {
    string name;
    Loc loc;
    DependentType type;
    Access access = Access::Public;
    // A bound or nested template-id may use an earlier class constant.
    size_t statics_before = 0;
  };
  struct NestedEnum {
    struct Enumerator {
      string name;
      Loc loc;
      ValuePattern value;
    };
    string name;
    Loc loc;
    bool scoped = false;
    bool fixed_base = false;
    K underlying = K::Int;
    Access access = Access::Public;
    vector<Enumerator> enumerators;
  };
  struct StaticConst {
    string name;
    Loc loc;
    DependentType type;
    ValuePattern value;
    Access access = Access::Public;
    // This declarator shares the previous declarator's auto specifier.
    bool shared_auto = false;
  };
  struct StaticAssert {
    Loc loc;
    ValuePattern condition;
    string message;
  };
  struct EnumImport {
    Ty type;
    Loc loc;
    Access access = Access::Public;
  };
  struct MemberUsing {
    DependentType base;
    string name;
    Loc loc;
    Access access = Access::Public;
    MemberUsingKind kind = MemberUsingKind::Name;
  };
  struct DefaultedEq {
    Loc loc;
    Access access = Access::Public;
    bool is_friend = false;
    bool by_value = false;
    bool is_noexcept = false;
    bool is_spaceship = false;
    string ordering;
    ValuePattern noexcept_expr;
    ValuePattern constraint_expr;
  };
  struct SpecialAssign {
    Loc loc;
    Access access = Access::Public;
    bool is_move = false;
    bool is_constexpr = false;
    bool is_noexcept = false;
    bool is_defaulted = false;
    bool is_deleted = false;
    string deletion_message;
    ValuePattern noexcept_expr;
    ValuePattern constraint_expr;
  };
  struct SpecialDtor {
    Loc loc;
    Access access = Access::Public;
    bool is_constexpr = false;
    bool is_noexcept = false;
    bool is_defaulted = false;
    bool is_deleted = false;
    string deletion_message;
    ValuePattern noexcept_expr;
    ValuePattern constraint_expr;
    ValuePattern body;
  };
  struct Ctor {
    Loc loc;
    vector<DependentParameter> params;
    vector<DependentCtorInit> inits;
    ValuePattern body;
    Access access = Access::Public;
    bool is_explicit = false;
    bool is_constexpr = false;
    bool is_consteval = false;
    bool is_noexcept = false;
    bool is_defaulted = false;
    bool is_deleted = false;
    string deletion_message;
    bool is_copy = false;
    bool is_move = false;
    ValuePattern explicit_expr;
    ValuePattern noexcept_expr;
    ValuePattern constraint_expr;
  };
  struct Method {
    string name;
    Loc loc;
    DependentType result;
    vector<DependentParameter> params;
    ValuePattern return_expr;
    Access access = Access::Public;
    bool is_static = false;
    bool is_const = false;
    bool is_constexpr = false;
    bool is_consteval = false;
    bool is_noexcept = false;
    bool is_conversion = false;
    bool is_explicit = false;
    bool is_deleted = false;
    string deletion_message;
    K ref_qualifier = K::Void;
    ValuePattern explicit_expr;
    ValuePattern noexcept_expr;
    ValuePattern constraint_expr;
  };
  struct MemberTemplate {
    string name;
    Loc loc;
    vector<TemplateParam> template_params;
    DependentType result;
    vector<DependentParameter> params;
    ValuePattern return_expr;
    ValuePattern constraint_expr;
    Access access = Access::Public;
    bool is_static = false;
    bool is_const = false;
    bool is_constexpr = false;
    bool is_consteval = false;
    bool is_noexcept = false;
    K ref_qualifier = K::Void;
    ValuePattern noexcept_expr;
  };
  struct Field {
    string name;
    Loc loc;
    bool mutable_field;
    DependentType type;
    Loc init_loc;
    ValuePattern default_value;
    Access access = Access::Public;
    bool no_unique_address = false;
    ValuePattern bit_width;
    ValuePattern alignment_expr;
    uint8_t packing = 0;
  };
  Loc loc;
  uint8_t packing = 0, end_packing = 0;
  bool is_class = false, is_union = false, is_final = false;
  vector<Base> bases;
  vector<NestedEnum> nested_enums;
  vector<NestedClass> nested_classes;
  vector<Alias> aliases;
  vector<StaticConst> statics;
  vector<StaticAssert> static_asserts;
  vector<EnumImport> using_enums;
  vector<MemberUsing> member_usings;
  vector<DefaultedEq> defaulted_eqs;
  vector<SpecialAssign> assigns;
  vector<SpecialDtor> dtors;
  vector<Ctor> ctors;
  vector<Method> methods;
  vector<MemberTemplate> member_templates;
  vector<Field> fields;

  static std::shared_ptr<const DependentClass>
  parse(Context &ctx, const Template &def,
        std::span<const Token> override_body = {}, unsigned nest_depth = 0,
        const Lookup *outer = nullptr);
};

struct DependentVariable {
  Loc loc;
  DependentType type;
  ValuePattern value;
  bool is_inline = false;

  static std::shared_ptr<const DependentVariable> parse(Context &ctx,
                                                        const Template &def);
};

struct DependentFunction {
  Loc loc;
  // In a member template, body parameter indices cover the outer and
  // inner heads. Keep their combined definition alive for deferred uses.
  std::shared_ptr<const Template> member_context;
  DependentType result;
  vector<DependentParameter> params;
  ValuePattern return_expr;
  ValuePattern trailing_constraint;
  bool is_static = false;
  bool is_const = false;
  K ref_qualifier = K::Void;
  bool is_constexpr = false;
  bool is_consteval = false;
  bool is_inline = false;
  bool is_noexcept = false;
  bool is_deleted = false;
  string deletion_message;
  ValuePattern noexcept_expr;

  static std::shared_ptr<const DependentFunction> parse(Context &ctx,
                                                        const Template &def);
  Tokens canonical_signature(const Template &def) const;
};

// Bind names once for the whole body. Block declarations extend the
// positional parameter list without losing the surrounding pack or object.
struct ValueScope {
  std::span<const string> fields, method_params, methods;
  bool allow_this_fields = false;
  bool allow_this = false;
  std::span<const size_t> method_packs;
  unsigned lambda_depth = 0;
  bool allow_lambda = false;
  bool in_function = false;
  bool lambda_this = false;
  std::span<const string> captures;
  PackExpansion *expansion = nullptr;
  unsigned type_depth = 0;
  // Only aliases declared before this use can contribute to a signature.
  std::span<const DependentClass::Alias> aliases;
  const DependentType *type_alias(const Template &def, string_view name) const;
  // Lookup in a class template sees the class head even inside the
  // combined (class and member) parameter list of a member template.
  string_view injected_name;
  const Template *class_head = nullptr;
  std::span<const string> static_members;
  const DependentClass::Lookup *class_lookup = nullptr;
  // A block alias hides an unqualified member alias, but never changes
  // lookup through an explicit class qualifier.
  std::span<const DependentClass::Alias> block_aliases;
  const DependentType *member_alias(string_view name) const;
  size_t class_name_length(const Template &def,
                           std::span<const Token> tokens) const;
  size_t injected_id(const Template &def, std::span<const Token> tokens) const;
  size_t current_qualifier(const Template &def,
                           std::span<const Token> tokens) const;
};
enum class ValueForm { Expression, Assignment, CopyInit, DirectInit };
struct BodyContext {
  ValueScope names;
  string_view class_name;
  bool returns_self = false;
  bool allow_void = false;
  bool allow_deduced = false;
};

// [temp.arg.nontype] Positional integral expressions can be formed without
// repeating name lookup. The ordinary operators and constant evaluator
// still determine their types, value and validity at substitution time.
struct DependentValue {
  // A class or alias application can occur in several expression contexts.
  // Keep the module representation opaque to the expression reader.
  struct TypeUse;
  using TypePattern = std::shared_ptr<const TypeUse>;
  static TypePattern bind_type(Context &ctx, string_view prefix,
                               DependentType type, bool template_name,
                               const Template *class_head);
  static const DependentType &pattern_type(const TypePattern &use);
  static Json type_image(const TypePattern &use);
  Loc loc;
  std::optional<size_t> parameter;
  std::optional<size_t> method_param;
  std::optional<size_t> type_query_param;
  TypePattern type_query;
  std::optional<size_t> pack_size_param;
  std::optional<size_t> pack_size_method_param;
  std::optional<size_t> pack_index_param;
  bool pack_index_is_method = false;
  std::optional<K> cast_kind;
  std::optional<size_t> cast_param;
  // A parenthesized single argument follows [expr.cast], including
  // reinterpretation. A named static_cast never takes that fallback.
  bool functional_cast = false;
  uint64_t literal = 0;
  K literal_kind = K::Int;
  // The element type and the full sequence of code units (including
  // the terminator) survive separately from the producer's symbol.
  std::shared_ptr<const string> string_bytes;
  // A multicharacter literal can have type int and value zero without
  // being an integer literal null pointer constant.
  bool is_character = false;
  Ty enum_type = nullptr;
  string enum_name;
  string field_name;
  string object_name;
  string callee_name;
  // One-based index for a non-dependent call resolved by the provider.
  // callee_template_args selects the template domain, even for f<>().
  size_t callee_index = 0;
  bool is_member_call = false;
  enum class CallLookup { Qualified, Unqualified, AdlOnly };
  CallLookup call_lookup = CallLookup::Qualified;
  // Multiple nominated namespaces can contribute to the same call.
  // In that case callee_name preserves the written qualification.
  vector<string> callee_paths;
  vector<ValuePattern> call_args;
  // Template arguments, requirements and lambda signatures share
  // restricted type-ids, with positional references into a template head.
  struct LocalType {
    std::optional<size_t> type_param;
    std::optional<K> scalar_type;
    vector<string> member_path;
    bool is_const = false;
    K ref_or_ptr = K::Void;
    static std::optional<LocalType> parse(const Template &def,
                                          std::span<const Token> tokens,
                                          PackExpansion *expansion = nullptr);
    Json json() const;
    DependentType pattern(Context &ctx, const Loc &loc) const;
  };
  // Bind an expression template-id to its provider's declaration.
  // A concept parameter is relative to the enclosing head instead.
  struct ValueTemplateRef {
    string name;
    std::optional<size_t> parameter;
    TemplateKind kind = TemplateKind::Concept;
    bool empty() const { return name.empty() && !parameter; }
  };
  struct TemplateOperand {
    std::optional<LocalType> type;
    ValuePattern expression;
    bool is_decltype = false;
    ValueTemplateRef concept_ref;
    // Each ellipsis owns the unexpanded packs used by this argument.
    PackExpansion expansion;
    TypePattern pattern;
    Json json() const;
  };
  // An explicit empty list still excludes non-template overloads.
  std::optional<vector<TemplateOperand>> callee_template_args;
  ValueTemplateRef value_template;
  vector<TemplateOperand> value_arguments;
  struct LocalParameter {
    string name;
    Loc loc;
    LocalType type;
    TypePattern type_pattern;
  };
  struct Lambda {
    struct Capture {
      string name;
      Loc loc;
      bool by_ref = false;
      bool initialized = false;
    };
    // Type slots from enclosing blocks precede the lambda's own template
    // parameters. They do not occupy closure storage.
    size_t enclosing_types = 0;
    vector<Capture> captures;
    vector<string> template_parameters;
    vector<LocalParameter> parameters;
    std::optional<LocalType> result;
    DeducedType deduced_result = DeducedType::Auto;
    bool capture_default = false;
    bool captures_this = false, copy_this = false;
    bool is_mutable = false, is_static = false;
    bool is_consteval = false, is_noexcept = false;
  };
  std::shared_ptr<const Lambda> lambda;
  struct Requirement {
    enum class Kind { Simple, Type, Compound, Nested };
    Kind kind = Kind::Simple;
    Loc loc;
    ValuePattern expr;
    LocalType type;
    TypePattern type_pattern;
    bool is_noexcept = false;
    ValueTemplateRef return_concept;
    vector<TemplateOperand> return_concept_args;
  };
  vector<LocalParameter> req_params;
  vector<Requirement> requirements;
  bool is_init = false;
  bool direct_init = false;
  bool let_self = false;
  bool let_const = false;
  bool parenthesized = false;
  K let_decl = K::Void;
  vector<string> bind_names;
  struct InitClause {
    ValuePattern value;
    string designator;
    Loc loc;
  };
  vector<InitClause> elements;
  bool designated() const {
    return !elements.empty() && !elements.front().designator.empty();
  }
  std::shared_ptr<const PackExpansion> expansion;
  static bool fold_operator(string_view op);
  string fold_op;
  bool fold_right = false;
  string op;
  ValuePattern left, right, third;
  bool qualified_destroy = false;
  bool is_destruction() const { return op == ".~" || op == "->~"; }
  const DependentValue *evaluated_parameter() const;

  Json json(bool field_initializer = false) const;
  Json member_initializer() const;
  static string_view integral_name(K kind);
  static std::optional<K> integral_kind(string_view name);
  static string_view scalar_name(K kind);
  static std::optional<K> scalar_kind(string_view name);
  static std::optional<K> parse_scalar_type(std::span<const Token> tokens);
  static bool real_kind(K kind);
  static bool signed_kind(K kind);
  static bool operation(string_view op, bool unary);
  static bool assign_op(string_view op);
  static bool update_op(string_view op);
  static bool supported(const TemplateParam &param);
  static Variable *lookup_enumerator(Context &ctx, const Template &def,
                                     const string &spelling, const Loc &loc);
  static Ty lookup_enum_type(Context &ctx, const Template &def,
                             std::span<const Token> tokens, const Loc &loc);
  static Variable *lookup_object(Context &ctx, const Template &def,
                                 string_view mod_prefix, const string &spelling,
                                 const Loc &loc, string &resolved_rel);
  bool bind_call(Context &ctx, const Template &def, string_view mod_prefix,
                 const string &spelling);
  static bool resolve_value_name(Parser &parser, const string &spelling,
                                 const Loc &loc, string &name);
  static std::span<const TemplateParam>
  lookup_value_template(Context &ctx, const Template &def,
                        string_view mod_prefix, const string &spelling,
                        ValueTemplateRef &resolved, size_t arity,
                        PackExpansion *expansion, bool allow_variable = false);
  static Expr parse_literal(Context &ctx, const Token &token);
  static ValuePattern parse(Context &ctx, const Template &def,
                            std::span<const Token> tokens,
                            ValueForm form = ValueForm::Expression,
                            ValueScope names = {});
  static ValuePattern parse_return_body(Context &ctx, const Template &def,
                                        std::span<const Token> body_tokens,
                                        const BodyContext &body);
  Result<Expr>
  substitute(Context &ctx, const Template &def, const Scope &scope,
             const vector<TemplateArgument> *bindings = nullptr) const;
  Result<Expr> substitute(const ValueSubstitution &env) const;
  static ValuePattern parse_lambda(Context &ctx, const Template &def,
                                   std::span<const Token> &input,
                                   ValueScope outer, const Loc &loc);
  Expr instantiate_lambda(const ValueSubstitution &env) const;
  Tokens canonical_tokens(const Template &def) const;
};

// Keep every pack in its own declaration slot. An empty expansion still
// has an identity for sizeof..., folds and pack indexing.
struct FunctionBindings {
  struct Expansion {
    size_t slot;
    vector<Expr> elements;
  };
  vector<TemplateArgument> parameters;
  vector<Expansion> packs;
  FunctionBindings(Context &ctx, const Function &f, const Template &def,
                   const Scope &scope);
  const vector<Expr> *expansion(size_t slot) const;
};

// Substitute the leaves of a braced list without choosing the destination
// subobjects. Only the initializing context knows the target type and whether
// this is direct- or copy-list-initialization.
struct ValueSubstitution {
  Context &ctx;
  const Template &definition;
  const Scope &scope;
  Variable *self = nullptr;
  Record *owner = nullptr;
  const vector<TemplateArgument> *parameters = nullptr;
  const FunctionBindings *arguments = nullptr;
  const vector<TemplateArgument> *bindings = nullptr;
  bool unevaluated = false;
  Function *enclosing_function = nullptr;
  string_view specialization;
  std::span<const Ty> block_types;

  Expr expression(const DependentValue &node) const;
  Result<void> for_each_element(
      const PackExpansion &packs, const Loc &where,
      const std::function<Result<void>(const ValueSubstitution &)> &emit) const;
  Result<void> expand(const DependentValue &node, Args &out) const;
  Result<void> expand(const DependentValue::TemplateOperand &arg,
                      const Loc &where, const Parser &access,
                      vector<TemplateArgument> &out) const;
  Expr initializer(const DependentValue &node) const;
  DelayedBody defer(ValuePattern value, int depth) const;
};

using DependentArgument = std::variant<DependentType, ValuePattern>;

struct DependentPartial {
  vector<DependentArgument> arguments;
};

// Retain the entity selected by definition-time lookup even if deduction
// only sees the type to which an alias expands.
struct DependentApplication {
  const Template *pattern;
  Loc loc;
  // Only the explicit arguments belong to the enclosing template. Refer to
  // each omitted argument through its parameter, preserving a shared graph.
  vector<DependentArgument> arguments;
  // Each ellipsis owns the packs in its own argument pattern. Omitted
  // defaults do not contribute expansion slots.
  vector<PackExpansion> expansions;
  unsigned template_site = 0;
  size_t arity() const;
  const DependentType &type_argument(size_t index) const;
  ValuePattern value_argument(size_t index) const;
  static std::optional<DependentApplication>
  bind(Context &ctx, const Template &def, const Template &alias, Loc loc,
       const vector<Tokens> &args, unsigned depth = 0,
       PackExpansion *expansion = nullptr, const ValueScope *names = nullptr);
  Result<Ty> substitute(Context &ctx, const Template &def, const Scope &scope,
                        Json *trace = nullptr,
                        const Parser *access = nullptr) const;
};
} // namespace cf::front
