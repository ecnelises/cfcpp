#pragma once
#include "front/ast.hpp"
#include <algorithm>
#include <variant>

namespace cf::front {
void emit_tables(Context &ctx, ir::Module &module, bool eval);
void emit_rtti(Context &ctx, ir::Module &module, bool eval);
void emit_exceptions(Context &ctx, ir::Module &module, bool eval);
void attach_stacktrace(const Context &ctx, ir::Module &module);
ir::Op unary_operation(string_view op);
ir::Op operation(const string &op);
bool needs_destruction(Ty type);
inline bool use_atexit(const CompileRequest &opt) {
  return opt.target.arch == Target::VM ||
         (!opt.freestanding && !opt.nostdlib && !opt.cross_linux &&
          opt.target.arch != Target::Wasm64);
}
inline bool use_sdk_tls(const CompileRequest &opt) {
  return opt.target.windows_x64() && opt.target.abi == Target::MSVC &&
         use_atexit(opt) && opt.windows_sdk;
}
bool const_object(Ty type);
ir::Data static_storage(const Variable &var);

// [dcl.init] Start with zero bytes, then install nonzero scalar nulls
// in subobjects. Share the walk between static storage and generated
// initialization. Repeating the first array element by doubling keeps
// the IR small even for large bounds.
template <class Fill, class Copy>
bool zero_member_pointers(Ty type, bool as_base, int at, const Fill &fill,
                          const Copy &copy) {
  if (type->ms_data_member() ||
      (type->array() && type->elem->ms_data_member())) {
    if (type->size() > 0)
      fill(at, type->size());
    return true;
  }
  if (type->array()) {
    if (!type->count ||
        !zero_member_pointers(type->elem, false, at, fill, copy))
      return false;
    for (int n = type->elem->size(); n > 0 && n < type->size();) {
      int bytes = std::min(n, type->size() - n);
      copy(at + n, at, bytes);
      n += bytes;
    }
    return true;
  }
  if (!type->object())
    return false;
  bool found = false;
  for (auto field : type->record->fields) {
    if (as_base && field->is_virtual_base)
      continue;
    found |= zero_member_pointers(field->type, field->is_base,
                                  at + field->offset, fill, copy);
    if (type->record->is_union)
      break;
  }
  return found;
}
bool has_mutable(Ty type);
string mutable_mask(Ty type, const ir::Data *image = nullptr);
bool discarded_read(Expr e);
bool transfer_byte(Ty type);
// Each possible complete object has stable storage, but the reference
// declaration owns initialization, guard publication and cleanup.
using StaticTemporaries =
    std::unordered_map<const Variable *, vector<Variable>>;
struct Lower {
  StaticTemporaries *static_temporaries = nullptr;
  // One default member initializer can be reused at several aggregate
  // positions. Each evaluation needs its own complete object.
  std::unordered_map<Expr, Vars> binding_owners;
  Variable *static_owner(Expr e);
  int bind_reference(Expr e);
  void commit_binding(size_t start);
  int owner_address(const Variable &owner);
  void register_finalizer(Variable &v);
  Context &ctx;
  ir::Module &module;
  bool eval, checked;
  bool base_subobject = false;
  Expr destructor_body = nullptr;
  Function *source = nullptr;
  // Optional direct dependencies for constant evaluation. The ordinary
  // translation-unit path resolves calls by their linkage names.
  Overloads *direct_callees = nullptr;
  ir::Function &out;
  ir::Builder b;
  int result_address = 0, object = 0;
  size_t parameters_end = 0;
  void preconditions();
  void postconditions(int result);
  void normal_return(int result, const Loc &loc);
  void function_body(Function &f);
  int bind_parameters(Function &f);
  void contract(Expr e);
  void violation(Expr e, bool exception);
  std::unordered_map<Variable *, int> initializer_objects;
  std::unordered_map<Variable *, int> locals;
  std::unordered_map<Record *, bool> union_storage;
  bool contains_union(Ty type);
  void track_object(int address, Ty type);
  void bind_reflection(Variable *v);
  std::unordered_map<Expr, int> bound;
  // A glvalue conditional may select between different fields or
  // between a field and an ordinary object of the same type.
  struct BitChoice {
    int slot = 0;
    Vars choices;
  };
  std::unordered_map<int, BitChoice> selected_bits;
  std::unordered_map<Variable *, unsigned> bit_tags;
  unsigned bit_tag(Variable *field);
  void remember_bits(BitChoice &choice, int address, Variable *field);
  int access_bits(int p, Ty t, const BitChoice &choice,
                  std::optional<int> write);
  struct Lifetime {
    int address;
    Ty type;
    Expr origin = nullptr;
    bool conditional = false;
    int previous_handler = 0;
    uint32_t range_site = 0;
    bool members = false;
    // Permanent backing storage survives a failed initialization. Only
    // the constructed object in it is subject to exception cleanup.
    Variable *static_object = nullptr;
  };
  vector<Lifetime> live, temps;
  // A cleanup can itself exit by throwing. On that edge, only the prefix
  // that has not started destruction remains eligible for unwinding.
  std::optional<size_t> live_limit, temp_limit;
  bool unwinding = false;
  int begin_destruction(Ty type, bool protected_body = false);
  void destroy_members(int p, Ty type, int pending, bool as_base);
  void destroy_parts(int p, Ty type, int pending, bool as_base = false);
  void defer_exception(int pending);
  void finish_destruction(int pending);
  void terminate_exception(int frame);
  void end_lifetime(Lifetime lifetime);
  void finish_temps(size_t keep = 0);
  void extend(Expr expr, size_t start, bool bind = true);
  int full_expression(Expr expr);
  struct Destination {
    int label;
    size_t keep;
    bool constructor_handler = false;
  };
  vector<Destination> exits, next, handlers;
  struct Subobject {
    int address;
    Ty type;
    bool as_base = false;
  };
  vector<Subobject> constructing;
  vector<int> partial_exceptions;
  struct Allocation {
    int storage, address;
    Ty type;
    bool array, placement;
    int constructed, bytes;
    Function *deallocate = nullptr;
    vector<int> arguments;
    bool custom_placement = false;
  };
  // Keep the order of completion relative to temporaries, including an
  // allocation inside a subobject initializer or the result of a return.
  struct Rollback {
    size_t temporaries;
    std::variant<Subobject, Allocation> action = Subobject{0, nullptr, false};
  };
  vector<Rollback> rollback;
  void completed_part(int address, Ty type, bool as_base = false);
  int new_expression(Expr e);
  int delete_expression(Expr e);
  void destroy_array(int address, Ty type, int count);
  void init_elements(int address, Ty type, uint64_t count, Expr repeated,
                     Expr binding = nullptr);
  void discard_allocation(const Allocation &allocation);
  void release_storage(Function *function, int storage, Ty type, int bytes,
                       bool array);
  int initializing_guard = 0;
  void publish_guard(bool complete);
  void exception_point(ExceptionAction action, string_view type = {},
                       const Loc &loc = {});
  int exception_state();
  int exception_operation(Expr e);
  int atomic_expression(Expr e);
  int string_operation(Expr e);
  std::optional<int> windows_atomic(string_view symbol, Ty result,
                                    const Types &params,
                                    const vector<int> &args);
  std::optional<int> windows_vector(string_view name, Ty result,
                                    const Types &params,
                                    const vector<int> &args);
  int variable_arguments(Expr e);
  void try_block(Expr e);
  void throw_expression(Expr e);
  void throw_object(Ty type, Expr operand, Loc loc);
  void throw_standard(string name, Loc loc);
  void propagate(int frame);
  void check_exception();
  void end_handler(int frame, int previous);
  void release_exception(int frame);
  // Multiple entries share frame storage. On the checked VM the slot
  // holds a pointer to the current incarnation of the object instead.
  std::unordered_map<Variable *, int> jump_slots;
  std::unordered_map<Expr, size_t> jump_depth;
  void prepare_jumps(Function &f);
  void transfer_control(Expr e);
  std::unordered_map<Expr, int> cases;
  Map<int> labels;
  std::unordered_set<string> defined;
  Lower(Context &c, ir::Module &m, bool evaluate = false)
      : ctx(c), module(m), eval(evaluate), checked(m.target.arch == Target::VM),
        out(m.functions.emplace_back()), b{out} {}
  Lower(Context &c, ir::Module &m, StaticTemporaries &owners) : Lower(c, m) {
    static_temporaries = &owners;
  }
  void function(Function &f, bool as_base = false);
  struct Suspension {
    int resume, cancel;
  };
  struct CoroutineState {
    int frame = 0, action = 0, promise = 0;
    int final = 0, release = 0, size_offset = 0;
    int exceptional_final = 0;
    size_t keep = 0;
    vector<Suspension> points;
    std::unordered_set<int> transient;
    bool handle_initial = false;
  } coroutine;
  void outline_coroutine(Function &f);
  void coroutine_return(Expr e);
  int await_expression(Expr e, bool address, int destination = 0);
  void free_coroutine();
  void statement(Expr e);
  void discard(Expr e);
  int value(Expr e);
  int member_value(Expr e);
  int member_adjust(int value, Ty from, Ty type, int64_t delta);
  int member_present(int value, Ty type);
  int member_encoding(int value, Ty type);
  int member_relation(Expr e);
  int member_equal(int lhs, int rhs, Ty type, bool negate);
  int member_place(Expr e);
  std::pair<int, int> member_callee(Expr e);
  int place(Expr e);
  int union_field(int p, Variable *field, bool initialize = false);
  void activate_assignment(int dest, Expr lhs);
  int variable(Variable *var);
  int cast(int v, ir::Type from, ir::Type to);
  int load(int p, Ty t, Variable *bits = nullptr);
  void store(int p, int v, Ty t, Variable *bits = nullptr);
  int load_bits(int p, Ty t, Variable *field);
  void store_bits(int p, int value, Ty t, Variable *field);
  int offset(int p, int64_t n);
  int packed(int p, int alignment);
  int field_address(int p, const Variable *field);
  int binary(Expr e);
  int binary_operation(Expr e, int lhs, int rhs);
  int select(Expr e, bool address, int destination = 0);
  struct InheritedCall {
    Expr expression;
    vector<int> arguments;
  };
  InheritedCall *inherited_call = nullptr;
  unsigned call_arguments(Expr e, Ty signature, size_t first, vector<int> &args,
                          bool indirect = false, int *receiver = nullptr);
  string constructor_entry(const Function &f, bool as_base, vector<int> &args);
  int call(Expr e, int destination = 0, vector<int> *arguments = nullptr,
           bool as_base = false);
  int external(const string &symbol, ir::Type t, vector<int> args);
  void init(int p, Ty type, Expr e, bool as_base = false);
  void init_field(int base, int dest, Variable *field, Expr e);
  void transfer(int dest, int src, Ty type, bool assignment, bool rvalue,
                bool const_source, bool as_base = false, Expr use = nullptr);
  void destroy(int p, Ty type, bool as_base = false);
  void link_bases(int p, Record *r);
  void zero_base(int p, Record *r);
  int vbtable_address(int field, int slot, Ty type = nullptr);
  int subobject_address(int p, const Record *source, int delta,
                        const Record *target = nullptr);
  int virtual_address(int p, int table, int adjustment = 0);
  int dynamic_target(int p, Ty type);
  int base_bounds(int p, Ty type);
  void set_dynamic_type(int p, Record *r);
  int adjust_pointer(int pointer, int64_t adjustment, const Record *source,
                     const Record *target = nullptr);
  int base_conversion(Expr e, int address);
  int dynamic_conversion(Expr e);
  void cleanup(size_t keep);
  void declare(Variable *v);
  void global(Variable &v);
  void globals(const Vars &vars);
  void thread_init(const Vars &vars);
  void thread_exit(Variable &v);
  void finalizer(Variable &v);
  void finalize_all();
  void switch_statement(Expr e);
  void loop(Expr e);
  int allocate(Ty t, int alignment = 0);
  void protect(int address, Ty type);
  void guard(int reason, Loc loc);
  void check_sequencing(Expr a, Expr other, const Loc &loc);
};
} // namespace cf::front
