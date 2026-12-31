#pragma once
#include "engine/options.hpp"
#include "front/observation.hpp"
#include "front/token.hpp"
#include "ir/ir.hpp"
#include <deque>
#include <memory>
#include <optional>
#include <span>
#include <unordered_map>
#include <unordered_set>

namespace cf::front {
struct Type;
struct Record;
struct Function;
struct ContractSet;
struct Variable;
struct Node;
struct Template;
struct TemplateParam;
struct FunctionBindings;
struct DependentType;
struct DependentClass;
struct DependentVariable;
struct DependentFunction;
struct DependentParameter;
struct DependentPartial;
struct DependentValue;
using ValuePattern = std::shared_ptr<const DependentValue>;
using Ty = Type *;
using Expr = Node *;
using Args = vector<Expr>;
using Types = vector<Ty>;
using Vars = vector<Variable *>;
using Overloads = vector<Function *>;
template <class T> using Map = std::unordered_map<string, T>;

enum class K {
  Void,
  Bool,
  Char,
  SChar,
  UChar,
  Char8,
  Char16,
  Char32,
  WChar,
  Short,
  UShort,
  Int,
  UInt,
  Long,
  ULong,
  LLong,
  ULLong,
  Float,
  Double,
  LongDouble,
  Float32,
  Float64,
  Null,
  Auto,
  Info,
  Deduced,
  Ptr,
  Member,
  Ref,
  RRef,
  Array,
  Fn,
  Record,
  Enum
};
// A signed byte offset plus a bias leaves zero available for null, even
// after an explicit conversion to a base class at a positive offset.
inline constexpr int64_t member_bias = int64_t{1} << 32;
struct Type {
  K k;
  string name;
  int bytes = 0, alignment = 1;
  bool is_const = false, is_volatile = false;
  Ty plain = nullptr, elem = nullptr;
  int count = 0;
  Types params;
  bool variadic = false, scoped = false, fixed_base = false;
  bool vector_call = false;
  Record *record = nullptr;
  Template *deduction = nullptr;
  bool needs_info = false;
  // Specializations involving this type cannot share code or objects
  // with a specialization in another translation unit [basic.link].
  bool unit_local = false;
  // Function cv/ref qualification belongs to the signature, independently
  // of the top-level cv on a pointer to that function.
  bool function_const = false, function_volatile = false, no_throw = false;
  K function_ref = K::Void;
  // The Microsoft nonvirtual member pointer model is selected when
  // the type is first formed. Later declarations reuse that layout.
  bool ms_member = false;
  // A Windows x64 pointee qualifier. It participates in type identity
  // and decorated names without changing the layout of a stored object.
  bool is_unaligned = false;

  bool integral() const { return k >= K::Bool && k <= K::ULLong; }
  bool real() const { return k >= K::Float && k <= K::Float64; }
  bool extended_real() const { return k == K::Float32 || k == K::Float64; }
  bool number() const {
    return integral() || real() || (k == K::Enum && !scoped);
  }
  bool ptr() const { return k == K::Ptr; }
  bool void_pointer() const { return ptr() && elem->k == K::Void; }
  bool member() const { return k == K::Member; }
  bool member_function() const { return member() && elem->k == K::Fn; }
  // [dcl.fct] cv- and ref-qualifiers constrain the contexts in which a
  // function type can appear. An exception specification does not.
  bool qualified_function() const {
    return k == K::Fn &&
           (function_const || function_volatile || function_ref != K::Void);
  }
  bool ms_data_member() const { return ms_member && !member_function(); }
  // Most scalar types use all-zero bits for value-initialization.
  // Microsoft data member pointers store the offset directly, so
  // zero designates a member and the null representation is -1.
  uint64_t zero_bits() const { return ms_data_member() ? uint32_t(-1) : 0; }
  uint64_t member_bits(int64_t displacement) const {
    return ms_data_member() ? uint32_t(displacement)
                            : uint64_t(member_bias + displacement);
  }
  bool indirect_value() const { return object() || member_function(); }
  bool array() const { return k == K::Array; }
  bool ref() const { return k == K::Ref || k == K::RRef; }
  bool object() const { return k == K::Record; }
  bool aggregate() const { return object() || array(); }
  bool scalar() const {
    return number() || ptr() || member() || k == K::Null || k == K::Enum ||
           k == K::Info;
  }
  bool placeholder() const {
    auto t = this;
    while (t->ref() || t->ptr() || t->member() || t->array() || t->k == K::Fn)
      t = t->elem;
    return t->k == K::Auto;
  }
  bool incomplete() const;
  int size() const;
  int align() const;
  int rank() const;
  ir::Type ir_type() const;
};
struct TypeSystem {
  Target target;
  std::deque<Type> pool;
  Map<Ty> builtins;
  Ty decltype_auto = nullptr;
  Ty basic[int(K::Enum) + 1] = {};
  explicit TypeSystem(Target target);
  Ty add(Type type);
  Ty operator[](K k) const { return basic[int(k)]; }
  Ty qualify(Ty type, bool c, bool v = false, bool unaligned = false);
  Ty ptr(Ty type);
  Result<Ty> indirect(Ty type, K kind, const Loc &loc);
  Result<Ty> decltype_of(Expr e, const Loc &loc);
  Ty member(Record *owner, Ty type);
  Ty signature(Ty function, bool is_const, bool is_volatile, K ref,
               bool no_throw);
  Ty ref(Ty type, bool rvalue = false);
  Ty array(Ty elem, int count, Loc loc);
  Ty function(Ty result, const Types &params, bool variadic = false,
              bool vector_call = false);
  Ty decay(Ty t);
  Ty promote(Ty type);
  Ty promote(Expr e);
  Ty common(Ty lhs, Ty rhs);
  Ty unsigned_of(Ty t);
  Ty sized_integer(const string &name) const;
  Ty size_type() const {
    return (*this)[target.long_size() == 8 ? K::ULong : K::ULLong];
  }
  Ty diff_type() const {
    return (*this)[target.long_size() == 8 ? K::Long : K::LLong];
  }
  Ty integer(const Integer &n, const Loc &loc);

private:
  Ty intern(Type t);
  Map<Ty> structural;
};

enum class N {
  Literal,
  Name,
  String,
  Function,
  This,
  Unary,
  Binary,
  Assign,
  Update,
  Conditional,
  Cast,
  Address,
  ConstantAddress,
  Deref,
  MemberAddress,
  MemberAccess,
  Field,
  Call,
  Indirect,
  Init,
  Construct,
  New,
  Delete,
  IsConstant,
  Unresolved,
  Empty,
  Block,
  Decl,
  Return,
  Coroutine,
  Await,
  CoReturn,
  If,
  For,
  While,
  Do,
  Switch,
  Case,
  Break,
  Continue,
  Goto,
  Label,
  SetDynamic,
  Delegate,
  TypeId,
  Try,
  Handler,
  Throw,
  ExceptionOp,
  Atomic,
  Fenv,
  NonlocalJump,
  Breakpoint,
  VarArgs,
  BitCast,
  StringData,
  StringOperation,
  Launder,
  StartLifetime,
  Contract,
  Trap,
  FrameAddress,
  X86Cpuid,
  X86Timestamp,
  X86Hint,
  X86Asm,
  MemberRelation
};
string_view node_name(N n);
// [temp.dep.expr] A cast can be a no-op after substitution, and a
// value-dependent expression such as sizeof(T) can already be a literal.
// Record the type dependence before that information is lost.
enum class TypeDependence : uint8_t { Infer, Independent, Dependent };
struct Node {
  N kind;
  Loc loc;
  Ty type = nullptr;
  Args children;
  string text;
  uint64_t bits = 0;
  Variable *var = nullptr;
  Function *fn = nullptr;
  bool lvalue = false;
  bool xvalue = false;
  bool array_cookie = false, parenthesized = false;
  bool integer_literal = false;
  uint8_t address_packing = 0;
  // Assignment written in operator notation sequences the right operand
  // first. An explicit call to the same function uses call sequencing.
  bool assignment_syntax = false;
  Record *access_through = nullptr;
  TypeDependence type_dependence = TypeDependence::Infer;
  Variable *bit_field() const;
  bool null_constant() const {
    return type && (type->k == K::Null || (integer_literal && !bits));
  }
  Expr arg(size_t index = 0) const { return children.at(index); }
  Json json() const;
};
enum class Access { Public, Protected, Private };
string_view access_name(Access access);
enum class Storage { Local, Parameter, Global, Field, Enumerator };
// [dcl.align] Even alignas(0) is written explicitly. Keep its presence
// separate from the final ABI alignment of the definition.
struct DeclaredAlignment {
  int requested = -1;
  void merge(int next, int natural, bool defined, bool defining,
             const Loc &loc);
};
struct Variable {
  string name;
  Ty type;
  Loc loc;
  Storage storage = Storage::Local;
  string symbol;
  int offset = 0, alignment = 0;
  uint8_t packing = 0;
  DeclaredAlignment declared_alignment;
  // [class.bit] Width and placement belong to the declarator, not its type.
  int bit_width = -1, bit_shift = 0;
  bool is_bit_field() const { return bit_width >= 0; }
  int value_bits() const;
  string object_symbol(const Context &ctx) const;
  bool unit_local() const;
  Expr init = nullptr;
  Expr folded = nullptr;
  Expr binding = nullptr;
  std::optional<ir::Data> image;
  bool constant = false, is_static = false, external = false,
       mutable_field = false;
  // An anonymous aggregate has a single layout slot even when several
  // names are injected into the enclosing scope.
  bool anonymous_union = false, anonymous_struct = false;
  bool injects_members() const { return anonymous_union || anonymous_struct; }
  bool block_static = false, inline_storage = false, thread_storage = false;
  bool c_link = false;
  string thread_init;
  bool definition_requested = false;
  // [temp.expl.spec] A declaration alone suppresses instantiation of
  // the primary's initializer, including a later out-of-class one.
  bool specialized_static = false;
  size_t declared_at = 0;
  bool object_parameter = false, requirement_parameter = false;
  // A fixed parameter or local can have the same substituted type as
  // a dependent one. Only the latter reopens ADL at instantiation.
  bool nondependent_type = false;
  bool indeterminate = false, no_unique_address = false;
  bool vacuous_initialization = false;
  bool imported = false;
  bool is_base = false, is_virtual_base = false;
  bool dependent_base = false;
  int link_offset = 0;
  // A positive index denotes a signed displacement in a Microsoft
  // vbtable. Otherwise link_offset addresses the private base link.
  int vbtable_index = 0;
  // MSVC /vd1 may reserve a signed displacement immediately before
  // the virtual base for overrides called during construction.
  bool vtordisp = false;
  Record *owner = nullptr;
  Access access = Access::Public;
  string finalizer;
  Variable *initializer_self = nullptr;
  bool pending_default = false;
  bool has_initializer() const { return init || pending_default; }
  Json json() const;
};
struct Coroutine {
  Variable *promise = nullptr;
  Variable *handle = nullptr, *frame_size = nullptr;
  Function *deallocate = nullptr;
  Expr allocate = nullptr, failure = nullptr;
  Expr result = nullptr, initial = nullptr, body = nullptr;
  Expr unhandled = nullptr, final = nullptr, fallthrough = nullptr;
  bool return_void = false;
};
enum class Instantiation { Implicit, Declaration, Definition };
// The selected virtual slot can belong to a non-primary base. Carry the
// displacement with the slot when merging out-of-class definitions.
struct VirtualLocation {
  int index = -1, offset = 0;
};
// Non-sequential transfers that start or end automatic lifetimes.
struct JumpPlan {
  struct Edge {
    Expr leave = nullptr;
    Vars enter;
  };
  std::unordered_map<Expr, Edge> edges;
  Vars shared;
};
struct Function {
  string name, symbol;
  unsigned first_declaration = 0;
  unsigned source_begin = 0, source_end = 0;
  string deletion_message;
  string deleted_diagnostic(string_view display) const;
  Loc loc;
  Ty result = nullptr, return_pattern = nullptr;
  Tokens return_constraint;
  Vars params;
  Expr body = nullptr;
  std::shared_ptr<const JumpPlan> jumps;
  Record *owner = nullptr;
  Access access = Access::Public;
  Variable *self = nullptr;
  bool variadic = false, constant = false, immediate = false, local = false,
       weak = false;
  bool vector_call = false;
  bool is_const = false, is_volatile = false, is_static = false, c_link = false,
       is_deleted = false, ctor = false, dtor = false;
  bool instantiated = false, defined = false, defaulted = false;
  // [dcl.fct.def.default] A definition defaulted after the first
  // declaration is both explicitly defaulted and user-provided.
  bool defaulted_late = false;
  bool defaulted_first() const { return defaulted && !defaulted_late; }
  // An unresolved request made while instantiating another body can
  // bind at the end of the translation unit. A direct call has already
  // committed to the primary at its point of instantiation.
  enum class BodyUse { None, InInstantiation, Direct };
  BodyUse body_use = BodyUse::None;
  bool body_requested() const { return body_use != BodyUse::None; }
  bool source_location = false;
  std::optional<uint64_t> literal_max;
  bool ordinary_return = false, no_return = false, no_inline = false;
  std::optional<Coroutine> coroutine;
  bool function_template = false, explicit_ctor = false;
  bool explicit_specialization = false, inline_decl = false;
  Instantiation instantiation = Instantiation::Implicit;
  bool no_throw = false, explicit_noexcept = false, constrained = false;
  // [special] An unsatisfied declaration can still suppress an implicit
  // special member. Keep its satisfaction visible to transfer planning.
  std::optional<bool> constraint_satisfied;
  int template_order = 0;
  const Template *pattern = nullptr;
  K ref_qualifier = K::Void;
  bool is_virtual = false, is_override = false, is_final = false, pure = false;
  // Empty for a namespace-visible declaration. A friend first declared
  // in a class is otherwise found only through an associated class.
  vector<Record *> hidden_in;
  bool block_only = false, imported = false, exported = false;
  ContractSet *contracts = nullptr;
  bool has_postconditions() const;
  bool can_propagate = false;
  VirtualLocation vslot;
  Function *conversion = nullptr;
  size_t declared_at = 0;
  bool method() const { return owner && !is_static; }
  bool explicit_object() const {
    return !params.empty() && params.front()->object_parameter;
  }
  bool implicit_object() const { return method() && !explicit_object(); }
  string overload_name(const Context *ctx = nullptr, bool global = false) const;
  bool accepts_implicit_object(Expr object) const;
  // A closure may require an object-file-local symbol even when its
  // declaration is reachable through a module interface ([basic.link]).
  bool local_closure_symbol = false;
  bool unit_local() const { return local && !local_closure_symbol; }
  void set_linkage(bool internal);
  // Overload resolution supplies the object separately. Function types
  // and lowering keep the declared parameter list, including this T.
  std::span<Variable *const> non_object_parameters() const {
    return std::span(params).subspan(size_t(explicit_object()));
  }
  Ty type(TypeSystem &types) const;
  Json json() const;
};
struct DispatchSlot {
  Function *target;
  int adjustment;
  Ty return_type = nullptr;
};
struct DispatchTable {
  int offset = 0;
  vector<DispatchSlot> slots;
  string symbol;
  Variable *virtual_base = nullptr;
};
// A constructor template may require deduction when a containing class's
// default constructor is needed. Keep the declaration separate from its
// viability and exception specification.
enum class DefaultConstructor { None, Implicit, Declared, Template };
struct SpecialMember {
  Function *method = nullptr;
  bool deleted = false;
  bool trivial = true;
  bool no_throw = true;
  bool deleted_if_defaulted = false;
  Json json() const;
};
SpecialMember destruction_of(Ty type);
SpecialMember default_construction_of(Ty type);
bool const_default_constructible(Ty type, int year);

enum class DllStorage { None, Import, Export };
struct Record {
  string name;
  Loc loc;
  Ty type = nullptr;
  int size = 0, align = 1;
  // Packing can lower natural alignment. Explicit alignment propagates
  // through enclosing objects even when the outer class is packed.
  int required_alignment = 1;
  uint8_t packing = 0, end_packing = 0;
  // Unlike #pragma pack, GNU packed applies only to direct fields.
  // Completed layouts retain the effective packing on each field.
  bool packed_members = false;
  DeclaredAlignment declared_alignment;
  DllStorage dll = DllStorage::None;
  bool complete = false, is_union = false, is_class = false;
  bool intrin_type = false;
  bool novtable = false;
  bool anonymous_union = false, anonymous_struct = false;
  bool has_anonymous_struct = false;
  bool lambda = false, captureless = false, contract_scope = false;
  // Captures describe storage. Lookup in unevaluated operands also needs
  // the original declarations, including locals with no closure field.
  Map<Variable *> lambda_bindings;
  bool lambda_copy_default = false;
  // The presence of a constructor template affects aggregate status even
  // before any specialization has entered the method table.
  bool has_constructor_template = false;
  bool has_provided_constructor_template = false;
  bool has_constexpr_constructor_template = false;
  bool is_final = false, abstract = false, virtual_destructor = false;
  bool explicit_specialization = false;
  Instantiation instantiation = Instantiation::Implicit;
  Function *deallocation = nullptr;
  Function *global_deallocation = nullptr;
  // An MSVC deleting destructor may receive an array from a separately
  // compiled caller. Array delete has its own overload set, and is not
  // required to be usable to define a virtual destructor.
  Function *array_deallocation = nullptr;
  Function *global_array_deallocation = nullptr;
  SpecialMember default_ctor, destructor;
  DefaultConstructor default_form = DefaultConstructor::None;
  bool pending_default = false;
  bool const_default = false;
  bool const_copy = true, const_assignment = true;
  bool accepts_const_copy(bool assignment) const {
    return assignment ? const_assignment : const_copy;
  }
  Record *enclosing = nullptr;
  Function *enclosing_function = nullptr;
  // Bind a friend of a deferred member class against the enclosing
  // declarations available at its definition, before instantiation.
  unsigned definition_point = 0;
  std::unordered_set<const Record *> friend_classes;
  std::unordered_set<const Function *> friend_functions;
  // Class and function template friendship follows the primary.
  // All partial and explicit specializations point at the primary.
  const Template *primary_template = nullptr;
  std::unordered_set<const Template *> friend_templates;
  struct Import {
    Record *declaring;
    Access access;
  };
  struct EnumImport {
    Ty type;
    Loc loc;
    Access access = Access::Public;
  };
  Map<vector<Import>> imports;
  vector<EnumImport> using_enums;
  size_t declaration_count = 0;
  Map<size_t> declared_types;
  bool permits(Access access, const Record *context, const Function *function,
               const Record *through = nullptr) const;
  bool aggregate() const;
  // bases records the direct edges. fields is construction order, with
  // one entry per shared virtual base at its front ([class.base.init]).
  Vars bases, virtual_bases;
  // Direct edges nominated by constructor using-declarations.
  Vars inherited_bases;
  int embedded_size = 0;
  int base_size() const { return embedded_size ? embedded_size : size; }
  bool has_vbptr() const {
    return !virtual_bases.empty() && virtual_bases.front()->vbtable_index != 0;
  }
  Variable *virtual_base(const Record *base) const;
  Variable *virtual_at(int displacement, const Record *target = nullptr) const;
  vector<DispatchTable> tables;
  bool polymorphic() const { return !tables.empty(); }
  // A polymorphic class can have all of its vfptrs in shared bases.
  bool primary_vfptr() const {
    return polymorphic() && !tables.front().virtual_base;
  }
  int offset_to(const Record *base, bool public_only = true) const;
  void layout_dispatch(Target target);
  Vars fields;
  // Unnamed bit-fields contribute to layout, never to aggregate elements.
  vector<std::pair<size_t, Variable *>> padding;
  int unit_bytes = 0, used_bits = 0;
  Overloads methods, comparisons;
  vector<std::pair<const Function *, const Function *>> subsumed_transfers;
  Variable *field(string_view name) const;
  Variable *anonymous_holder(string_view name) const;
  Json json() const;
};
// [class.copy.ctor] and [class.copy.assign] share the selection of a
// subobject operation. Implicit and explicitly defaulted functions use the
// properties of the selected operations of every direct base and member.
struct Transfer {
  Function *method = nullptr;
  Function *selected = nullptr;
  bool deleted = false;
  bool trivial = true;
  bool no_throw = true;
  bool move = false;
  bool const_source = false;
  bool bind_copy = false;
  // C++20 retries a failed first overload resolution as an lvalue.
  // A viable deleted candidate still wins that first resolution.
  bool no_match = false;
  bool ambiguous = false;
  bool argument_rvalue = false;
  bool by_value() const {
    return method && !method->ctor &&
           !method->non_object_parameters().front()->type->ref();
  }
  bool needs_assignment_call() const {
    return method && !method->ctor &&
           (by_value() || method->result->object() ||
            method->explicit_object());
  }
  bool needs_arguments() const {
    return method && method->ctor &&
           (method->params.size() > 1 || method->variadic);
  }
  bool const_subobject(const Variable *field, Ty part) const {
    return part->is_const || (const_source && !field->mutable_field);
  }
};
void complete_copy_parameters(Record &r);
Transfer declared_transfer(Ty type, bool assignment, bool move, bool is_const);
Transfer declared_transfer(Function &declaration);
bool implicit_operation_throws(Expr e, Ty result = nullptr);
bool default_argument_throws(Expr e);
Transfer implicit_transfer(Ty type, bool rvalue, bool const_source);
bool transfer_member(const Function &f);
Transfer transfer_for(Ty type, bool assignment, bool rvalue, bool const_source);
bool trivially_copyable(Ty type);
// A declaration at block scope denotes the same function for linkage,
// but supplies a separate set of default arguments ([dcl.fct.default]).
struct BlockFunctions {
  Overloads functions;
  std::unordered_map<Function *, Vars> parameters;
};
// Most parser scopes never bind a template, a pack or a using-declaration.
// Keep empty tables allocation-free. Copies are snapshots, including when
// the caller retains a mutable reference to an earlier binding.
template <class Table> class ScopeTable {
  std::unique_ptr<Table> entries;

public:
  ScopeTable() = default;
  ScopeTable(ScopeTable &&) noexcept = default;
  ScopeTable &operator=(ScopeTable &&) noexcept = default;
  ScopeTable(const ScopeTable &other) {
    if (!other.empty())
      entries = std::make_unique<Table>(*other.entries);
  }
  ScopeTable &operator=(const ScopeTable &other) {
    if (this != &other) {
      if (other.empty())
        entries.reset();
      else
        write() = *other.entries;
    }
    return *this;
  }

  const Table &view() const {
    if (entries)
      return *entries;
    static const Table none;
    return none;
  }
  Table &write() {
    if (!entries)
      entries = std::make_unique<Table>();
    return *entries;
  }
  bool empty() const { return !entries || entries->empty(); }
  bool contains(const string &key) const {
    return entries && entries->contains(key);
  }
  auto find(const string &key) const { return view().find(key); }
  auto begin() const { return view().begin(); }
  auto end() const { return view().end(); }
  auto &at(const string &key) { return write().at(key); }
  const auto &at(const string &key) const { return view().at(key); }
  auto &operator[](const string &key) { return write()[key]; }

  void inherit(const ScopeTable &outer) {
    if (!outer.empty())
      write().insert(outer.begin(), outer.end());
  }
};

template <class T> using ScopeMap = ScopeTable<Map<T>>;

struct Scope {
  // A local class can hide enclosing automatic variables. Retain its
  // position relative to function parameters and intervening blocks.
  Record *class_scope = nullptr;
  // Owner of a class template's parameter bindings. Kept separately
  // from class_scope because a definition may be out of class.
  Record *parameter_owner = nullptr;
  const Template *parameter_head = nullptr;
  ScopeMap<Variable *> vars;
  // A second name-independent declaration makes lookup ambiguous only
  // from that point and only in this scope.
  bool ambiguous_placeholder = false;
  bool substatement = false;
  bool local_arguments = false;
  ScopeMap<Ty> names;
  // A bound template keeps the argument's identity but uses the
  // parameter's template-head (including its own default arguments).
  ScopeMap<std::shared_ptr<const TemplateParam>> template_heads;
  void bind_type(const TemplateParam &param, const string &id, Ty type);
  // A simple reflection-name can denote an alias declaration, while
  // ordinary lookup continues to use its canonical target.
  ScopeMap<uint64_t> alias_reflections;
  // [basic.scope.scope] A typedef-name conflicts with an object or
  // function even if a prior class declaration already introduced that
  // name. The flag records whether elaborated lookup must go through
  // the alias. A using-declaration of a tag introduces no typedef-name.
  ScopeMap<bool> type_aliases;
  // A block alias can refer to a type parameter even after substitution
  // has replaced its target by a concrete type.
  vector<string> dependent_aliases;
  ScopeTable<std::unordered_set<string>> using_names;
  vector<string> using_ns;
  ScopeMap<string> namespace_alias;
  ScopeMap<vector<string>> using_functions;
  ScopeMap<BlockFunctions> block_functions;
  bool has_function(const string &name) const {
    return block_functions.contains(name) || using_functions.contains(name);
  }
  bool has_value(const string &name) const {
    return vars.contains(name) || has_function(name);
  }
  bool has_alias(const string &name) const {
    return type_aliases.contains(name) || namespace_alias.contains(name);
  }
  struct Pack {
    vector<string> names;
    bool type = false;
  };
  ScopeMap<Pack> packs;
};
// A delayed definition borrows initializers from its class pattern.
// The element type must be complete where the span is instantiated.
struct DependentCtorInit {
  string target;
  std::optional<size_t> base_index;
  Loc loc;
  vector<ValuePattern> args;
  bool value_init = false;
  bool delegating = false;
};
struct DelayedBody {
  Tokens tokens;
  vector<Scope> scopes;
  string ns;
  Record *owner;
  int depth;
  bool evaluating = false;
  const Template *semantic_def = nullptr;
  ValuePattern semantic_body;
  std::span<const DependentCtorInit> semantic_initializers;
  // A semantic default argument may refer to prior function parameters
  // in unevaluated operands. It outlives the temporary signature.
  std::shared_ptr<const FunctionBindings> default_bindings;
};
enum class ContractKind { Pre = 1, Post, Assert };
struct Contract {
  Expr assertion;
  Tokens predicate;
  Token result;
  string identity;
};
struct ContractSet {
  vector<Contract> list;
  // A definition can rename the parameters or omit the entire sequence.
  // Keep the bindings and lookup environment of the first declaration.
  Vars parameters;
  Variable *self = nullptr;
  DelayedBody scope;
  vector<bool> mutable_parameter;
};
struct MemberConstraint {
  DelayedBody clause;
  Variable *self;
};
struct ExceptionCondition {
  DelayedBody expression;
  Variable *self;
  Record *friend_class;
};
// Store argument identity independently of the diagnostic spelling of a
// class specialization. A non-type argument has a folded value.
struct TemplateArgument {
  Ty type = nullptr;
  Expr value = nullptr;
};
struct TemplateInstance {
  string name;
  vector<TemplateArgument> args;
  bool from_primary = true, explicit_specialization = false;
  Instantiation instantiation = Instantiation::Implicit;
  // Full class specializations bind to the primary's canonical type.
  Template *explicit_class = nullptr;
};
// Storage and decoration share the same binding, including the primary's
// default arguments when a partial specialization supplies the initializer.
struct VariableInstance {
  const Template *primary = nullptr;
  TemplateInstance instance;
};
enum class TemplateKind { Type, Variable, Concept, Function };
struct TemplateParam {
  string name;
  bool type = true, pack = false, class_parameter = false;
  Tokens fallback, declared;
  std::optional<vector<TemplateParam>> template_params;
  TemplateKind template_kind = TemplateKind::Type;
  Tokens template_constraint;
  ValuePattern template_constraint_expr;
  // A nested default or constraint can index earlier parameters of
  // several enclosing heads. Store the lexical order with its expression.
  std::shared_ptr<const Template> default_context;
  std::shared_ptr<const Template> template_constraint_context;
  Template parameter_head(const Loc &loc) const;
  string template_scope;
  Record *template_owner = nullptr;
  std::shared_ptr<const DependentType> default_type;
  ValuePattern default_value;
  // Parameter renaming on a redeclaration must not rewrite ODR evidence.
  std::shared_ptr<const Tokens> written_fallback;
  // A known constant parameter type needs no declaration replay. Keep the
  // source declarator separately when one was supplied by the parser.
  Ty value_type = nullptr;
  std::shared_ptr<const DependentType> value_pattern;
  std::shared_ptr<const Template> value_context;
  bool has_default() const {
    return default_type || default_value || !fallback.empty();
  }
  const Loc &default_site() const;
  Tokens default_tokens(const Template &def) const;
  bool compatible(Ty type) const;
};
struct Template {
  string name, scope;
  unsigned first_declaration = 0;
  Loc loc;
  vector<TemplateParam> params;
  Tokens body, constraint, trailing, conversion_type;
  // Position of a variable template's declarator-id in the saved body,
  // after removing qualifiers, grouping parentheses and specialization
  // arguments. Replayed member declarations can still shift this index.
  size_t variable_id = 0;
  ValuePattern constraint_expr;
  std::shared_ptr<const Template> constraint_context;
  // A declaration image supplies canonical tokens for ordering and linkage.
  // Satisfaction still substitutes the bound expression, without lookup.
  bool semantic_constraint = false;
  Loc no_return;
  void capture_lookup(unsigned epoch);
  vector<Tokens> pattern;
  Ty template_name = nullptr;
  std::shared_ptr<const DependentType> alias_type;
  std::shared_ptr<const DependentClass> class_pattern;
  std::shared_ptr<const DependentVariable> var_pattern;
  std::shared_ptr<const DependentFunction> func_pattern;
  std::shared_ptr<const DependentPartial> partial_pattern;
  struct VariableSpecialization {
    string key;
    vector<TemplateArgument> arguments;
  };
  std::shared_ptr<const VariableSpecialization> explicit_variable;
  Loc alias_location;
  std::optional<string> linkage_pattern;
  Ty placeholder(TypeSystem &types);
  bool partial = false, forward = false, unit_local = false;
  bool explicit_specialization = false;
  bool is_concept = false, guide = false, constructor = false;
  bool explicit_object = false;
  bool interface_template = false;
  bool exported = false;
  bool record = false, alias = false, variable = false;
  TemplateKind kind() const {
    return record || alias ? TemplateKind::Type
           : is_concept    ? TemplateKind::Concept
           : variable      ? TemplateKind::Variable
                           : TemplateKind::Function;
  }
  Record *owner = nullptr;
  // The lexical context of a friend definition survives a matching
  // namespace declaration. Keep it independent of ordinary visibility.
  Record *friend_class = nullptr;
  bool namespace_declared = false;
  bool hidden_friend() const { return friend_class && !namespace_declared; }
  Access access = Access::Public;
  vector<Scope> environment;
  size_t declared_at = 0;
  // Nested patterns retain the outer lookup epoch in their tokens.
  // Class-scope lookup also needs the point this definition was recorded.
  unsigned definition_point = 0;
};
// Textual inclusions and header units declare entities in the global
// module. Keep their identity shared, but track which units can name them.
using FileSet = std::unordered_set<string>;
struct ModuleVisibility {
  // Names in a provider's tables have a storage prefix. The containing
  // namespace can be shared by declarations in several named modules.
  static string_view relative(string_view path);
  const string *module_for(const string &path, bool global) const;
  // A resolved provider call names one declaration, even if later
  // declarations enlarge the overload set. Number only the provider's own
  // declarations, independently of imported aliases and instantiations.
  static vector<Template *> local_templates(const Context &ctx,
                                            const string &name);
  static Overloads local_functions(const Context &ctx, const string &name);
  std::unordered_map<const Function *, TemplateInstance> function_instances;
  string current;
  // Lookup prefixes map to primary module names, including partitions.
  Map<string> domains;
  // Each overload and using-directive has a declaration epoch. A visible
  // extension of a namespace need not make all those bindings visible.
  struct Origins {
    FileSet files;
    std::unordered_map<unsigned, FileSet> bindings;
    void add(const string &file, unsigned entity = 0);
  };
  Map<Origins> origins;
  void record_origin(const string &name, const Token &token,
                     unsigned entity = 0);
  // A canonical class may already be complete in an importing unit.
  // Keep each header's declaration separately for the interface boundary.
  struct HeaderClass {
    const Record *record;
    Loc forward; // empty for a definition
  };
  Map<vector<HeaderClass>> header_classes;
  void record_class(const Record &record, const Token &key, bool defining);
  // Imported names can denote aliases of the same canonical type. Keep
  // the owner's name for reflection independently of the spelling here.
  Map<string> type_declarations;
  Map<FileSet> visible;
  FileSet headers, exported_names;
  // Aliases can name a non-exported type. Global module attachment
  // belongs to each overload, independently of a using-declaration.
  FileSet type_aliases, global_names;
  std::unordered_set<unsigned> global_overloads;
};
struct MemberDefinition {
  Tokens tokens;
  size_t qualifier, member;
  bool templated, variable = false;
  size_t nested = 0;
  const Template *primary = nullptr;
  const Template *head = nullptr;
};
struct StaticDefinition {
  DelayedBody declaration;
  bool in_class = false;
};
struct ClassMembers {
  std::deque<MemberDefinition> definitions;
  std::deque<std::pair<Ty, Scope>> specializations;
};
struct ClassBinding {
  const Template *pattern;
  Scope scope;
};
// A member class has a stable type as soon as its enclosing class is
// instantiated. Its base-clause and body use the enclosing bindings.
struct PendingMemberClass {
  DelayedBody definition;
  string specialization;
  Access access;
  int alignment;
  struct Member {
    const MemberDefinition *definition;
    Ty outer;
    Scope binding;
  };
  vector<Member> members;
  const DependentClass *semantic_class = nullptr;
};
// Reverse dependencies on incomplete primaries. Only pending uses need
// rebinding when a definition arrives. Completed specializations and
// overloads of the same name belong to separate cache entries.
struct DefinitionWaiters {
  std::unordered_map<const Template *, vector<Ty>> classes;
  std::unordered_map<const Template *, vector<string>> functions;
  struct VariableUse {
    const Template *primary;
    TemplateInstance instance;
    Loc loc;
  };
  std::unordered_map<const Template *, vector<VariableUse>> variables;
};
struct ActiveConstraint {
  std::pair<const Template *, string_view> identity;
  Loc loc;
};
// A binding can be introduced later than its target, for example by a
// using-declaration or an import. Redeclarations share the first point.
struct DeclarationIndex {
  struct Point {
    unsigned epoch;
    Loc site;
    bool imported = false;
  };
  unsigned epoch = 1;
  Map<Point> objects, types, spaces;
  Map<Map<Point>> directives;
  Map<std::unordered_map<unsigned, Point>> introductions;
  FileSet using_names, type_aliases;
  // [class.access] An unscoped enumerator can have several class
  // bindings, each with its own access. Keep one enumerator entity.
  Map<std::pair<Record *, Access>> member_enumerators;
  // Lookup sees a substituted declaration. Constraint ordering still needs
  // the type and initializer as written in the enclosing template.
  struct MemberPattern {
    string name;
    Tokens type;
    Variable *variable = nullptr;
    Tokens initializer;
  };
  std::unordered_map<const Record *, vector<MemberPattern>> member_patterns;
  void bind(Map<Point> &table, const string &path, const Loc &loc,
            unsigned import_point = 0);
  void introduce(const string &path, unsigned entity, const Loc &loc,
                 unsigned import_point = 0);
};
struct ReflectionStore;
bool literal_type(Ty type, int year);
bool structural(Ty type);
bool consteval_only(Ty type);
// The spelling that supplied a default argument can come from an
// earlier declaration than the one that is visible at a call.
struct DefaultSyntax {
  Loc loc;
  string tokens;
  // Token positions are relative to this spelling. Occurrence numbers
  // only identify bindings within one translation unit.
  using Sites = vector<std::pair<size_t, unsigned>>;
  Sites sites;
};
struct TemplateDefault {
  size_t position;
  TemplateArgument argument;
  string identity;
  bool local;
};
struct TemplateIdDefaults {
  Loc loc;
  const Template *pattern;
  vector<TemplateDefault> arguments;
};
struct TransferCall {
  Expr expression, source, target;
  bool matches(const Transfer &step) const {
    return expression->fn == step.method &&
           (!target || (source->xvalue == step.argument_rvalue &&
                        source->type->is_const == step.const_source));
  }
};
struct TransferUse {
  Ty type;
  Loc loc;
  bool move, const_source;
};
struct Context {
  const CompileRequest &opt;
  std::optional<ModuleVisibility> modules;
  TypeSystem types;
  std::deque<Node> nodes;
  std::deque<Variable> variables;
  DeclarationIndex declarations;
  Observations observations;
  DefinitionWaiters waiting;
  std::deque<Function> functions;
  std::deque<ContractSet> contracts;
  std::deque<Record> records;
  std::deque<Template> templates;
  Map<Ty> names;
  Map<Variable *> globals;
  std::unordered_map<Ty, string> type_uuids;
  Map<Variable *> uuid_objects;
  // [dcl.link] A C name can be introduced in more than one namespace.
  // Keep the bindings and default arguments in their respective scopes.
  Map<Variable *> c_objects;
  Map<Function *> c_functions;
  void check_c_name(Variable &v);
  void check_c_name(Function &f, bool defining, const Loc &where);
  // Linkage follows the symbol through redeclarations and C aliases.
  std::set<string> dll_imports, dll_exports;
  std::set<string> select_any;
  void dll_linkage(const string &symbol, DllStorage kind, const Loc &where,
                   bool defined, bool internal, bool thread_storage = false);
  // A block extern declaration participates in namespace redeclaration
  // checks without making the name visible for ordinary namespace lookup.
  Map<Variable *> block_externals;
  Map<Variable *> parameter_objects;
  Map<std::pair<Record *, Access>> type_access;
  std::unordered_map<Ty, Vars> enumerators;
  Map<Overloads> overloads;
  // Materialize implicit assignment functions only when a using-declaration,
  // an explicit call or a pointer-to-member needs a callable identity.
  std::unordered_map<Record *, Overloads> assignment_members;
  void include_assignments(Record *record, Overloads &set);
  // Keep forward-declaration links local to this translation unit.
  std::unordered_map<const Function *, vector<unsigned>> observed_declarations;
  Map<Record *> inheriting;
  Map<vector<Template *>> generic;
  // [class.friend] A namespace friend can declare a primary without
  // making its name visible to ordinary or qualified lookup.
  Map<Template *> unbound_class_templates;
  Map<Function *> instantiated;
  Map<bool> concept_values;
  vector<ActiveConstraint> active_constraints;
  std::unordered_map<Function *, DelayedBody> delayed;
  Overloads *pending_bodies = nullptr;
  // Each translation unit owns the implicit definitions requested at
  // its final instantiation point. Preserve the first use for diagnostics
  // and demand order, even for repeated calls in a single expression.
  struct DeferredInstantiations {
    using Callers = vector<std::pair<Function *, Loc>>;
    Callers active;

    struct Request {
      Function *function;
      Loc use;
      SemanticCause cause;
      Callers callers;
    };
    vector<Request> requests;
    // A vtable can need a definition without a source-level use.
    // Prioritize actual calls, including their diagnostic locations.
    vector<Request> virtuals;
    std::unordered_set<Function *> queued;

    void request(Function *f, const Loc &use, SemanticCause cause) {
      if (queued.insert(f).second)
        requests.push_back({f, use, cause, active});
    }
  };
  DeferredInstantiations *deferred_instantiations = nullptr;
  std::unordered_map<Function *, MemberConstraint> member_constraints;
  std::unordered_map<Function *, ExceptionCondition> exception_conditions;
  std::unordered_map<Variable *, DelayedBody> default_initializers;
  // Redeclarations can share a checked initializer without sharing
  // parameter objects. Keep its runtime definition requests with the AST.
  using DefaultBodyUses = vector<std::pair<Function *, Loc>>;
  std::unordered_map<Expr, DefaultBodyUses> default_body_uses;
  // Only populated when comparing definitions across translation units.
  std::unordered_map<Expr, DefaultSyntax> default_syntax;
  std::unordered_map<Expr, Args> used_defaults;
  std::unordered_map<Expr, vector<TemplateDefault>> used_template_defaults;
  unsigned template_sites = 0;
  std::unordered_map<unsigned, TemplateIdDefaults> template_id_defaults;
  std::unordered_map<Expr, TransferUse> used_transfers;
  // Calls prepared for memberwise transfer. The addresses vary for
  // each base, member and array element. A value parameter also needs
  // the actual source category to select its constructor.
  std::unordered_map<Expr, vector<TransferCall>> transfer_calls;
  std::unordered_map<Variable *, StaticDefinition> static_definitions;
  Map<Ty> type_instances;
  int class_instantiation_depth = 0;
  std::unordered_map<Ty, ClassBinding> pending_classes;
  std::unordered_map<Ty, PendingMemberClass> pending_member_classes;
  std::unordered_map<const Template *, ClassMembers> class_members;
  std::unordered_map<Ty, TemplateInstance> instances;
  Map<VariableInstance> variable_instances;
  Map<string> namespace_alias;
  std::unordered_set<string> namespaces;
  Map<vector<string>> inline_namespaces;
  Map<vector<string>> namespace_uses;
  std::shared_ptr<ReflectionStore> reflections;
  vector<ir::Data> strings;
  Map<string> literals;
  bool exceptions = false;
  int unique = 0;
  explicit Context(const CompileRequest &options)
      : opt(options), types(opt.target), names(types.builtins) {}
  Expr make(N k, Loc loc, Ty t = nullptr, Args children = {}, string text = {});
  Expr literal(Loc loc, Ty type, uint64_t n);
  Expr use(Variable *var, Loc loc);
  Variable *variable(string name, Ty type, Loc loc, Storage storage);
  Record &new_record(const string &name, const Loc &loc);
  Function *introduce_function(Function &&declaration);
  Expr string_node(const Token &t, const Quoted &spelling);
  Expr string_node(const Loc &loc, Ty elem, const string &bytes);
  bool global_attachment(Ty type) const;
  bool global_attachment(const Template &def) const;
  bool global_attachment(const Function &f) const;
  bool global_attachment(const Variable &v) const;
  string mangle(const Function &f, string_view specialization = {},
                const Template *pattern = nullptr,
                const Scope *binding = nullptr, bool in_linkage = false) const;
  Json json() const;
};
string type_code(Ty type, const Context *ctx = nullptr);
string info_symbol(Ty type);
string unqualified(string_view name);
string scope_of(string_view name);
struct Constant {
  uint64_t bits = 0;
  string address;
  int64_t offset = 0;
  uint8_t packing = 0;
};
// A value produced by immediate invocation need not be the final
// object of a constexpr definition.
enum class ConstantPurpose { Definition, Value };
void static_initialize(Context &ctx, Variable &var, bool required,
                       ConstantPurpose purpose = ConstantPurpose::Definition);
std::optional<Constant> try_constant(Context &ctx, Expr expr,
                                     bool required = false);
uint64_t constant(Context &ctx, Expr expr, std::span<const Expr> setup = {});
ir::Module lower(Context &ctx);
} // namespace cf::front
