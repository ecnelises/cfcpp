#pragma once
#include "front/dependent.hpp"
#include <map>

namespace cf::front {
struct ModuleScope;
struct ModuleUnit;
class Parser;

// The original semantic image spells unqualified placeholders as a
// string. Decorated placeholders need the same declarator as other types.
template <class Pattern>
bool describe_deduced_result(Json &row, const Pattern &type) {
  if (type.plain_auto())
    row["deduced_result"] = "auto";
  else if (type.placeholder == DeducedType::DecltypeAuto)
    row["deduced_result"] = "decltype(auto)";
  else
    return false;
  return true;
}

// Owned declarations at a module boundary. Names are relative to the
// owning module. Types contain neither source tokens nor addresses in the
// producing Context. An importer interns them in its own TypeSystem.
struct ModuleDeclarations {
  static constexpr size_t max_layers = 512;
  // A slot holds a pointer or reference to a named object (or function),
  // possibly to an element or subobject of it. All offsets are byte offsets.
  struct Address {
    int slot;
    string target;
    int offset, first, last;
    bool is_string = false;
    string string_bytes;
    int string_align = 1;
    bool is_function = false;
    string erased_type;
  };
  struct Type {
    struct Layer {
      K kind;
      bool constant, vol;
      int count = 0;
      string member_owner;
      bool unaligned = false;
    };
    struct Argument {
      std::shared_ptr<const Type> type;
      string value_type;
      bool enum_value_type = false;
      uint64_t bits = 0;
      bool ptr_arg = false;
      bool ref_arg = false;
      bool fn_arg = false;
      string target_object;
      int target_offset = 0;
      bool object_arg = false;
      string object_bytes;
      vector<Address> object_addresses;
      struct ActiveVariant {
        int offset = 0;
        string type;
        int index = 0;
      };
      vector<ActiveVariant> object_active;
      // A scalar argument already records its concrete type. A deduced
      // address or object also needs its complete type in the importer.
      std::shared_ptr<const Type> deduced_type;
    };
    string base;
    bool constant = false, vol = false;
    vector<Layer> layers;
    bool record = false;
    bool is_enum = false;
    bool specialization = false;
    bool complete = false;
    bool is_function = false;
    bool fn_variadic = false;
    bool fn_vector_call = false;
    bool fn_noexcept = false;
    bool fn_const = false;
    bool fn_volatile = false;
    K fn_ref = K::Void;
    std::shared_ptr<const Type> fn_result;
    vector<Type> fn_params;
    vector<Argument> arguments;
    bool unaligned = false;
    static vector<Argument>
    capture_arguments(const Context &ctx, const ModuleScope &scope,
                      const Template &primary,
                      const vector<TemplateArgument> &args, const Loc &loc,
                      unsigned depth = 0);
    static vector<TemplateArgument>
    intern_arguments(Context &ctx, const ModuleScope &scope,
                     const Template &primary, const vector<Argument> &arguments,
                     const Loc &loc, unsigned depth = 0);
    static Type capture(const Context &ctx, const ModuleScope &scope, Ty type,
                        const Loc &loc, unsigned depth = 0);
    Ty intern(Context &ctx, const ModuleScope &scope, const Loc &loc,
              unsigned depth = 0) const;
  };
  struct Object {
    static constexpr size_t max_bytes = 65536;
    using Address = ModuleDeclarations::Address;
    Loc location;
    Type type;
    int alignment;
    bool exported, defined, constant, inline_storage, thread_storage;
    // Bytes of a value usable in constant expressions. All other
    // initializers belong to the provider object file.
    string value;
    vector<Address> addresses;
    bool c_link = false;
    bool dll_import = false;
    static string representation(const Variable &v);
    static uint64_t scalar_bits(string_view value);
    static bool valid_value(Ty type, string_view bytes, size_t depth = 0);
    static bool valid_union_value(Ty type, string_view bytes,
                                  const vector<ir::UnionState> &active,
                                  int base_offset = 0, size_t depth = 0);
    static vector<Address> capture_fixups(const Context &ctx,
                                          const ModuleScope &scope, Ty type,
                                          const ir::Data &image,
                                          const Loc &loc);
    static void restore_fixups(Context &ctx, const ModuleScope &scope, Ty type,
                               const vector<Address> &addresses,
                               ir::Data &image, const Loc &loc);
  };
  struct Parameter {
    string name;
    Loc location;
    Type type;
    bool has_default = false;
    string default_bytes;
    ValuePattern default_expr;
    bool is_object_param = false;
  };
  // A later unit can add defaults or a strong definition without
  // introducing a second function. Only newly supplied defaults travel
  // in this row. The original declaration remains in its partition.
  struct FunctionUpdate {
    string name;
    Loc declaration, location;
    vector<Parameter> parameters;
    size_t inherited_defaults = 0;
    bool definition = false, publish = false;
  };
  struct Signature {
    string name;
    Loc location;
    Type result;
    vector<Parameter> parameters;
    bool exported, defined, variadic, no_throw, explicit_noexcept, no_return;
    bool vector_call = false;
    bool c_link = false;
    bool is_deleted = false;
    string deletion_message;
    bool is_defaulted = false;
    bool is_constexpr = false;
    bool is_consteval = false;
    bool is_inline = false;
    ValuePattern return_expr;
    vector<string> hidden_in;
    string ordering;
    bool dll_import = false;
    unsigned order = 0;
  };
  struct Field {
    string name;
    Loc location;
    Type type;
    int alignment, width;
    bool mutable_field, no_unique_address;
    bool has_initializer = false;
    string initializer;
    ValuePattern expression;
    Access access = Access::Public;
    bool is_anonymous_union = false;
    string union_name;
    vector<Field> union_fields;
    uint8_t packing = 0;
    bool explicitly_aligned = false;
  };
  struct Base {
    Type type;
    Loc location;
    Access access = Access::Public;
    bool is_virtual = false;
  };
  struct MemberInit {
    string target;
    bool is_base = false;
    ValuePattern expression;
  };
  struct Method {
    string name;
    Loc location;
    Type result;
    vector<Parameter> parameters;
    bool is_ctor = false;
    bool is_dtor = false;
    bool is_static = false;
    bool is_const = false;
    bool is_volatile = false;
    bool is_constexpr = false;
    bool is_consteval = false;
    bool is_inline = false;
    bool is_defaulted = false;
    bool is_explicit = false;
    bool is_virtual = false;
    bool is_override = false;
    bool is_final = false;
    bool is_pure = false;
    bool is_deleted = false;
    string deletion_message;
    bool is_conversion = false;
    bool variadic = false;
    bool vector_call = false;
    bool no_throw = false;
    bool explicit_noexcept = false;
    bool no_return = false;
    K ref_qualifier = K::Void;
    vector<MemberInit> initializers;
    ValuePattern return_expr;
    Access access = Access::Public;
    string ordering;
    bool dll_import = false;
    bool provided_definition = false;
  };
  struct Aggregate {
    struct NestedAlias {
      string name;
      Loc location;
      Type target;
      Access access = Access::Public;
      bool from_using = false;
    };
    struct StaticField {
      string name;
      Loc location;
      Type type;
      Access access = Access::Public;
      int alignment = -1;
      bool defined = false;
      bool constant = false;
      bool inline_storage = false;
      bool thread_storage = false;
      string value;
      vector<Object::Address> addresses;
      bool dll_import = false;
    };
    struct FriendFunction {
      string name;
      vector<Type> parameters;
      bool variadic = false;
      bool vector_call = false;
    };
    struct MemberUsing {
      string name;
      string declaring;
      Access access = Access::Public;
    };
    struct ClassUsingEnum {
      string enum_name;
      Loc location;
      Access access = Access::Public;
    };
    Loc location;
    int alignment;
    bool exported, complete, is_class, is_union, is_final;
    uint8_t packing = 0, end_packing = 0;
    vector<Base> bases;
    vector<Field> fields;
    vector<Method> methods;
    vector<NestedAlias> nested_aliases;
    vector<StaticField> static_fields;
    vector<string> friend_classes;
    vector<FriendFunction> friend_functions;
    vector<MemberUsing> member_usings;
    vector<ClassUsingEnum> using_enums;
    vector<string> inherited_bases;
    string enclosing_record;
    Access access = Access::Public;
    string uuid;
    bool intrin_type = false;
    bool novtable = false;
    static Aggregate capture(Context &ctx, const ModuleScope &scope,
                             const Record &r, bool allow_primary = false);
  };
  // A template name is a binding, distinct from its specialization.
  // Retain the kind until both the source and target heads are available.
  struct TemplateReference {
    Loc location;
    TemplateKind kind;
    string name;
    std::optional<size_t> parameter;
    static TemplateReference capture(const Context &ctx,
                                     const ModuleScope &scope,
                                     const DependentType &ref,
                                     TemplateKind kind);
    DependentType intern(Context &ctx, const ModuleScope &scope) const;
  };
  // Only the explicitly supplied arguments are owned by an application.
  // Defaults are shared through the referenced declaration.
  struct Pattern {
    Loc location;
    DependentType::Cv cv;
    vector<DependentType::Layer> layers;
    std::optional<size_t> parameter;
    ValuePattern pack_index;
    ValuePattern decltype_expr;
    std::optional<size_t> ttp_param;
    vector<PackExpansion> argument_expansions;
    std::optional<Type> fixed;
    string application;
    bool class_application = false;
    bool self_type = false;
    vector<string> member_path;
    vector<Pattern> arguments;
    DeducedType placeholder = DeducedType::None;
    bool deduced() const { return placeholder != DeducedType::None; }
    bool plain_auto() const {
      return placeholder == DeducedType::Auto && cv == DependentType::Cv{} &&
             layers.empty();
    }
    // These alternatives only occur as template-id arguments.
    ValuePattern value;
    std::optional<TemplateReference> template_argument;
    static Pattern capture(const Context &ctx, const ModuleScope &scope,
                           const DependentType &type, unsigned depth = 0);
    DependentType intern(Context &ctx, const ModuleScope &scope) const;
  };
  struct TemplateParameter {
    string name;
    // Constant parameters carry a scalar or enum name, a fixed type
    // description or a type pattern rooted in an earlier parameter.
    string value_type;
    bool enum_value_type = false;
    bool is_pack = false;
    std::optional<TemplateKind> template_kind;
    bool outer_default = false;
    bool outer_constraint = false;
    ValuePattern head_constraint;
    vector<TemplateParameter> template_params;
    std::optional<Type> value_type_desc;
    std::optional<Pattern> value_pattern;
    bool outer_type = false;
    bool is_type() const {
      return !template_kind && value_type.empty() && !value_type_desc &&
             !value_pattern;
    }
    std::optional<TemplateReference> default_template;
    std::optional<Pattern> fallback;
    ValuePattern default_value;
    bool has_default() const {
      return default_template || fallback || default_value;
    }

    static vector<TemplateParameter>
    capture_all(const Context &ctx, const ModuleScope &scope,
                std::span<const TemplateParam> params, const Loc &loc,
                bool function);
    static vector<TemplateParam>
    intern_all(Context &ctx, const ModuleScope &scope,
               std::span<const TemplateParameter> params, const Loc &loc,
               bool function, std::span<const TemplateParam> outer = {});
  };
  struct ClassTemplate {
    struct TemplateBase {
      Pattern type;
      Loc location;
      Access access = Access::Public;
      bool is_virtual = false;
    };
    struct TemplateNestedClass {
      string name;
      Loc location;
      Loc record_loc;
      Access access = Access::Public;
      std::shared_ptr<ClassTemplate> body;
    };
    struct TemplateAlias {
      string name;
      Loc location;
      Pattern type;
      Access access = Access::Public;
      size_t statics_before = 0;
    };
    struct TemplateNestedEnum {
      struct Enumerator {
        string name;
        Loc location;
        ValuePattern value;
      };
      string name;
      Loc location;
      bool scoped = false;
      bool fixed_base = false;
      string underlying;
      Access access = Access::Public;
      vector<Enumerator> enumerators;
    };
    struct TemplateStatic {
      string name;
      Loc location;
      Pattern type;
      ValuePattern value;
      Access access = Access::Public;
      bool shared_auto = false;
    };
    struct TemplateStaticAssert {
      Loc location;
      ValuePattern condition;
      string message;
    };
    struct TemplateMemberUsing {
      Pattern base;
      string name;
      Loc location;
      Access access = Access::Public;
      MemberUsingKind kind = MemberUsingKind::Name;
    };
    struct TemplateDefaultedEq {
      Loc location;
      Access access = Access::Public;
      bool is_friend = false;
      bool by_value = false;
      bool is_noexcept = false;
      bool is_spaceship = false;
      string ordering;
      ValuePattern noexcept_expr;
      ValuePattern constraint_expr;
    };
    struct TemplateSpecialAssign {
      Loc location;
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
    struct TemplateSpecialDtor {
      Loc location;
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
    struct TemplateMethodParam {
      string name;
      Loc location;
      Pattern type;
      ValuePattern default_value;
      bool is_object_param = false;
      PackExpansion expansion;
    };
    struct TemplateCtorInit {
      string target;
      std::optional<size_t> base_index;
      Loc location;
      vector<ValuePattern> args;
      bool value_init = false;
      bool delegating = false;
    };
    struct TemplateCtor {
      Loc location;
      vector<TemplateMethodParam> params;
      vector<TemplateCtorInit> inits;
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
    struct TemplateMethod {
      string name;
      Loc location;
      Pattern result;
      vector<TemplateMethodParam> params;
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
    struct TemplateMemberTemplate {
      string name;
      Loc location;
      vector<TemplateParameter> template_params;
      Pattern result;
      vector<TemplateMethodParam> params;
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
    struct Member {
      string name;
      Loc location;
      bool mutable_field;
      Pattern type;
      Loc init_location;
      ValuePattern default_value;
      Access access = Access::Public;
      bool no_unique_address = false;
      ValuePattern bit_width;
      ValuePattern alignment_expr;
      uint8_t packing = 0;
    };
    bool is_class, is_union, is_final;
    uint8_t packing = 0, end_packing = 0;
    vector<TemplateBase> bases;
    vector<TemplateNestedEnum> nested_enums;
    vector<TemplateNestedClass> nested_classes;
    vector<TemplateAlias> aliases;
    vector<TemplateStatic> statics;
    vector<TemplateStaticAssert> static_asserts;
    vector<Aggregate::ClassUsingEnum> using_enums;
    vector<TemplateMemberUsing> member_usings;
    vector<TemplateDefaultedEq> defaulted_eqs;
    vector<TemplateSpecialAssign> assigns;
    vector<TemplateSpecialDtor> dtors;
    vector<TemplateCtor> ctors;
    vector<TemplateMethod> methods;
    vector<TemplateMemberTemplate> member_templates;
    vector<Member> fields;
  };
  struct VariableTemplate {
    Pattern type;
    ValuePattern value;
    bool is_inline = false;
  };
  struct FunctionTemplate {
    Pattern result;
    vector<ClassTemplate::TemplateMethodParam> params;
    ValuePattern return_expr;
    ValuePattern trailing_constraint;
    bool is_constexpr = false;
    bool is_consteval = false;
    bool is_inline = false;
    bool is_noexcept = false;
    bool is_deleted = false;
    string deletion_message;
    ValuePattern noexcept_expr;
  };
  struct TypeTemplate {
    string name;
    Loc location, declaration;
    bool exported;
    bool is_concept = false;
    bool is_partial = false;
    bool forward = false;
    vector<Pattern> partial_arguments;
    std::optional<Pattern> target;
    std::optional<ClassTemplate> record;
    std::optional<VariableTemplate> variable;
    std::optional<FunctionTemplate> function;
    ValuePattern constraint;
    vector<TemplateParameter> parameters;
    unsigned order = 0, definition_order = 0;
  };
  struct Specialization {
    string primary;
    Loc location;
    vector<Type::Argument> arguments;
    Aggregate body;
  };
  struct VariableSpecialization {
    string primary;
    Loc location;
    vector<Type::Argument> arguments;
    Object value;
  };
  struct Alias {
    Loc location;
    Type target;
    bool exported;
  };
  struct Enum {
    struct Enumerator {
      string name;
      Loc location;
      uint64_t bits;
    };
    Loc location;
    string underlying;
    bool exported, defined, scoped, fixed_base;
    vector<Enumerator> enumerators;
    string enclosing_record;
    Access access = Access::Public;
    string uuid;
  };
  struct Import {
    string name;
    Loc location;
    bool reexport;
  };
  struct Space {
    Loc location;
    bool exported, imported;
    bool is_inline = false;
  };
  struct NamespaceAlias {
    Loc location;
    string target;
    bool exported = false;
  };
  struct UsingDeclaration {
    string name;
    string target;
    string kind;
    Loc location;
    bool exported = false;
    // Snapshot the selected overload and its point of introduction.
    // A later declaration in the target namespace is not introduced.
    unsigned entity = 0, order = 0;
    // For a partition target, entity is the one-based occurrence at this
    // source location. The producer's declaration epochs are unit-local.
    Loc partition_declaration;
  };
  struct UsingEnum {
    string space;
    string enum_name;
    Loc location;
    bool exported = false;
  };
  struct UsingDirective {
    string space;
    string target;
    Loc location;
  };

  Loc location;
  vector<Import> imports;
  std::map<string, Space> spaces;
  std::map<string, NamespaceAlias> namespace_aliases;
  std::map<string, Enum> enums;
  std::map<string, Aggregate> records;
  std::map<string, Alias> aliases;
  std::map<string, Object> objects;
  vector<Signature> functions;
  vector<FunctionUpdate> function_updates;
  vector<TypeTemplate> templates;
  // Names and overload positions relative to this unit. These
  // declarations are attached to the global module.
  vector<string> global_names;
  vector<unsigned> global_overloads;
  vector<Specialization> specializations;
  vector<VariableSpecialization> var_specializations;
  vector<UsingDeclaration> using_declarations;
  vector<UsingEnum> using_enums;
  vector<UsingDirective> using_directives;

  [[noreturn]] static void unsupported(const Loc &loc, string feature);
  static const Template *find_type_template(const Context &ctx,
                                            const ModuleScope &scope,
                                            const string &name);
  void capture_addresses(const Context &ctx, const ModuleScope &scope);
  void restore_addresses(Context &ctx, const ModuleScope &scope) const;
  void capture_objects(const Context &ctx, const ModuleScope &scope);
  void restore_objects(Context &ctx, ModuleScope &scope,
                       const vector<Record *> &spec_records) const;
  void restore_nested_aliases(Context &ctx, const ModuleScope &scope,
                              const vector<Record *> &spec_records = {}) const;
  void restore_friends(Context &ctx, const ModuleScope &scope,
                       const vector<Record *> &spec_records = {}) const;
  static bool
  matches_template_argument(const DependentValue::TemplateOperand &arg,
                            bool type, std::optional<TemplateKind> kind);
  void capture_templates(const Context &ctx, const ModuleScope &scope);
  void restore_templates(Context &ctx, ModuleScope &scope, unsigned base) const;
  void capture_specializations(Context &ctx, const ModuleScope &scope);
  vector<Record *> declare_specializations(Context &ctx,
                                           ModuleScope &scope) const;
  void capture_var_specializations(Context &ctx, const ModuleScope &scope);
  void restore_var_specializations(Context &ctx, ModuleScope &scope) const;
  void capture_enums(const Context &ctx, const ModuleScope &scope);
  void restore_enums(Context &ctx, ModuleScope &scope) const;
  void declare_records(Context &ctx, ModuleScope &scope) const;
  void define_records(Context &ctx, ModuleScope &scope,
                      const vector<Record *> &spec_records = {}) const;
  static ValuePattern capture_return_expr(const Context &ctx,
                                          const ModuleScope &scope,
                                          const Function &f,
                                          const Record *owner = nullptr,
                                          const FileSet *fields = nullptr);
  static Expr
  reconstruct_field_init(Context &ctx, Parser &parser, const ModuleScope &scope,
                         Ty target, const ValuePattern &pattern, Variable *self,
                         Record &owner, const Loc &loc, unsigned depth = 0,
                         const vector<TemplateArgument> *bindings = nullptr);
  static bool capture_default(Context &ctx, const ModuleScope &scope,
                              const Variable &param, string &bytes,
                              ValuePattern &expr);
  static Expr restore_default(Context &ctx, Parser &parser,
                              const ModuleScope &scope, Ty target,
                              const string &bytes, const ValuePattern &expr,
                              const Loc &loc);
  static void restore_constructor(Context &ctx, Parser &parser,
                                  const ModuleScope &scope, const Method &m,
                                  Function &f);
  void
  restore_record_initializers(Context &ctx, const ModuleScope &scope,
                              const vector<Record *> &spec_records = {}) const;
  static ModuleDeclarations capture(Context &ctx, const ModuleUnit &unit,
                                    const ModuleScope &scope);
  void restore(Context &ctx, ModuleScope &scope) const;
  Json json() const;
  static ModuleDeclarations read(const Json &stored, const string &name,
                                 const Dialect &dialect);
};

// Value expressions carry the same type patterns as declarations. Only
// the module reader and writer need their provider-relative representation.
struct DependentValue::TypeUse {
  ModuleDeclarations::Pattern image;
  std::optional<DependentType> bound;
};
} // namespace cf::front
