#pragma once
#include "base/lifetime.hpp"
#include "base/observe.hpp"
#include "base/services.hpp"
#include "ir/byte_state.hpp"
#include "ir/choices.hpp"
#include "ir/ir.hpp"
#include <algorithm>
#include <compare>
#include <deque>
#include <functional>
#include <map>
#include <memory>
#include <set>
#include <span>

namespace cf::ir {
// A constant pointer can designate an element of an enclosing array.
// Offsets are relative to the object whose layout the frontend inspects.
struct ObjectRange {
  size_t first, size;
  int base_stride = 0;
};

// A constant evaluation owns one VM and one root frame. A frontend
// observer can request a bounded prefix of calls below that frame.
struct EvaluationCalls {
  struct Entry {
    Loc location;
    string function;
    unsigned depth;
    uint64_t step, returned = 0;
  };
  static constexpr unsigned limit = 32;
  unsigned total = 0, max_depth = 0;
  vector<Entry> entries;
  LifetimeTrace exceptions{limit};
};

// A pointer's numeric representation travels separately from the allocation
// and subobject it designates. No source address is ever a host pointer.
class VM {
  // Intern paths by offset and member, independently of an allocation.
  // This keeps pointer arithmetic and repeated projections comparable.
  struct MemberPath {
    size_t parent, at;
    string_view type;
    int extent, index;
    bool subobject;
    std::strong_ordering operator<=>(const MemberPath &) const;
  };
  std::map<MemberPath, size_t> path_ids;
  vector<MemberPath> paths{MemberPath{}};
  size_t intern(MemberPath path);
  // Keep type identifiers that do not live in the IR (published
  // pointer types and materialized results) for the entire evaluation.
  std::set<string, std::less<>> stored_types;
  struct Provenance {
    uint64_t owner = 0, lo = 0, hi = 0;
    size_t path = 0;
    uint64_t allocation = 0;
    // Width of a zero character at the end of an exposed string buffer.
    // The library's private capacity pointers keep the original bounds.
    uint8_t terminator = 0;
    bool subobject = false;
    // Ordinary access through a packed member can require less than
    // the type's natural alignment, even through a nested subobject.
    uint8_t packing = 0;
    // Zero is a storage pointer without a tracked complete object.
    uint32_t incarnation = 0;
    const string *erased_type = nullptr;
    int base_stride = 0;
    bool empty_base() const { return base_stride && lo == hi; }
    bool past_base(uint64_t address) const {
      return base_stride && address - lo == uint64_t(base_stride);
    }
    bool operator==(const Provenance &) const = default;
  };
  enum Storage { Static, Automatic, Heap, ScalarNew, ArrayNew, Allocator };
  using ByteState = byte_state::State;
  using enum byte_state::State;
  static constexpr char inactive_bytes[]{Inactive, InactiveMember, Retained, 0};
  static constexpr char inactive_elements[]{Inactive, Retained, 0};
  struct Value {
    uint64_t bits = 0;
    Provenance origin;
    Type type = Void;
    ByteState state = Initialized;
    Value() = default;
    Value(uint64_t n) : bits(n) {}
    Value(uint64_t n, Provenance p) : bits(n), origin(p) {}
    size_t alignment(size_t natural) const {
      return origin.packing ? std::min<size_t>(origin.packing, natural)
                            : natural;
    }
  };
  struct Region {
    string bytes, initialized;
    bool writable;
    Storage storage;
    ByteState initial = Uninitialized;
    uint64_t last_write = 0;
    string mutable_bits;
    // During hypothetical destruction, only non-mutable subobjects have
    // lifetimes starting within the evaluation.
    bool constant_destruction = false;
    size_t new_alignment = 0;
    struct NewObject {
      size_t size;
      string_view type;
      bool array;
    };
    // An allocation function can serve many new-expressions from one
    // region, including suballocations in a user-defined arena.
    std::map<size_t, vector<NewObject>> new_objects;
    std::map<size_t, NewObject> allocator_blocks;
    std::map<size_t, Provenance> pointers;
    // Store masks only for mixed bytes. Bits in neither mask are erroneous.
    struct BitState {
      uint8_t known, indeterminate;
    };
    std::map<size_t, BitState> partial;
    BitState bit_state(size_t at) const;
    void write_bits(size_t at, uint8_t mask, ByteState state);
    void forget(size_t at, size_t size);
    struct Placement {
      size_t size;
      string_view type;
    };
    // Byte states still reject accesses to destroyed members. Track their
    // enclosing placement objects independently, even at the same offset.
    std::map<size_t, vector<Placement>> active;
    // A single object spanning its region needs no interval index.
    // Distinct complete objects in a storage buffer have disjoint ranges
    // and share the region's monotonically increasing generation counter.
    struct Complete {
      string_view type;
      uint32_t incarnation = 0;
      bool immutable = false, live = false;
      size_t start = 0, end = 0;
    } complete;
    // Intervals are disjoint within a storage provider. The first key
    // identifies the enclosing generation, or zero for the allocation.
    using Intervals = std::map<std::pair<uint32_t, size_t>, Complete>;
    std::unique_ptr<Intervals> intervals;
    uint32_t last_incarnation = 0;
    Complete *complete_at(size_t offset, uint32_t parent = 0);
    string_view array_element;
    size_t stride = 0;
    struct ActiveMember {
      int extent, index;
    };
    using UnionKey = std::pair<size_t, string_view>;
    std::map<UnionKey, ActiveMember> unions;
    // P2280 supplies an object identity but does not assert a distinct
    // address for every reference used by a constant evaluation.
    bool unknown_binding = false;
    bool unknown_bound = false;
    bool enclosing_local = false;
    void begin_object(size_t at, size_t size, string_view type);
    bool end_object(size_t at, size_t size, string_view type);
  };
  const Module &mod;
  const GuestServices &services;
  bool strict, checked;
  bool observes_environment = false;
  Loc loc;
  // All guest threads share the address space and instruction budget. A
  // call can yield without retaining a recursive invocation on the host.
  struct Plan {
    vector<Type> types;
    std::unordered_map<int, int> labels;
  };
  struct CallFrame {
    const Function *function;
    const Plan *plan;
    vector<Value> args, values;
    vector<uint64_t> slots;
    const vector<string> *variadic_types;
    Value argument_block;
    uint64_t frame_address = 0;
    int destination;
    uint64_t serial;
    size_t pc = 0;
    ArgumentOrder order;
    bool started_list = false;
    bool saved_context = false;
    int signal = 0;
    bool pending = false, aborting = false;
    unsigned char observed_call = 0;
    vector<std::pair<uint64_t, Value>> bindings;
  };
  // Runtime calls can reach several disjoint pieces of guest storage.
  // Preserve the guest call site for exactly the accesses they perform.
  struct Service {
    const Inst *instruction = nullptr;
    string_view name;
    uint64_t thread = 0;
  };
  struct ServiceScope {
    Service &site;
    Service previous;
    ServiceScope(Service &target, Service next)
        : site(target), previous(target) {
      site = next;
    }
    ~ServiceScope() { site = previous; }
  };
  Service service;
  void service_access(uint64_t address, size_t bytes, bool write,
                      LifetimeEffect effect = LifetimeEffect::None) {
    if (service.instruction)
      race_detector()->access(*service.instruction, steps, service.thread,
                              address, bytes, write, MemoryOrder::SeqCst,
                              service.name, effect);
  }
  struct Thread {
    uint64_t id = 1;
    uint64_t environment = 0;
    std::deque<CallFrame> calls;
    vector<std::pair<Loc, string>> trace;
    std::unordered_map<string, uint64_t> locals;
    Value result, exception_state, error_buffer, join_result;
    Service join_site;
    Loc blocked_at;
    uint64_t waiting_for = 0, joined_by = 0, wake = 0, wait_address = 0;
    bool detached = false, finished = false, finalizing = false;
  };
  std::map<uint64_t, Thread> threads;
  struct Continuation {
    uint64_t serial, generation, watermark;
    size_t depth, pc;
    int result;
  };
  uint64_t generation = 0;
  std::map<uint64_t, Continuation> continuations;
  void save_context(Value buffer, int result);
  void restore_context(Value buffer, int value);
  void leave_frame(bool jumping);
  std::map<int, Value> handlers;
  int abort_signal() const;
  bool valid_signal(int number) const;
  Value install_handler(int number, Value handler);
  int deliver_signal(int number, bool aborting);
  Thread *current = nullptr;
  std::unordered_map<const Function *, Plan> plans;
  uint64_t next_thread = 2, next_serial = 1, slice = UINT64_MAX;
  uint64_t time_offset = 0;
  uint64_t template_data(const Data &d);
  std::deque<Data> published;
  std::deque<Function> published_functions;
  string export_object(Value object, Data &dest);
  void relocate(const Data &d, uint64_t address);
  void enter(Thread &thread, const Function &function, vector<Value> args,
             int destination = 0, const vector<string> *types = nullptr);
  void observe_exception(const Function &f, const Inst &x, const Value &a,
                         const Value &b);
  void execute_frame();
  std::optional<uint64_t> floating_operation(Op op, Type from, Type to,
                                             uint64_t a, uint64_t b);
  string_view switch_reason = "quantum";
  RaceDetector *race_detector() const {
    return choices && choices->options.threads() ? &choices->detector : nullptr;
  }
  void pause_thread(string_view reason);
  void schedule();
  void finish_thread();
  void join_result(Thread &thread, Value value);
  std::optional<Value> thread_call(const string &name,
                                   const vector<Value> &args);
  std::unordered_map<string, const Function *> fns;
  std::unordered_map<string, uint64_t> addresses;
  std::unordered_map<uint64_t, const Function *> indirect;
  vector<const Function *> exit_handlers, quick_exit_handlers;
  uint64_t bind_function(const Function &function);
  std::map<uint64_t, Region> memory;
  Value materialized{};
  void check_allocations() const;
  uint32_t rand_state = 1;
  uint64_t next = 0x10000, used = 0, registers = 0;
  size_t library_caller(const Thread &thread) const;
  const Loc &observation_location() const;
  [[noreturn]] void error(string message, string code = "E.vm") const;
  [[noreturn]] void ub(string reason, string message) const;
  Value alloc(size_t n, Storage storage, bool initialized = false,
              bool writable = true, size_t alignment = 16);
  Value pointer(uint64_t addr) const;
  void check_position(Value p);
  void release(uint64_t p);
  std::pair<Region *, size_t> resolve(Value p, size_t n, bool writing = false,
                                      size_t alignment = 1,
                                      bool storage_only = false,
                                      int bit_end = 0, int bit_begin = 0);
  Value project(Value p, const Inst &inst, uint64_t index);
  enum class PlacementKind { Complete, Member, Storage };
  PlacementKind classify_placement(const Region::Complete &object, size_t start,
                                   size_t n, string_view type) const;
  void begin_complete(Region &region, Value &p, size_t n, string_view type,
                      bool immutable, LifetimeTrace::Action action);
  void check_incarnation(Region &region, Value p, size_t n) const;
  Value launder(Value p, size_t n, size_t alignment, string_view type);
  bool matches_erased_type(Value p, string_view type) const;
  bool within_lifetime(Value p, uint64_t n);
  std::optional<Value> downcast(Value p, string_view type, uint64_t delta,
                                bool allow_end = false);
  bool can_designate(string_view actual, string_view requested) const;
  bool array_element(const Region &region, Value p, size_t n,
                     string_view type) const;
  void activate(Value p, size_t count, bool explicit_init);
  void check_members(const Region &r, Value p, size_t n, bool writing,
                     int bit_end = 0) const;
  void forget_members(Region &r, Value p, size_t size);
  void copy_members(Region &dst, Value a, const Region &src, Value b, size_t n);
  [[noreturn]] void uninitialized(char state);
  Value bit_access(Value p, Type type, int shift, int width,
                   std::optional<Value> write, bool vol, bool transfer = false);
  string read_bytes(Value p, size_t n);
  void check_terminator(Value p, string_view bytes) const;
  void put(Value p, string_view bytes, Provenance origin, bool vol = false);
  static string pack(uint64_t value, int size);
  uint64_t unpack(Value p, int size);
  struct ArgumentSequence {
    const vector<Value> *actual;
    const vector<string> *types;
    size_t first;
  };
  std::unordered_map<uint64_t, ArgumentSequence> sequences;
  std::unordered_map<uint64_t, uint64_t> active_lists;
  // Suspended frames retain independently tracked automatic objects.
  struct CoroutineFrame {
    uint64_t limit;
    std::unordered_map<uint64_t, uint64_t> objects;
  };
  std::map<uint64_t, CoroutineFrame> coroutine_frames;
  // A resource can subdivide a parent allocation. Equal addresses returned
  // on two occasions must not give a stale pointer a new lifetime.
  struct ResourceAllocation {
    Value resource, backing;
    uint64_t size, alignment;
  };
  uint64_t next_allocation = 1;
  std::unordered_map<uint64_t, ResourceAllocation> resource_allocations;
  Value memory_resource(string_view name, const vector<Value> &args);
  void check_allocation(uint64_t allocation) const;
  Value cursor(Value list);
  Value next_argument(Value list, Type type, string_view spelling,
                      bool string_input);
  Value invoke(const string &name, vector<Value> args);
  void copy(Value dest, Value source, size_t n, bool aggregate = false,
            string_view copy_name = {});
  string cstring(Value p, size_t max = SIZE_MAX);
  struct File {
    enum Kind : unsigned {
      Directory = 0040000,
      Regular = 0100000,
      Link = 0120000
    };
    string data;
    uint64_t inode = 0;
    int64_t modified = 0;
    unsigned mode = Regular | 0644;
    unsigned links = 0;
    Kind kind() const { return Kind(mode & 0170000); }
  };
  using FilePtr = std::shared_ptr<File>;
  struct Stream {
    int standard = -1;
    FilePtr file;
    uint64_t position = 0;
    int pushed = -1;
    // Keep the next backing byte separate from a pending pushed byte.
    // ungetc is permitted even at the beginning of the input.
    uint64_t tell() const { return position - (position && pushed >= 0); }
    bool readable = false, writable = false, append = false, eof = false,
         error = false, reading = false, writing = false, touched = false;
  };
  std::unordered_map<string, Value> zone_names;
  std::optional<Value> time_call(const string &name, const vector<Value> &args);
  Value standard_streams[3], temporary_name;
  size_t file_bytes = 0;
  unsigned temporary_counter = 0;
  std::unordered_map<uint64_t, Stream> streams;
  // These are guest errno values from the VM branch of <cerrno>. Host
  // macros (in particular ELOOP and ENOTEMPTY on Darwin) can differ.
  struct FileError {
    enum Code {
      NotPermitted = 1,
      Missing = 2,
      BadDescriptor = 9,
      Denied = 13,
      Busy = 16,
      Exists = 17,
      NotDirectory = 20,
      IsDirectory = 21,
      Invalid = 22,
      Range = 34,
      NameTooLong = 36,
      NotEmpty = 39,
      Loop = 40,
      Unsupported = 95
    } number;
  };
  struct Directory {
    string path, previous;
    uint64_t inode;
    Value entry;
  };
  uint64_t next_inode = 1;
  string working_directory = "/";
  std::map<string, FilePtr> files;
  std::unordered_map<uint64_t, Directory> directories;
  int64_t file_time() const;
  void file_space(size_t increase) const;
  void init_files();
  File &writable_parent(const string &path);
  string file_path(string path, bool follow = true, bool missing = false);
  FilePtr create_file(const string &path, unsigned mode, string data = {});
  FilePtr open_file(string path, bool create, bool exclusive, bool read,
                    bool write);
  void remove_file(const string &path);
  void rename_file(const string &from, const string &to);
  std::optional<Value> file_call(const string &name, const vector<Value> &args);
  Value standard_stream(int id);
  void file_error(int number);
  void drop_file(const FilePtr &file);
  void stream_read(Stream &file);
  Stream &stream(Value handle);
  string &contents(Stream &file);
  bool stream_write(Stream &file, string_view bytes);
  int stream_get(Stream &file);
  struct FormatTypes {
    std::span<const string> names;
    string_view at(size_t index) const {
      return index < names.size() ? string_view(names[index]) : string_view{};
    }
  };
  void check_format(string_view type, char spec, string_view length,
                    bool reading);
  std::optional<Value>
  stream_call(const string &name, const vector<Value> &args, FormatTypes types);
  Value via_list(const string &name, const vector<Value> &args);
  Value print(const string &name, const vector<Value> &args, FormatTypes types);
  Value scan(const string &name, const vector<Value> &args, FormatTypes types);
  uint64_t microsoft_type_table();
  Value microsoft_cast(const vector<Value> &args);
  Value builtin(const string &name, const vector<Value> &args,
                const vector<string> &types = {});

public:
  explicit VM(const Module &m, bool constexpr_mode = false,
              uint64_t memory_bytes = 64ull << 20,
              const GuestServices &services = GuestServices::fixed());
  uint64_t steps = 0, limit = 1000000, memory_limit = 64ull << 20;
  int depth_limit = 512;
  uint64_t output_limit = UINT64_MAX;
  const CancelCheck *cancel = nullptr;
  LifetimeTrace *lifetime = nullptr;
  std::unique_ptr<EvaluationCalls> evaluation_calls;
  ChoiceTrace *choices = nullptr;
  string output, input, errors;
  vector<string> program_arguments;
  void seed(uint32_t value) { rand_state = value; }
  uint64_t run(const string &name, const vector<uint64_t> &args = {});
  // Keep the returned pointer's origin. A hypothetical one-past base
  // address can be outside the bytes owned by its static object.
  uint64_t result_owner = 0;
  uint8_t result_packing = 0;
  string materialize(const string &initializer, Data &dest, string type = {},
                     size_t stride = 0);
  // Consume the result of the last successful materialization. The
  // exported image is independent of the storage the destructor sees.
  void destroy_materialized(const string &destructor, string mutable_bits);
  // Only the compiler's constant evaluator installs this service. No
  // frontend declaration or host address is represented in CFIR.
  std::function<uint64_t(string_view, std::span<const uint64_t>, const Loc &,
                         string &)>
      constant_call;
  // Resolve the class at an offset in a named static object or a typed
  // region during constant evaluation. The VM owns the storage and checks
  // active union paths before consulting the frontend for class layout.
  std::function<std::optional<ObjectRange>(string_view, string_view, size_t,
                                           string_view)>
      constant_subobject;
  uint64_t publish(const Data &data);
  void publish(Function function);
  std::pair<string, int64_t> symbol_at(uint64_t address,
                                       uint64_t owner = 0) const;
  std::optional<string> snapshot(uint64_t address, Data &dest);
  uint64_t local_address(uint64_t id) const;
  const auto &call_trace() const { return current->trace; }
  uint64_t address(const string &sym);
  const Function *function_at(uint64_t p) const;
  string read(uint64_t p, size_t n);
  void write(uint64_t p, string_view bytes);
};
Json vm_image(const Module &m, string entry = "main");
Module load_image(const Json &j, string &entry);
} // namespace cf::ir
