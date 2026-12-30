#include "backend/wasm.hpp"
#include "base/utf8.hpp"
#include <algorithm>

namespace cf::backend {
namespace {
using namespace ir;
constexpr uint8_t i32 = 0x7f, i64 = 0x7e, f32 = 0x7d, f64 = 0x7c;
constexpr uint64_t stack_size = 1 << 20;

[[noreturn]] void unsupported(string message, Loc loc = {}) {
  fail(std::move(loc), std::move(message), "E.wasm.unsupported");
}
uint8_t lane(Type t) {
  return t == F32 ? f32 : t == F64 ? f64 : size(t) == 8 ? i64 : i32;
}

struct Buffer {
  string bytes;
  void byte(uint8_t b) { bytes += char(b); }
  void u(uint64_t n) {
    do {
      byte((n & 127) | (n >= 128 ? 128 : 0));
      n >>= 7;
    } while (n);
  }
  void s(int64_t n) {
    for (;;) {
      auto low = uint8_t(n & 127);
      n >>= 7;
      if (n == (low & 64 ? -1 : 0)) {
        byte(low);
        return;
      }
      byte(low | 128);
    }
  }
  void blob(string_view data) {
    u(data.size());
    bytes += data;
  }
  void section(int id, const Buffer &contents) {
    byte(id);
    blob(contents.bytes);
  }
  void indexed(int op, uint32_t index) {
    byte(op);
    u(index);
  }
  void literal(Type type, uint64_t value) {
    if (floating(type)) {
      byte(type == F32 ? 0x43 : 0x44);
      for (int n = 0; n < size(type); ++n)
        byte(uint8_t(value >> (8 * n)));
    } else {
      byte(size(type) == 8 ? 0x42 : 0x41);
      s(size(type) == 8 ? int64_t(value) : int32_t(value));
    }
  }
};

struct Writer {
  Buffer signatures;
  std::map<string, uint32_t> types, functions;
  std::map<string, uint64_t> addresses;
  uint64_t stack = 0;

  uint32_t signature(const vector<Type> &params, Type result) {
    Buffer key;
    key.byte(0x60);
    key.u(params.size());
    for (auto t : params)
      key.byte(lane(t));
    key.u(result != Void);
    if (result != Void)
      key.byte(lane(result));
    auto [it, added] = types.emplace(key.bytes, uint32_t(types.size()));
    if (added)
      signatures.bytes += key.bytes;
    return it->second;
  }
  uint64_t address(const string &name, Loc loc = {}) const {
    if (auto it = addresses.find(name); it != addresses.end())
      return it->second;
    if (auto it = functions.find(name); it != functions.end())
      return uint64_t(it->second) + 1; // Table slot zero is null.
    fail(loc, "unresolved WebAssembly symbol '" + name + "'", "E.wasm.symbol");
  }
  string write(const Module &module, const string &entry);
};

// Scalar values use their natural Wasm lanes. Smaller integers are always
// extended in locals, including on entry from a JavaScript caller.
struct Body : Buffer {
  Writer &writer;
  const Function &fn;
  vector<Type> types;
  Graph graph;
  std::unordered_map<int, int> labels;
  int pc, base;
  uint64_t frame = 0;
  std::map<int, uint64_t> offsets;

  Body(Writer &writer, const Function &fn)
      : writer(writer), fn(fn), types(fn.types()), graph(fn),
        labels(fn.labels()), pc(int(fn.params.size())), base(pc + 1) {}
  int reg(int id) const { return base + id; }
  void get(int id) { indexed(0x20, reg(id)); }
  void set(int id) { indexed(0x21, reg(id)); }
  void narrow(Type t) {
    switch (t) {
    case Bool:
      byte(0x45);
      byte(0x45);
      break;
    case I8:
      byte(0xc0);
      break;
    case I16:
      byte(0xc1);
      break;
    case U8:
    case U16:
      literal(I32, t == U8 ? 255 : 65535);
      byte(0x71);
      break;
    default:
      break;
    }
  }
  void convert(Type from, Type to, bool bits) {
    auto a = lane(from), b = lane(to);
    if (a == b)
      return;
    if (bits) {
      byte(b == i32 ? 0xbc : b == i64 ? 0xbd : b == f32 ? 0xbe : 0xbf);
    } else if (to == Bool) {
      literal(from, 0);
      byte(a == i64 ? 0x52 : a == f32 ? 0x5c : 0x62);
    } else if (floating(from) && floating(to)) {
      byte(b == f32 ? 0xb6 : 0xbb);
    } else if (floating(from)) {
      byte((b == i32 ? 0xa8 : 0xae) + 2 * (a == f64) + !sign(to));
    } else if (floating(to)) {
      byte((b == f32 ? 0xb2 : 0xb7) + 2 * (a == i64) + !sign(from));
    } else {
      byte(b == i32 ? 0xa7 : sign(from) ? 0xac : 0xad);
    }
  }
  void math(Op op, Type t) {
    if (floating(t)) {
      if (comparison(op)) {
        // CFIR orders <= before >.
        constexpr int offsets[] = {0, 1, 2, 4, 3, 5};
        byte((t == F32 ? 0x5b : 0x61) + offsets[op - Eq]);
      } else
        byte((t == F32 ? 0x92 : 0xa0) + op - Add);
    } else if (comparison(op)) {
      constexpr int offsets[] = {0, 1, 2, 6, 4, 8};
      byte((size(t) == 8 ? 0x51 : 0x46) + offsets[op - Eq] +
           (op >= Lt && !sign(t)));
    } else {
      constexpr int offsets[] = {0, 1, 2, 3, 5, 7, 8, 9, 10, 11};
      byte((size(t) == 8 ? 0x7c : 0x6a) + offsets[op - Add] +
           ((op == Div || op == Mod || op == Shr) && !sign(t)));
    }
  }
  void memory(Type t, bool store) {
    if (store)
      byte(t == F32       ? 0x38
           : t == F64     ? 0x39
           : size(t) == 1 ? 0x3a
           : size(t) == 2 ? 0x3b
           : size(t) == 4 ? 0x36
                          : 0x37);
    else
      byte(t == F32       ? 0x2a
           : t == F64     ? 0x2b
           : size(t) == 1 ? 0x2c + !sign(t)
           : size(t) == 2 ? 0x2e + !sign(t)
           : size(t) == 4 ? 0x28
                          : 0x29);
    u(0); // Unaligned pointers are permitted.
    u(0);
  }
  void instruction(const Inst &x) {
    auto &args = x.args;
    Type t = x.type, a = args.empty() ? Void : types[args[0]];
    auto operands = [&] {
      for (int id : args)
        get(id);
    };
    if (binary(x.op)) {
      operands();
      math(x.op, a);
    } else
      switch (x.op) {
      case Label:
      case Nop:
      case AtomicFence:
        return;
      case Arg:
        indexed(0x20, uint32_t(x.imm));
        break;
      case Const:
        literal(t, x.imm);
        break;
      case ThreadAddr: // One thread per instance.
      case Addr:
        literal(Ptr, writer.address(x.symbol, x.loc));
        break;
      case FrameAddress:
        indexed(0x20, base);
        break;
      case Alloc:
        indexed(0x20, base);
        literal(Ptr, offsets.at(x.dst) + (x.extra > 16 ? x.extra - 16 : 0));
        byte(0x7c);
        if (x.extra > 16) {
          literal(Ptr, ~uint64_t(x.extra - 1));
          byte(0x83); // i64.and
        }
        break;
      case Load:
      case AtomicLoad:
        get(args[0]);
        memory(t, false);
        break;
      case Store:
      case AtomicStore:
        get(args[0]);
        get(args[1]);
        memory(types[args[1]], true);
        return;
      case AtomicExchange:
      case AtomicCompare:
        // All memory is private to this single-threaded module.
        if (floating(t))
          unsupported("floating-point atomic exchange", x.loc);
        get(args[0]);
        memory(t, false);
        set(x.dst);
        if (x.op == AtomicCompare) {
          get(x.dst);
          get(args[1]);
          math(Eq, t);
          byte(0x04);
          byte(0x40);
        }
        get(args[0]);
        get(args[x.op == AtomicCompare ? 2 : 1]);
        memory(t, true);
        if (x.op == AtomicCompare)
          byte(0x0b);
        return;
      case Copy:
      case Fill:
        operands();
        literal(Ptr, x.imm);
        indexed(0xfc, x.op == Copy ? 10 : 11);
        u(0);
        if (x.op == Copy)
          u(0);
        return;
      case Cast:
      case BitCast:
        operands();
        convert(a, t, x.op == BitCast);
        break;
      case Neg:
      case Not:
        if (floating(t)) {
          operands();
          byte(t == F32 ? 0x8c : 0x9a);
        } else {
          literal(t, x.op == Neg ? 0 : -1);
          operands();
          math(x.op == Neg ? Sub : BitXor, t);
        }
        break;
      case Sqrt:
        operands();
        byte(t == F32 ? 0x91 : 0x9f);
        break;
      case Clz:
      case Ctz:
      case Popcount: {
        int pad = std::max(0, 32 - 8 * size(t));
        operands();
        if (x.op == Ctz && pad) {
          literal(I32, 1ull << (32 - pad));
          byte(0x72);
        }
        byte((size(t) == 8 ? 0x79 : 0x67) + x.op - Clz);
        if (x.op == Clz && pad) {
          literal(I32, pad);
          byte(0x6b);
        }
        break;
      }
      case Call:
      case Indirect:
        if (x.extra)
          unsupported("variadic WebAssembly call", x.loc);
        if (x.op == Call) {
          if (!writer.functions.contains(x.symbol))
            fail(x.loc, "unresolved WebAssembly function '" + x.symbol + "'",
                 "E.wasm.symbol");
          operands();
          indexed(0x10, writer.functions.at(x.symbol));
        } else {
          vector<Type> params;
          for (size_t i = 1; i < args.size(); ++i) {
            get(args[i]);
            params.push_back(types[args[i]]);
          }
          get(args[0]);
          byte(0xa7);
          indexed(0x11, writer.signature(params, t));
          u(0);
        }
        break;
      case Ret:
        if (frame) {
          indexed(0x20, base);
          indexed(0x24, 0);
        }
        operands();
        byte(0x0f);
        return;
      case Trap:
      case Breakpoint:
        byte(0);
        return;
      default:
        unsupported("unsupported WebAssembly operation '" + string(name(x.op)) +
                        "'",
                    x.loc);
      }
    if (x.dst) {
      narrow(t);
      set(x.dst);
    }
  }

  string emit() {
    if (fn.variadic)
      unsupported("variadic WebAssembly definition '" + fn.name + "'");
    // Reserve a distinct frame address even in a leaf with no locals.
    if (std::ranges::any_of(fn.code,
                            [](const Inst &x) { return x.op == FrameAddress; }))
      frame = 16;
    for (auto &x : fn.code)
      if (x.op == Alloc) {
        offsets[x.dst] = frame;
        frame += align_up(x.imm + (x.extra > 16 ? x.extra - 16 : 0), 16);
      }
    if (frame > stack_size)
      unsupported("WebAssembly stack frame exceeds 1 MiB");
    u(types.size() + 1);
    indexed(1, i32);
    indexed(1, i64);
    for (size_t id = 1; id < types.size(); ++id)
      indexed(1, lane(types[id]));
    if (frame) {
      indexed(0x23, 0);
      indexed(0x22, base);
      literal(Ptr, writer.stack + stack_size - frame);
      byte(0x56); // i64.gt_u
      byte(0x04);
      byte(0x40);
      byte(0);
      byte(0x0b);
      indexed(0x20, base);
      literal(Ptr, frame);
      byte(0x7c);
      indexed(0x24, 0);
    }
    // Dispatch arbitrary CFIR edges through nested blocks. A branch exits
    // its numbered block and reaches the associated straight-line code.
    auto count = uint32_t(graph.blocks.size());
    byte(0x03);
    byte(0x40); // loop
    for (uint32_t i = 0; i < count; ++i) {
      byte(0x02);
      byte(0x40);
    }
    indexed(0x20, pc);
    indexed(0x0e, count);
    for (uint32_t i = 0; i <= count; ++i)
      u(i);
    auto target = [&](int label) {
      literal(I32, graph.which[labels.at(label)]);
    };
    for (uint32_t i = 0; i < count; ++i) {
      byte(0x0b);
      auto &block = graph.blocks[i];
      if (!block.live) {
        byte(0);
        continue;
      }
      for (int j = block.begin; j < block.end; ++j) {
        auto &x = fn.code[j];
        if (x.op == Jump || x.op == Branch) {
          target(x.label());
          if (x.op == Branch) {
            target(x.extra);
            get(x.args[0]);
            byte(0x1b);
          }
          indexed(0x21, pc);
          indexed(0x0c, count - i - 1);
        } else
          instruction(x);
      }
    }
    byte(0x0b);
    byte(0);
    byte(0x0b);
    return std::move(bytes);
  }
};

string Writer::write(const Module &module, const string &entry) {
  Buffer out, imports, definitions, table, memory, globals, exports, elements,
      code, data;
  out.bytes = string("\0asm\1\0\0\0", 8);
  struct Import {
    vector<Type> params;
    Type result;
  };
  const std::map<string, Import> runtime = {{"putchar", {{I32}, I32}},
                                            {"puts", {{Ptr}, I32}},
                                            {"fputc", {{I32, Ptr}, I32}},
                                            {"malloc", {{U64}, Ptr}},
                                            {"free", {{Ptr}, Void}}};
  std::map<string, uint32_t> external;
  for (const auto &fn : module.functions)
    functions.emplace(fn.name, 0);
  for (const auto &fn : module.functions) {
    auto regs = fn.types();
    for (const auto &x : fn.code) {
      if (x.op != Call || functions.contains(x.symbol))
        continue;
      auto it = runtime.find(x.symbol);
      if (it == runtime.end())
        fail(x.loc, "unresolved WebAssembly function '" + x.symbol + "'",
             "E.wasm.symbol");
      auto &[params, result] = it->second;
      vector<Type> actual;
      for (int id : x.args)
        actual.push_back(regs[id]);
      if (x.type != result || actual != params || x.extra)
        unsupported("invalid WebAssembly import signature for '" + x.symbol +
                        "'",
                    x.loc);
      external.emplace(x.symbol, signature(params, result));
    }
  }
  imports.u(external.size());
  uint32_t next = 0;
  for (const auto &[name, type] : external) {
    functions[name] = next++;
    imports.blob("env");
    imports.blob(name);
    imports.indexed(0, type);
  }
  definitions.u(module.functions.size());
  for (const auto &fn : module.functions) {
    functions[fn.name] = next++;
    definitions.u(signature(fn.params, fn.result));
  }
  if (!functions.contains(entry) || external.contains(entry) ||
      entry == "memory" || !valid_utf8(entry))
    fail({}, "invalid or missing WebAssembly entry '" + entry + "'",
         "E.wasm.entry");
  // Keep the first page free of data and function slot zero invalid.
  uint64_t end = 65536;
  for (const auto &d : module.data) {
    end = align_up(end, d.align);
    addresses[d.name] = end;
    end += d.bytes.size();
  }
  stack = align_up(end, 16);
  auto pages = align_up(stack + stack_size, 65536) / 65536;
  table.u(1);
  table.byte(0x70);
  table.u(0);
  table.u(next + 1);
  memory.u(1);
  memory.u(5);
  memory.u(pages);
  memory.u(pages + 1024); // memory64, at most 64 MiB of heap growth
  globals.u(1);
  globals.byte(i64);
  globals.byte(1);
  globals.literal(Ptr, stack);
  globals.byte(0x0b);
  exports.u(2);
  exports.blob("memory");
  exports.indexed(2, 0);
  exports.blob(entry);
  exports.indexed(0, functions.at(entry));
  elements.u(1);
  elements.u(0);
  elements.literal(I32, 1);
  elements.byte(0x0b);
  elements.u(next);
  for (uint32_t i = 0; i < next; ++i)
    elements.u(i);
  code.u(module.functions.size());
  for (const auto &fn : module.functions)
    code.blob(Body(*this, fn).emit());
  data.u(module.data.size());
  for (const auto &d : module.data) {
    string content = d.bytes;
    for (const auto &fix : d.fixups) {
      uint64_t ptr = address(fix.symbol) + fix.addend;
      for (int i = 0; i < 8; ++i)
        content[fix.offset + i] = char(ptr >> (8 * i));
    }
    data.u(0);
    data.literal(Ptr, address(d.name));
    data.byte(0x0b);
    data.blob(content);
  }
  Buffer type_section;
  type_section.u(types.size());
  type_section.bytes += signatures.bytes;
  out.section(1, type_section);
  if (!external.empty())
    out.section(2, imports);
  out.section(3, definitions);
  out.section(4, table);
  out.section(5, memory);
  out.section(6, globals);
  out.section(7, exports);
  out.section(9, elements);
  out.section(10, code);
  out.section(11, data);
  return std::move(out.bytes);
}
} // namespace

string wasm(ir::Module module, string entry) {
  module.verify();
  if (module.target.arch != Target::Wasm64)
    unsupported("expected wasm64 CFIR");
  // A FILE* in this freestanding runtime is an opaque stream number.
  for (auto stream : {"stdout", "stderr"}) {
    auto referenced = [&](const Function &fn) {
      return std::ranges::any_of(fn.code, [&](const Inst &x) {
        return x.op == Addr && x.symbol == stream;
      });
    };
    if (std::ranges::any_of(module.functions, referenced) &&
        std::ranges::find(module.data, stream, &Data::name) ==
            module.data.end()) {
      string bytes(8, 0);
      bytes[0] = stream == string_view("stdout") ? 1 : 2;
      module.data.push_back({stream, bytes, 8});
    }
  }
  if (entry.empty())
    entry = "main";
  if (entry == "main")
    ir::wrap_main(module);
  else if (std::ranges::any_of(module.functions, &ir::Function::startup))
    unsupported("static lifetime routines require the main entry");
  return Writer{}.write(module, entry);
}
} // namespace cf::backend
