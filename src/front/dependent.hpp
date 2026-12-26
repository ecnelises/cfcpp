#pragma once
#include "front/ast.hpp"
#include <variant>

namespace cf::front {
struct DependentApplication;
enum class DeducedReturn { None, Auto, DecltypeAuto };
// A type-id starts with a fixed type, a positional parameter or a bound
// template-id. Each declarator operator retains its own source site.
struct DependentType {
  struct Cv {
    bool constant = false, vol = false;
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
  vector<std::variant<DependentType, ValuePattern>> ttp_args;
  std::shared_ptr<const DependentApplication> nested;
  bool self_type = false;
  vector<string> member_path;
  Cv cv;
  vector<Layer> layers;
  static std::optional<DependentType> parse(Context &ctx, const Template &def,
                                            std::span<const Token> tokens,
                                            unsigned depth = 0,
                                            string_view self_name = {},
                                            bool allow_pack = false);
  Result<Ty> substitute(Context &ctx, const Template &def, const Scope &scope,
                        Ty self = nullptr) const;
  std::optional<DependentType> projection(Context &ctx, const Template &def,
                                          size_t arity) const;
  bool equivalent(Context &ctx, const DependentType &other) const;
  Tokens canonical_tokens(const Template &def) const;
};

// A simple aggregate definition owns the bound type of each field.
// Template arguments remain positional until a particular specialization
// needs a complete layout.
struct DependentClass {
  struct Base {
    DependentType type;
    Loc loc;
    Access access = Access::Public;
    bool is_virtual = false;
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
    bool deduced_type = false;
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
  struct MethodParam {
    string name;
    Loc loc;
    DependentType type;
    ValuePattern default_value;
    bool is_object_param = false;
    bool is_pack = false;
  };
  struct CtorInit {
    string target;
    std::optional<size_t> base_index;
    Loc loc;
    vector<ValuePattern> args;
    bool value_init = false;
    bool delegating = false;
  };
  struct Ctor {
    Loc loc;
    vector<MethodParam> params;
    vector<CtorInit> inits;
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
    vector<MethodParam> params;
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
    DeducedReturn deduced_result = DeducedReturn::None;
    ValuePattern explicit_expr;
    ValuePattern noexcept_expr;
    ValuePattern constraint_expr;
  };
  struct MemberTemplate {
    string name;
    Loc loc;
    vector<TemplateParam> template_params;
    DependentType result;
    DeducedReturn deduced_result = DeducedReturn::None;
    vector<MethodParam> params;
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
    bool value_init = false;
    bool brace_init = false;
    Loc init_loc;
    ValuePattern default_value;
    Access access = Access::Public;
    bool no_unique_address = false;
    ValuePattern bit_width;
    ValuePattern alignment_expr;
    bool has_initializer() const { return value_init || default_value; }
  };
  Loc loc;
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
        std::span<const Token> override_body = {}, unsigned nest_depth = 0);
};

struct DependentVariable {
  Loc loc;
  DependentType type;
  ValuePattern value;
  bool is_inline = false;
  bool deduced_type = false;

  static std::shared_ptr<const DependentVariable> parse(Context &ctx,
                                                        const Template &def);
};

struct DependentFunction {
  Loc loc;
  vector<TemplateParam> outer_params;
  DependentType result;
  DeducedReturn deduced_result = DeducedReturn::None;
  vector<DependentClass::MethodParam> params;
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

// [temp.arg.nontype] Positional integral expressions can be formed without
// repeating name lookup. The ordinary operators and constant evaluator
// still determine their types, value and validity at substitution time.
struct DependentValue {
  Loc loc;
  std::optional<size_t> parameter;
  std::optional<size_t> method_param;
  std::optional<size_t> type_query_param;
  std::optional<size_t> pack_size_param;
  std::optional<size_t> pack_size_method_param;
  std::optional<size_t> pack_index_param;
  bool pack_index_is_method = false;
  std::optional<K> cast_kind;
  std::optional<size_t> cast_param;
  uint64_t literal = 0;
  K literal_kind = K::Int;
  Ty enum_type = nullptr;
  string enum_name;
  string field_name;
  string object_name;
  string callee_name;
  bool is_member_call = false;
  vector<ValuePattern> call_args;
  struct ConceptArg {
    std::optional<size_t> type_param;
    std::optional<K> scalar_type;
    ValuePattern value;
    ValuePattern decltype_expr;
  };
  vector<ConceptArg> callee_template_args;
  string concept_name;
  vector<ConceptArg> concept_args;
  struct ReqType {
    std::optional<size_t> type_param;
    std::optional<K> scalar_type;
    vector<string> member_path;
    bool is_const = false;
    K ref_or_ptr = K::Void;
  };
  struct RequiresParam {
    string name;
    Loc loc;
    ReqType type;
  };
  struct Requirement {
    enum class Kind { Simple, Type, Compound, Nested };
    Kind kind = Kind::Simple;
    Loc loc;
    ValuePattern expr;
    ReqType type;
    bool is_noexcept = false;
    string return_concept;
    vector<ConceptArg> return_concept_args;
  };
  vector<RequiresParam> req_params;
  vector<Requirement> requirements;
  bool is_init = false;
  bool let_self = false;
  bool let_const = false;
  bool parenthesized = false;
  K let_decl = K::Void;
  vector<string> bind_names;
  vector<ValuePattern> elements;
  std::optional<size_t> fold_pack;
  bool fold_is_method_pack = false;
  string fold_op;
  bool fold_right = false;
  string op;
  ValuePattern left, right, third;

  Json json() const;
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
  static Function *lookup_function(Context &ctx, const Template &def,
                                   string_view mod_prefix,
                                   const string &spelling, size_t arity,
                                   string &resolved_rel);
  static bool lookup_callable(Context &ctx, const Template &def,
                              string_view mod_prefix, const string &spelling,
                              string &resolved_rel, bool require_template);
  static const Template *lookup_concept(Context &ctx, const Template &def,
                                        string_view mod_prefix,
                                        const string &spelling, size_t arity,
                                        string &resolved_rel);
  static Expr parse_float(Context &ctx, const Token &token);
  static ValuePattern
  parse(Context &ctx, const Template &def, std::span<const Token> tokens,
        std::span<const string> fields = {}, bool allow_init = false,
        std::span<const string> method_params = {},
        bool allow_this_fields = false, bool allow_assign = false,
        std::span<const string> methods = {}, bool allow_this = false,
        std::optional<size_t> method_pack = std::nullopt);
  static ValuePattern parse_return_body(
      Context &ctx, const Template &def, std::span<const Token> body_tokens,
      std::span<const string> fields = {},
      std::span<const string> method_params = {}, string_view self_name = {},
      bool allow_this_fields = false, bool allow_void = false,
      std::span<const string> methods = {}, bool allow_this = false,
      string_view class_name = {}, bool allow_deduced = false,
      std::optional<size_t> method_pack = std::nullopt);
  Result<Expr>
  substitute(Context &ctx, const Template &def, const Scope &scope,
             const vector<TemplateArgument> *bindings = nullptr,
             Variable *self = nullptr, Record *owner = nullptr,
             const vector<TemplateArgument> *method_bindings = nullptr,
             const vector<Expr> *method_pack_bindings = nullptr) const;
  Tokens canonical_tokens(const Template &def) const;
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
  unsigned template_site = 0;
  size_t arity() const;
  const DependentType &type_argument(size_t index) const;
  ValuePattern value_argument(size_t index) const;
  static std::optional<DependentApplication>
  bind(Context &ctx, const Template &def, const Template &alias, Loc loc,
       const vector<Tokens> &args, unsigned depth = 0);
  Result<Ty> substitute(Context &ctx, const Template &def, const Scope &scope,
                        Json *trace = nullptr) const;
};
} // namespace cf::front
