#pragma once
#include "front/lookup.hpp"
#include <compare>

namespace cf::front {
// Length of a sequence of GNU packed attributes, including parentheses.
size_t gnu_packed(std::span<const Token> tokens);

// Attributes on a simple-declaration apply to each declarator. Keep
// their sites until the declaration kind and storage are known.
enum class DeclTarget { Other, Record, Function, Field, Automatic, Global };
// A block declaration permits storage-class specifiers like an outer
// declaration, but it is not a type-only context for a dependent name.
enum class SpecifierUse { Type, Declaration, Alias, BlockDeclaration, Operand };
struct DeclarationAttributes {
  struct Format {
    Loc loc;
    uint64_t index, first;
  };
  vector<Format> formats;
  void check_formats(const Function &) const;
  Loc indeterminate, no_return, no_unique_address, no_inline, allocator,
      no_alias, restrict_result, select_any, packed;
  void check(DeclTarget target = DeclTarget::Other) const;
  void add(const Token &name, const Token &after, int year);
};
struct NormalizedArguments;
struct Spec {
  bool constant = false, immediate = false, inline_decl = false,
       is_static = false, external = false;
  bool friend_decl = false, mutable_field = false, init = false,
       explicit_ctor = false;
  bool is_virtual = false, aligned = false;
  int align = 0;
  bool thread_storage = false, intrin_type = false, novtable = false;
  DllStorage dll = DllStorage::None;
  string uuid;
  Tokens type_constraint;
  DeclarationAttributes attrs;
};
struct Declarator {
  Ty type = nullptr;
  string name;
  Loc loc;
  Vars params;
  bool function = false, variadic = false;
  bool vector_call = false;
  DeclarationAttributes attrs;
  std::optional<vector<Tokens>> friend_args;
  // Non-null when a typedef-name supplies the entire function type.
  Ty named_signature = nullptr;
  bool after_comma = false;
  std::optional<string> target_namespace;
  bool matches_parameters(const Function &candidate) const;
  bool abbreviated() const {
    for (auto v : params)
      if (v->type->placeholder())
        return true;
    return false;
  }
};
// A using-declaration can change access without changing the declaring
// class of the base member or the type of the object expression.
struct MemberIntroduction {
  Record *scope;
  Access access;
};
std::optional<MemberIntroduction>
member_introduction(Record *lookup, Record *declaring, const string &id);

// One named call. Nested instantiations have independent attempts.
struct OverloadProbe {
  Context &ctx;
  OverloadTrace &log;
  unsigned attempt;
  std::unordered_set<const Function *> added_by_adl;
  std::unordered_set<const Template *> rejected;
  void exclude(const vector<LookupExclusion> &items, bool adl);
  void reject(const Template &def, string_view reason,
              const Error *error = nullptr);
  unsigned candidate(const Function &fn, string_view outcome,
                     string_view reason = {}, int argument = -1,
                     const vector<int> *ranks = nullptr);
  void finish(string_view outcome, unsigned selected = 0);
};
// Explicit arguments are borrowed for the duration of bind(). A set of
// resolved arguments uses the same parameter checks, pack layout,
// conversions and specialization key as a written list.
struct TemplateArguments {
  std::span<const Tokens> syntax;
  std::span<const TemplateArgument> resolved;
  // An explicit empty list excludes non-template candidates, including
  // any found through argument-dependent lookup.
  bool specified = false;
  TemplateArguments() = default;
  TemplateArguments(const vector<Tokens> *input) {
    if (input) {
      syntax = *input;
      specified = true;
    }
  }
  TemplateArguments(const vector<Tokens> &input)
      : syntax(input), specified(true) {}
  explicit TemplateArguments(const vector<TemplateArgument> &input)
      : resolved(input), specified(true) {}
  size_t size() const { return syntax.size() + resolved.size(); }
};

// A written function template-id can produce several candidates. A
// reflected template handle already identifies its declaration. In either
// case retain the arguments from the binding that actually succeeded.
struct ReflectedFunctions {
  const Template *target = nullptr;
  std::unordered_map<Function *, TemplateInstance> instances;
};

struct ModuleScope;
struct Reflection;
class DefinitionIndex;
class Parser {
  friend class ModuleGraph;
  ModuleScope *module_scope = nullptr;
  DefinitionIndex *definitions = nullptr;
  bool exporting = false;
  string module_prefix() const;
  std::optional<string> header_namespace(const string &scope) const;
  bool hidden_header_name(const string &path) const;
  string prior_header_name(const string &name) const;
  void check_header_tag(const string &name, const Loc &loc) const;
  bool same_module_entity(const string &name, const string &prior,
                          bool prior_global, const Loc &loc) const;
  bool foreign_module(const string &path) const;
  void publish(const string &name, Ty type = nullptr, Variable *value = nullptr,
               Function *function = nullptr, Template *definition = nullptr);
  void check_exposure(const Loc &loc, Ty type, bool is_alias = false,
                      const Record *target_record = nullptr) const;
  void check_body_exposure(const Loc &loc, Expr root,
                           bool initial_addr_of = false,
                           const Function *enclosing_fn = nullptr,
                           string_view owner_module_prefix = {}) const;
  void check_template_exposure(Template &def) const;
  friend struct TemplateMatch;
  friend struct DependentValue;
  friend struct DeductionGuide;
  friend struct ReflectionStore;
  friend struct ModuleDeclarations;
  Context &ctx;
  TypeSystem &ty;
  Tokens tokens;
  size_t pos = 0;
  Token eof;
  vector<Scope> scopes;
  string ns;
  Function *fn = nullptr;
  Record *owner = nullptr;
  Record *friend_class = nullptr;
  Access member_access = Access::Public;
  Record *initializing_base = nullptr;
  bool unrelated_access = false;
  // [temp.spec] Access is relaxed for the names written in an explicit
  // instantiation or specialization, including its template arguments.
  bool specialization_declarator = false;
  // A leading decl-specifier can name a private type before the parser
  // reaches the qualified declarator that supplies its access context.
  struct TypeAccess {
    Record *declaring;
    Access access;
    string name;
    Loc loc;
    Record *lookup = nullptr;
  };
  vector<TypeAccess> *specifier_access = nullptr;
  Variable *self = nullptr;
  // A member declaration can have a this parameter while parsing its
  // trailing type or constraints. Only an initializer admits captures
  // directly in class scope ([expr.prim.lambda.capture]).
  bool in_default_member_initializer = false;
  bool c_link = false, linkage_spec = false, constrained = false;
  int loops = 0, switches = 0, depth = 0, unevaluated = 0, template_depth = 0;
  // [stmt.if, stmt.label] Discarded statements participate in semantic
  // checking outside instantiation, but do not survive in the function AST.
  // Keep the function-wide label scope independent of that AST.
  struct StatementContext {
    StatementContext *&active;
    StatementContext *outer;
    explicit StatementContext(StatementContext *&slot)
        : active(slot), outer(std::exchange(active, this)) {}
    bool templated = false;
    bool discarded = false;
    bool immediate = false;
    int switch_limit = 0;
    size_t region = 0;
    vector<size_t> parent;
    vector<std::pair<Expr, size_t>> jumps;
    std::unordered_map<Expr, Expr> discarded_arms;
    void check_labels(Function &f) const;
    ~StatementContext() { active = outer; }
  };
  StatementContext *statements = nullptr;
  // A nested definition has its own return and label scope. A use in an
  // implicit initializer or local declaration can still be discarded.
  bool discarded_use = false;
  // Only the parser checking the default argument records these uses.
  // Nested definitions have their own instantiation context.
  Context::DefaultBodyUses *checking_default = nullptr;
  string specialization;
  bool local_specialization = false;
  const Template *instantiating_function = nullptr;
  int template_order = 0;
  int local_static_index = 0;
  int handler_depth = 0, static_init_depth = 0;
  bool constructor_handler = false;
  size_t try_scope = 0;
  Expr move_operand(Expr operand, bool throwing = false) const;
  Expr initialize_result(Ty type, Expr operand, bool throwing = false);
  Expr return_statement(Expr operand, const Loc &loc);
  Coroutine &start_coroutine(Loc loc);
  Expr coroutine_call(string name, Args args, Loc loc);
  Expr await_expression(Expr operand, Loc loc, string origin);
  Expr coroutine_return(Expr operand, Loc loc);
  void coroutine_allocation(Coroutine &info, const Args &parameters, Loc loc);
  void complete_coroutine(Function *f);
  vector<std::pair<Function *, Tokens>> deferred;
  Vars class_defaults;
  Overloads class_contracts;
  bool in_contract = false;
  bool spliced_access = false;
  Args annotations;
  Expr id_expression(Variable *v, const Loc &loc);
  ContractSet *read_contracts(const Function &function);
  void merge_contracts(Function &declaration, const Function &previous);
  void check_contracts(Function &f);
  void check_post_parameters(const Function &f);
  void predicate(Expr assertion);
  Expr assertion_statement();
  std::unordered_map<Expr, vector<Tokens>> explicit_template_args;
  std::unordered_map<Expr, const Template *> pinned_templates;
  std::unordered_set<Expr> unqualified_calls;
  std::unordered_map<Expr, BlockFunctions> block_calls;
  std::unordered_map<Expr, vector<string>> additional_sets;
  std::unordered_map<Expr, vector<LookupExclusion>> lookup_exclusions;
  using AssociatedClasses = std::unordered_set<Record *>;
  struct Depth {
    Parser &p;
    explicit Depth(Parser &p) : p(p) {
      if (++p.depth > 512)
        p.error("parser nesting limit exceeded");
    }
    ~Depth() { --p.depth; }
  };
  const Token &peek(size_t n = 0) const {
    return pos + n < tokens.size() ? tokens[pos + n] : eof;
  }
  bool done() const { return pos >= tokens.size(); }
  bool is(string_view s, size_t n = 0) const { return peek(n).is(s); }
  Token pop();
  bool take(string_view s);
  Token need(string_view s);
  Token identifier();
  [[noreturn]] void error(string message) const;
  [[noreturn]] void diagnostic(const Loc &loc, string message,
                               string code = "E.sema") const;
  void since(int year, Loc loc, string feature) const;
  struct StatementAttributes {
    Loc assume, fallthrough, likelihood;
  };
  void attributes(DeclarationAttributes *declaration = nullptr,
                  StatementAttributes *statement = nullptr,
                  Function *target = nullptr);
  Tokens group(string_view open, string_view close, bool edges = false);
  void skip_statement();
  string qualify(string_view name) const;
  string scope_name() const;
  // A local class has an enclosing function even while its own
  // member-specification supplies the active declaration scope.
  bool block_scope() const { return fn && !scopes.back().class_scope; }
  enum class LookupKind { Ordinary, TypeOnly };
  Record *member_owner(Record *record, const string &name, Loc loc,
                       bool as_template = false, bool fixed_bases = false,
                       LookupKind kind = LookupKind::Ordinary) const;
  Record *hiding_member(const Scope &scope, const string &name, const Loc *use,
                        bool as_template = false,
                        LookupKind kind = LookupKind::Ordinary) const;
  bool friend_type(Record &record, Template *pattern = nullptr);
  void require_access(Record *declaring, Access access, string_view name,
                      const Loc &where, Record *through = nullptr,
                      Record *lookup = nullptr) const;
  void require_access(const Function &f, const Loc &loc,
                      Record *through = nullptr,
                      Record *lookup = nullptr) const;
  void require_access(const Variable &v, const Loc &loc,
                      Record *through = nullptr,
                      Record *lookup = nullptr) const;
  void require_type_access(const string &name, const Loc &loc,
                           bool as_template = false) const;
  struct Qualifier {
    string spelling;
    Ty type = nullptr;
  };
  // Enter the target namespace only for the part after a declarator-id.
  // A comma ends this region even in a multi-declarator declaration.
  struct DeclaratorScope {
    string &space;
    std::optional<string> previous;
    DeclaratorScope(string &active, const Declarator &d) : space(active) {
      if (d.target_namespace && *d.target_namespace != space)
        previous = std::exchange(space, *d.target_namespace);
    }
    ~DeclaratorScope() {
      if (previous)
        space = std::move(*previous);
    }
  };
  void match_namespace_declarator(Declarator &d) const;
  bool inherit_constructors(const string &name, const Qualifier &qualifier,
                            const Loc &loc);
  void inherit_constructors(Record &derived, Ty base, const Loc &loc);
  void inherited_candidates(Overloads &result, Record &record, const Args &args,
                            const Loc &loc, bool implicit);
  Overloads converting_constructors(const string &name, const Args &args,
                                    const Loc &loc);
  Expr invoke_constructor(Record &target, Function *ctor, Args args, Loc loc);
  bool constructor_viable(Record &target, Function *ctor, const Args &args,
                          const Loc &loc, bool nonthrowing);
  bool import_member(Ty base, const string &name, const Loc &loc,
                     bool type_only);
  void merge_members(Record &record);
  void complete_layout(Record &record);
  int member_offset(Record *derived, Record *base, const string &name,
                    Record *lookup = nullptr) const;
  int base_offset(Record *derived, Record *base) const;
  bool accessible(Record *declaring, Access access,
                  Record *through = nullptr) const;
  bool accessible_base(Record *derived, Record *base) const;
  vector<string> paths(const string &name, bool as_template = false,
                       LookupKind kind = LookupKind::Ordinary,
                       bool fixed_bases = false) const;
  vector<string> inline_namespace_set(const string &root) const;
  vector<Template *> nominable_templates(const string &name) const;
  vector<Template *> declarator_templates(const string &name,
                                          const Loc &use) const;
  vector<string>
  namespace_paths(const string &start, const string &id, bool qualified,
                  const std::function<bool(const string &)> &visible,
                  unsigned limit, LookupKind kind = LookupKind::Ordinary) const;
  vector<string> ordinary_paths(const string &name, const Loc *use,
                                bool as_template = false,
                                LookupKind kind = LookupKind::Ordinary,
                                bool fixed_bases = false) const;
  bool hides_type(const string &path, const SemanticContext &context) const;
  vector<Template *> type_templates(const string &name, const Loc &loc,
                                    LookupKind kind) const;
  struct MemberId {
    Ty conversion = nullptr;
    Ty destructor = nullptr;
    string prefix;
    bool template_keyword = false;
    bool dependent_qualifier = false;
  };
  enum class IdContext { Ordinary, Declarator, Type, Typename };
  bool dependent_qualifier(size_t first, size_t last, Ty type,
                           bool unqualified_name) const;
  string qualified_id(bool allow_operator = false, Record *object = nullptr,
                      MemberId *member = nullptr,
                      Qualifier *qualifier = nullptr, size_t stop = 0,
                      string prefix = {}, IdContext use = IdContext::Ordinary);
  string operator_id(Ty *conversion = nullptr);
  Ty lookup_type(const string &name, bool as_template = false,
                 const Loc *use = nullptr,
                 LookupKind kind = LookupKind::Ordinary,
                 bool *via_alias = nullptr) const;
  Variable *implicit_field(const string &name, bool as_template = false) const;
  Variable *lookup(const string &name, const Loc *use = nullptr,
                   Record *naming = nullptr) const;
  void require_enumerator_access(const string &path, const Loc &loc,
                                 Record *naming) const;
  Variable *lookup_field(Record *record, const string &name,
                         const Loc &loc) const;
  vector<string> function_paths(const string &name, bool nonmember = false,
                                LookupBuffer *buffer = nullptr) const;
  Overloads candidates(const string &name) const;
  bool visible_template(const string &path, unsigned limit = 0,
                        LookupBuffer *buffer = nullptr) const;
  Overloads visible_functions(const string &path, unsigned limit = 0,
                              LookupBuffer *buffer = nullptr) const;
  enum class TemplateLookup { Ordinary, Declarator, Reference };
  // Defaults belong to one attempt at a named call, even if two attempts
  // select the same cached specialization with different written lists.
  using CandidateDefaults =
      std::unordered_map<const Function *, vector<TemplateDefault>>;
  Overloads functions(const string &name, const Args &args, Loc loc,
                      TemplateArguments explicit_list = {},
                      const AssociatedClasses *associated = nullptr,
                      Expr object = nullptr, Ty address_target = nullptr,
                      bool implicit = false, unsigned limit = 0,
                      OverloadProbe *probe = nullptr,
                      TemplateLookup lookup = TemplateLookup::Ordinary,
                      CandidateDefaults *defaults = nullptr);
  bool fixed_type_tokens(size_t first, size_t last, bool deduced = false) const;
  bool fixed_argument(Expr e) const;
  bool fixed_call(const Args &args, TemplateArguments explicit_list) const;
  Overloads argument_lookup(const string &name, const Args &args, Loc loc,
                            TemplateArguments explicit_list = {},
                            Overloads initial = {},
                            OverloadProbe *probe = nullptr,
                            CandidateDefaults *defaults = nullptr,
                            bool expanded_pack = false);
  Overloads free_operators(const string &name, const Args &args, Loc loc);
  void check_redeclaration(const string &name, const Loc &loc) const;
  void declare(Variable *v, bool injected = false);
  void alias(string name, Ty t, Loc loc);
  void declare_alias(const string &name, Ty t, Loc loc, const Args &values);
  void push(bool substatement = false) {
    scopes.emplace_back().substatement = substatement;
  }
  void leave() { scopes.pop_back(); }
  Expr literal(Loc loc, uint64_t n, K k = K::Int) {
    auto result = ctx.literal(loc, ty[k], n);
    // Rewritten comparisons use the integer literal 0, including its
    // null pointer conversion. Folded scalar expressions use Context::literal.
    result->integer_literal = k == K::Int;
    return result;
  }
  Expr empty(Loc loc) { return ctx.make(N::Empty, loc); }
  bool type_start() const;
  bool decl_start(bool parameter = false) const;
  Ty specifiers(Spec &spec, SpecifierUse use = SpecifierUse::Type,
                bool name_only = false, LookupKind kind = LookupKind::Ordinary);
  Ty type_id(bool name_only = false, SpecifierUse use = SpecifierUse::Type);
  Ty enclosed_type(bool cast = false);
  int alignment_specifier(const Loc &loc);
  void windows_declspec(Spec &spec, bool class_head = false,
                        bool dependent = false);
  bool special_member_declspec() const;
  bool starts_member_pointer(size_t offset = 0) const;
  Ty pointer_ops(Ty type);
  Ty member_address_type(const Function &function) const;
  Expr member_address(Loc loc);
  Expr member_address(Ty type, const string &id, Loc loc);
  Expr parse_offsetof(Loc loc);
  Expr member_relationship(Loc loc, bool pair, bool explicit_classes = false);
  enum class FunctionOrder { Call, Reversed, Address };
  std::optional<bool> prefer_function(Function *a, Function *b, size_t count,
                                      FunctionOrder order, string_view &loss);
  Function *select_address(Expr expression, Ty target = nullptr);
  Function *select_signature(const Overloads &selected);
  Expr resolved_address(Expr expression, Function *function);
  bool explicit_address(Expr expression) const;
  Expr undeduced_address(Expr expression);
  Expr bind_member(Expr object, Expr pointer, bool arrow, Loc loc);
  Expr convert_member(Expr value, Ty to, bool explicit_cast);
  std::optional<int> member_delta(Ty from, Ty to,
                                  bool explicit_cast = false) const;
  Ty deduce(Ty pattern, Expr init, const Loc &loc);
  Ty deduce_variable(Ty pattern, Expr &init, bool direct, Ty &replacement,
                     const Loc &loc);
  void check_placeholder(Ty &replacement, Ty pattern, Ty type, const Loc &loc);
  enum class DeclaratorUse { Ordinary, Typedef, Field };
  Declarator declarator(Ty base, bool parameter = false, bool abstract = false,
                        DeclaratorUse use = DeclaratorUse::Ordinary);
  bool parameter_clause(const Template *head = nullptr);
  Vars parameters(bool &variadic, bool type_only = true);
  Ty record(SpecifierUse use);
  Spec member_specifiers();
  bool qualified_special_member(Spec spec, size_t start);
  void conversion_declaration(Spec spec, size_t start);
  bool abbreviated_declaration(const Declarator &d, const Spec &spec,
                               size_t start);
  void skip_ctor_initializers();
  Ty enumeration(SpecifierUse use);
  // Completing a field or base can schedule virtual bodies in another
  // parser. They require the completed enclosing class in both the
  // semantic and the source paths.
  struct ClassBodies {
    Overloads bodies;
    Overloads *&active;
    Overloads *parent = std::exchange(active, &bodies);
    ~ClassBodies() { active = parent; }
    void finish(Parser &parser);
  };
  void finish_record(Ty type, const Loc &loc, bool unnamed, bool define,
                     int alignment);
  void record_body(Record *r);
  void complete_special_members(Record &record);
  void complete_default(Record &record);
  void export_special_members(Record &record);
  void add_field(Record &record, Variable &field);
  bool flexible_member(Ty type) const;
  void set_bit_field_width(Variable &field, Expr width);
  void check_mutable(Ty type, const Loc &loc, bool function = false) const;
  void instantiate_members(const Template &def, const DependentClass &pattern,
                           Record &record);
  void instantiate_nested_types(const Template &def,
                                const DependentClass &pattern, Record &record);
  void instantiate_methods(const Template &def, const DependentClass &pattern,
                           Record &record);
  void instantiate_fields(const Template &def, const DependentClass &pattern,
                          Record &record);
  void instantiate_parameters(Function &f, const Template &def,
                              std::span<const DependentParameter> parameters);
  void instantiate_semantic_body(Function &f, const DelayedBody &saved);
  Args member_prelude(Function *f, const Map<Expr> &init, Expr delegate,
                      const Loc &delegate_loc);
  void initialize_constant(Variable &var, Expr init, bool direct);
  Ty constant_type(const Template &def, const DependentType &pattern,
                   Expr &auto_init, bool direct, Ty &replacement,
                   const Loc &loc);
  bool satisfies_pattern(const Template &def, const DependentValue &constraint,
                         Record *member_owner = nullptr);
  void save_default(Variable *v, DelayedBody saved);
  Tokens capture_initializer(const Loc &loc, bool parameter, bool equal);
  void save_default(Variable *field, bool equal);
  Expr source_location(Ty type, const Loc &loc, string function);
  Expr default_at(Expr init, const Loc &loc, string_view function);
  Expr default_initializer(Variable *v, const DelayedBody *saved = nullptr);
  std::unordered_set<const Variable *> enclosing_locals() const;
  void check_local_class_uses(Expr expr, Ty result, bool body);
  Expr instantiate_default(Variable *v, const Loc &use);
  Expr member_default(Variable *field, const Loc &use = {});
  Expr parameter_default(Variable *parameter, const Loc &use);
  void default_exceptions(Record &record);
  void request_destruction(Record &record, const Loc &loc, bool include_self);
  void require_destructor(Ty type, const Loc &loc, bool check_access = true);
  void base_clause(Record *r);
  Variable *add_base(Record *r, Ty type, const Loc &loc, Access access,
                     bool is_virtual);
  void finish_bases(Record *r);
  Expr base_cast(Expr e, Ty target, int offset);
  Expr dynamic_conversion(Expr e, Ty target, Loc loc);
  Expr type_id_expression(Loc loc);
  Expr uuid_expression(Loc loc);
  void item(bool direct_linkage = false);
  std::optional<string> namespace_target(const string &name,
                                         const Loc &use = {}) const;
  Ty bind_member_qualifier(Record *object, string &name, const Loc &loc,
                           bool as_template = false) const;
  Ty resolve_qualifier(string &name, const Loc &loc) const;
  void namespace_decl(bool inlined);
  void using_decl();
  void import_enumerator(Variable *member, const Loc &loc);
  void note_using(const string &id);
  void parse_static_assert();
  Expr declaration(bool global, bool field = false, bool decision = false,
                   DeclarationAttributes prefix = {},
                   bool direct_linkage = false);
  Tokens binding_names();
  enum class BindingInit { Copy, Direct, List };
  Expr decompose(const Tokens &names, Ty pattern, const Spec &spec, Expr init,
                 bool global, Vars *expanded = nullptr,
                 BindingInit form = BindingInit::Copy);
  Function *function(const Declarator &d, const Spec &spec, bool ctor = false,
                     bool dtor = false, bool block = false);
  void complete_signature(Function *f);
  void finish_function_body(Function *f, const Template *pattern);
  void function_body(Function *f);
  void schedule_member(Function *f, const Loc &loc);
  void require_body(Function *f, const Loc &use);
  void require_transfer_parts(Ty type, bool assignment, const Transfer &plan,
                              const Loc &loc, Expr use);
  Expr statement(bool scoped = false);
  Expr asm_statement(Loc loc);
  Expr try_block(Loc function_try = {});
  Expr throw_expression(Loc loc);
  Expr atomic_expression(Loc loc);
  Expr variable_arguments(Loc loc);
  Expr default_promotion(Expr argument);
  Expr parse_bit_cast(Loc loc);
  Expr compound(bool scope = true);
  Expr for_loop(Loc loc, bool expansion = false);
  struct RangeLoop {
    Expr declarations, condition, step, element;
  };
  RangeLoop range_loop(Expr source, Expr init, const Loc &loc);
  Expr expansion_statement(Loc loc, Expr init, const Spec &spec,
                           const Declarator &d, const Tokens &names);
  Expr condition(Expr &trial, bool integral = false);
  Expr selection(Args &setup, bool integral = false);
  Expr initializer(Ty type, bool direct = false);
  Ty array_bound(Ty type, Expr init, const Loc &loc);
  Expr direct_list(Ty type, Expr value);
  Expr direct_paren(Ty type, Args args, const Loc &loc);
  Expr copy_initialize(Ty type, Expr value, bool list = false);
  Expr initialize_aggregate(Ty type, const Args &args, const Loc &loc,
                            bool parens);
  Expr initialize(Ty type, Expr value, bool list = false);
  Expr braced();
  Expr aggregate_clause(Ty type, const Args &clauses, size_t &consumed);
  bool aggregate_viable(Record &r, Expr list);
  Args list(string_view end, bool trailing = false);
  Expr expression(int minimum = 1);
  Expr conditional_tail(Expr condition, Loc question);
  Expr prefix();
  Expr allocation(Loc loc, bool construct_at, bool global = false);
  Expr allocation_call(Ty type, Loc loc, bool array, bool global,
                       Args arguments, Variable *&bytes);
  bool array_cookie(Ty type, Loc loc);
  Function *usual_deallocation(Ty type, const string &name, bool sized,
                               bool cleanup);
  Function *select_deallocation(Ty type, Loc loc, bool array, bool global,
                                Expr allocation = nullptr,
                                bool cleanup = false);
  void select_virtual_deallocation(Record &record);
  void check_storage_operator(const Function &method);
  Expr storage_operation(Loc loc, bool release);
  Expr arrow_pointer(Expr object, Loc loc);
  bool destructor_name(Ty target, Record *receiver, const Token &id,
                       const MemberId *qualified);
  Expr explicit_destructor(Expr operand, bool arrow, Loc loc,
                           const MemberId *qualified = nullptr);
  Expr destructor_call(Expr operand, Ty written, Ty qualifier, Loc loc,
                       Loc where);
  Expr primary();
  Expr reflect_expression(Loc loc);
  Function *reflect_function(const string &name, Overloads functions,
                             const Loc &loc);
  uint64_t reflect_template_function(const string &name,
                                     TemplateArguments arguments,
                                     const Loc &loc,
                                     const Template *target = nullptr,
                                     SemanticEvent *event = nullptr);
  uint64_t splice();
  Ty splice_type();
  Expr splice_expression(Expr object = nullptr, bool arrow = false,
                         bool address = false);
  Expr reflected_expression(const Reflection &r, const Loc &loc,
                            Expr object = nullptr, bool address_of = false);
  void immediate_block();
  void read_annotation();
  void attach_annotations(const Args &values, Variable *v = nullptr,
                          Function *f = nullptr, Ty t = nullptr,
                          const Template *pattern = nullptr);
  Record &begin_closure(const Loc &loc, string_view identity = {});
  void add_capture(Record &closure, Args &values, const Token &name, Ty type,
                   Expr init);
  Expr lambda_host(const Loc &loc, bool copy);
  void finish_closure(Record &closure);
  Expr lambda();
  Ty lambda_pointer_type(Ty type);
  Expr lambda_pointer(Expr e, Ty dest);
  void template_parameters(Template &def,
                           std::span<const TemplateParam> outer = {});
  Ty template_argument(const TemplateParam &param,
                       bool default_argument = false);
  std::unique_ptr<Parser> parameter_arguments(const string &name,
                                              vector<Tokens> &args,
                                              const Loc &loc) const;
  void invent_parameters(Template &def, size_t body = 0);
  void expand_member_parameters(Template &def);
  void introduce_template_tags(Template &def, size_t body);
  void check_class_template_names(const Template &def,
                                  std::span<const Token> members) const;
  // Available in a complete-class context, including declarations after
  // the definition of an in-class member function.
  struct DefinitionClass {
    enum Kind { Other, TypeName, ScalarType, ScalarValue };
    Map<Kind> names;
    Kind kind(const string &name) const {
      auto it = names.find(name);
      return it == names.end() ? Other : it->second;
    }
    vector<Record *> bases;
    bool unresolved_base = false;
    static bool fundamental(string_view word);
  };
  struct DefinitionBody {
    std::span<const Token> parameters, body, template_head;
  };
  struct DefinitionNested {
    std::span<const Token> head, members;
  };
  struct DefinitionMembers {
    DefinitionClass scope;
    vector<DefinitionBody> functions;
    vector<DefinitionNested> nested;
  };
  void definition_bases(const Template &def, std::span<const Token> head,
                        DefinitionClass &scope) const;
  DefinitionMembers definition_members(const Template &def,
                                       std::span<const Token> head,
                                       std::span<const Token> members) const;
  void check_member_calls(const Template &def,
                          std::span<const Token> members) const;
  void check_member_body(const Template &def, const DefinitionClass &scope,
                         const DefinitionBody &body) const;
  void check_external_member_calls(const Template &primary,
                                   const Template &head, size_t member,
                                   size_t body) const;
  void check_definition_names(const Template &def, const vector<Tokens> &forms,
                              size_t body, bool bindings_only = false,
                              const DefinitionClass *enclosing = nullptr) const;
  const Template *packed_class = nullptr;
  std::span<const Token> member_pattern(size_t first, size_t last) const;
  const vector<string> *pack(const string &name) const;
  void expand_packs(unsigned depth = 0, const Template *pending = nullptr);
  string pack_index(const string &name, Loc loc);
  Expr postfix(Expr value);
  Expr named(string name, Loc loc, Record *naming = nullptr);
  Expr string_value();
  Expr number(const Token &token);
  Expr user_literal(const Token &token, const string &suffix, Args args);
  Expr numeric_literal(const Token &token, size_t suffix, bool floating);
  Expr member(Expr object, string name, Loc loc, bool arrow,
              bool read_arguments = true, Ty conversion = nullptr,
              Ty qualifier = nullptr);
  Expr project(Expr object, Variable *field, Loc loc, Record *through,
               Record *lookup = nullptr);
  Expr overload_operator(const string &op, Expr a, Expr b, Loc loc);
  void declare_comparison(Function *comparison);
  void define_comparisons(Record &record);
  void define_comparison(Record &record, Function &comparison);
  Expr call(Expr callee, Args args, Loc loc,
            const vector<TemplateArgument> *resolved = nullptr);
  Expr invoke(Function *function, Args args, Expr object, Loc loc,
              const BlockFunctions *block = nullptr,
              Record *constructed = nullptr, Record *lookup = nullptr);
  Expr form_call(Function *f, Args args, Expr object, Loc loc,
                 const BlockFunctions *block = nullptr,
                 Record *lookup = nullptr);
  Expr default_initialize(Ty type, const Loc &loc, bool zero = false);
  void prepare_transfer(Ty type, bool assignment, bool rvalue,
                        bool const_source, const Loc &loc, Expr use = nullptr);
  Expr unary(string op, Expr value, Loc loc, bool postfix = false);
  Expr builtin_unary(const string &op, Expr value, Loc loc, bool postfix);
  Expr binary(string op, Expr a, Expr b, Loc loc);
  Expr builtin_binary(const string &op, Expr a, Expr b, Loc loc);
  Expr conditional(Expr cond, Expr yes, Expr no, Loc loc);
  Expr assign(string op, Expr dest, Expr src, Loc loc);
  Expr builtin_assign(const string &op, Expr dest, Expr src, Loc loc);
  void use_function(Expr value, const Loc &loc, bool address_of = false);
  Expr address(Expr value, Loc loc);
  Expr deref(Expr value, Loc loc);
  Expr decay(Expr value);
  enum class Conversion {
    Implicit,
    ConvertedConstant,
    ConstantCondition,
    Explicit,
    StaticCast,
    Condition,
    Direct,
    DirectList,
    CopyList
  };
  Expr construct(Ty type, Args args, Loc loc,
                 Conversion mode = Conversion::Direct);
  void check_narrowing(Ty type, Expr value);
  Expr constant_argument(Ty type, Expr value);
  struct ConversionEvent;
  Expr convert(Expr value, Ty to, Conversion mode = Conversion::Implicit);
  Expr apply_conversion(Expr value, Ty to, Conversion mode,
                        ConversionEvent &trace);
  bool static_reference(Expr value, Ty target);
  Expr named_cast(const Token &op, Expr value, Ty target);
  Expr functional_conversion(Ty type, const Loc &loc, Args args, Expr braces);
  Expr boolean(Expr value) {
    return convert(value, ty[K::Bool], Conversion::Condition);
  }
  // [expr.const] Unlike an ordinary condition, an explicit-specifier
  // or noexcept-specifier needs a converted constant expression.
  bool constant_condition(Expr value) {
    return constant(ctx, convert(value, ty[K::Bool],
                                 Conversion::ConstantCondition)) != 0;
  }
  // Nested tests of a converting constructor admit only standard
  // conversions for its argument ([over.best.ics]).
  enum class IntegralContext { None, Alignment, Switch };
  Function *
  conversion_function(Expr object, Ty target, bool explicit_cast = false,
                      IntegralContext integral = IntegralContext::None);
  Function *direct_conversion(Ty target, const Args &args,
                              const Overloads &constructors);
  Overloads initializer_list_candidates(const string &name, Expr list);
  void restrict_nested_list(Ty type, const Args &items, Overloads &candidates);
  enum class RankUse { Conversion, Candidate, ContextualBool };
  // For a copy or move parameter, remember when its temporary would
  // require an explicit constructor. Only diagnose this after ranking.
  int rank(Expr arg, Ty to, bool user_conversion = true,
           RankUse use = RankUse::Conversion, bool *explicit_copy = nullptr);
  std::partial_ordering compare_conversions(Expr operand, Ty first, int a,
                                            Ty second, int b,
                                            bool compare_category = true,
                                            bool user_conversion = true);
  bool better_standard_conversion(Expr arg, Ty first, Ty second) const;
  enum class OverloadFailure { NoMatch, Ambiguous, Deleted };
  struct Rejection {
    OverloadFailure kind;
    Function *deleted = nullptr;
    bool explicit_copy = false;
  };
  using Selection = std::expected<Function *, Rejection>;
  Overloads conversion_candidates(Expr object, Ty target, bool explicit_cast,
                                  IntegralContext integral);
  Selection select_conversion(Expr object, Ty target,
                              bool explicit_cast = false,
                              IntegralContext integral = IntegralContext::None);
  Selection select_initialization(Expr source, Ty target, bool direct = false,
                                  bool *has_constructors = nullptr);
  string unevaluated_string();
  struct OperatorCandidates {
    Overloads forward, reverse;
    Function *logical = nullptr;
    bool rewritten = false, reversed = false;
  };
  Selection best_overload(const Overloads &set, const Args &args, Expr object,
                          bool user_conversion = true,
                          OperatorCandidates *operators = nullptr,
                          Ty conversion_target = nullptr,
                          const BlockFunctions *block = nullptr,
                          OverloadProbe *probe = nullptr);
  bool rewrite_target(Function *function, Expr object, const Loc &loc);
  void modifiable(Expr value, Loc loc);
  Function *resolve(const Overloads &set, const Args &args, Expr object,
                    Loc loc, string name, const BlockFunctions *block = nullptr,
                    OverloadProbe *probe = nullptr);
  void template_decl(bool external = false,
                     DeclarationAttributes prefix_attrs = {});
  void finish_template_declaration(Template &def, size_t prefix,
                                   unsigned heads);
  void register_explicit_specialization(Template &def, unsigned heads);
  void register_explicit_member_class(Template &def, const string &name,
                                      unsigned heads, size_t qualifier,
                                      size_t qualifier_size);
  bool encloses_namespace(string_view target_scope) const;
  unsigned enclosing_template_heads(const Record *record) const;
  void instantiate_record(Instantiation kind, Loc loc);
  void instantiate_variable(const Template &written, Instantiation kind);
  void instantiate_definition(Function &target, Instantiation kind, Loc loc);
  Instantiation written_instantiation = Instantiation::Implicit;
  bool written_qualified = false;
  bool unqualified_instantiation_lookup() const {
    return ctx.opt.dialect.year == 20 && !written_qualified &&
           written_instantiation != Instantiation::Implicit;
  }
  const Template *written_specialization = nullptr;
  unsigned specialization_heads = 0;
  void specialize_static(const string &name, const Loc &loc);
  Function *friend_target(const Function &current, const Declarator &d);
  Function *specialization_target(const Function &current,
                                  const Template &declaration);
  bool external_member = false;
  // A static data initializer is not a complete-class context. Retain
  // its declaration point even when we parse it after completing the class.
  const Variable *static_initializer = nullptr;
  const Variable *namespace_initializer = nullptr;
  // [temp.dep.candidate] Only ordinary namespace lookup is limited to
  // the definition context. ADL also searches at instantiation.
  unsigned semantic_epoch = 0;
  unsigned definition_epoch() const {
    if (tokens.empty())
      return semantic_epoch;
    // An elaborated type can introduce a namespace binding partway
    // through a pattern. Substituted tokens can lack a lookup point.
    auto first = tokens.front().lookup_epoch;
    if (first && pos) {
      auto current = peek().lookup_epoch;
      if (!current && pos <= tokens.size())
        current = tokens[pos - 1].lookup_epoch;
      if (current > first)
        return current;
    }
    return first;
  }
  SemanticContext semantic_context() const {
    return {ctx.declarations,       definition_epoch(),
            ctx.declarations.epoch, ctx.modules ? &*ctx.modules : nullptr,
            module_prefix(),        peek().loc.file};
  }
  bool later_member(const auto *item) const {
    return static_initializer && item &&
           item->owner == static_initializer->owner &&
           item->declared_at > static_initializer->declared_at;
  }
  bool member_definition(const Template &head, size_t prefix,
                         bool abbreviated_member, size_t body);
  void register_class_members(const Template &def, Ty type);
  Variable *require_static(Variable *data, const Loc &use);
  void define_member(const MemberDefinition &definition, Ty type,
                     Scope binding);
  bool merge_redeclaration(Template &def,
                           const vector<Template *> &declarations);
  void expand_signature(const Template &def);
  bool eligible(Function *method);
  bool is_noexcept(Function *method);
  Tokens requires_clause();
  bool concept_name(const string &name) const;
  Tokens applied_constraint(Tokens prefix, Tokens arg, bool pack);
  Tokens applied_constraint(Tokens prefix, const Token &param, bool pack);
  Ty placeholder_argument(Ty pattern, Ty type);
  void constrain_deduction(const Tokens &prefix, Ty pattern, Ty type, Loc loc);
  static void add_constraint(Template &def, Tokens predicate);
  bool satisfies(const Template &def, string_view key);
  bool check_constraint(const Template *pattern, string_view key);
  bool constraint_expression(const Tokens &source);
  Tokens member_variables(const Template &def, Tokens tokens,
                          const NormalizedArguments &args,
                          unsigned depth) const;
  Tokens value_operands(const Template &def, Tokens tokens,
                        const NormalizedArguments &args, unsigned depth,
                        bool project) const;
  bool more_constrained(const Template &a, const Template &b,
                        bool strict = true) const;
  Expr requires_expression();
  bool requirements();
  bool can_throw(Expr e) const;
  struct FunctionDeduction {
    bool call;
    string_view rejection = "deduction";
    SemanticEvent *trace = nullptr;
    vector<TemplateDefault> *defaults = nullptr;
  };
  string bind(const Template &def, TemplateArguments args,
              const Args &call_args, Loc loc, const Parser &use,
              Ty address_target = nullptr, FunctionDeduction *state = nullptr);
  Ty template_type(string name, Loc loc, bool name_only = false,
                   LookupKind kind = LookupKind::Ordinary);
  Ty name_class(const Template &def, const string &key, Loc loc);
  void complete_class(Ty type, const Loc &loc) const;
  std::optional<std::pair<const Template *, Scope>>
  select_specialization(const Template &primary,
                        const TemplateInstance &instance, const string &key,
                        Loc loc);
  void name_instance(const Template &def, const string &key);
  Ty instantiate_class(const Template &def, const string &key, Loc loc);
  Ty deduce_class(Ty placeholder, Expr init, Loc loc, bool copy = false);
  bool deduction_guide();
  Expr template_variable(Template &def, Loc loc, const string &bound = {});
  Expr apply_variable(const Template &def, Loc loc, TemplateArguments args,
                      const Parser &use, unsigned site,
                      TemplateInstance *instance = nullptr,
                      bool completing = false,
                      Instantiation kind = Instantiation::Implicit);
  Ty decltype_specifier(bool *dependent = nullptr);
  size_t following_scope(size_t first) const;
  bool followed_by_scope() const { return following_scope(0) != 0; }
  Ty transform();
  Expr trait();
  vector<Tokens> template_args();
  bool fixed_explicit(const Template &def) const;
  void instantiate_function(const Template &def);
  void instantiate_semantic_function(const Template &def);
  Overloads specialize(const string &name, TemplateArguments explicit_args,
                       const Args &args, Loc loc,
                       const AssociatedClasses *associated = nullptr,
                       Expr object = nullptr, Ty address_target = nullptr,
                       bool implicit = false, unsigned limit = 0,
                       OverloadProbe *probe = nullptr,
                       TemplateLookup lookup = TemplateLookup::Ordinary,
                       CandidateDefaults *defaults = nullptr,
                       ReflectedFunctions *reflected = nullptr);

public:
  Record *access_owner() const { return friend_class ? friend_class : owner; }
  Function *access_function() const { return fn; }
  bool access_exempt() const {
    return specialization_declarator || unrelated_access;
  }
  bool ignores_access() const { return unrelated_access; }
  bool permits_member(Record *declaring, Access access) const {
    return accessible(declaring, access);
  }
  void set_access_context(const Template &def, bool unrelated = false) {
    owner = def.friend_class ? def.friend_class : def.owner;
    unrelated_access = unrelated;
  }
  static Result<size_t> checked_pack_index(Context &ctx, Expr index,
                                           size_t count, const Loc &loc,
                                           const Parser *access);
  static bool parse_template_head(Context &ctx, const Template &def,
                                  std::span<const Token> tokens,
                                  Template &inner_def, size_t &consumed);
  Parser(Context &c, Tokens tokens);
  void translation_unit();
  // Constant evaluation may need an implicit specialization which an
  // earlier runtime use queued for the end of the translation unit.
  void require_constant_body(Function &function) {
    require_body(&function, function.loc);
  }
  void enclosing_mappings(const Template &def, NormalizedArguments &args,
                          std::span<const Token> signature = {}) const;
  Tokens
  normalize_template_type(const Template &def, Tokens tokens,
                          unsigned depth = 0,
                          const NormalizedArguments *mapped = nullptr) const;
};
} // namespace cf::front
