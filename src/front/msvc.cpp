#include "front/msvc.hpp"
#include "front/calling.hpp"
#include "front/match.hpp"
#include <algorithm>
#include <bit>
#include <cctype>
#include <cstdint>

namespace cf::front {
// The Microsoft ABI spells a decorated name of 4096 bytes or more as
// ??@ followed by the lowercase MD5 of the complete byte sequence and @.
// Read words explicitly so the result is independent of host alignment
// and endianness. This encoding is for linkage only.
string msvc_name_digest(string_view name) {
  constexpr uint32_t offsets[] = {
      0xd76aa478u, 0xe8c7b756u, 0x242070dbu, 0xc1bdceeeu, 0xf57c0fafu,
      0x4787c62au, 0xa8304613u, 0xfd469501u, 0x698098d8u, 0x8b44f7afu,
      0xffff5bb1u, 0x895cd7beu, 0x6b901122u, 0xfd987193u, 0xa679438eu,
      0x49b40821u, 0xf61e2562u, 0xc040b340u, 0x265e5a51u, 0xe9b6c7aau,
      0xd62f105du, 0x02441453u, 0xd8a1e681u, 0xe7d3fbc8u, 0x21e1cde6u,
      0xc33707d6u, 0xf4d50d87u, 0x455a14edu, 0xa9e3e905u, 0xfcefa3f8u,
      0x676f02d9u, 0x8d2a4c8au, 0xfffa3942u, 0x8771f681u, 0x6d9d6122u,
      0xfde5380cu, 0xa4beea44u, 0x4bdecfa9u, 0xf6bb4b60u, 0xbebfbc70u,
      0x289b7ec6u, 0xeaa127fau, 0xd4ef3085u, 0x04881d05u, 0xd9d4d039u,
      0xe6db99e5u, 0x1fa27cf8u, 0xc4ac5665u, 0xf4292244u, 0x432aff97u,
      0xab9423a7u, 0xfc93a039u, 0x655b59c3u, 0x8f0ccc92u, 0xffeff47du,
      0x85845dd1u, 0x6fa87e4fu, 0xfe2ce6e0u, 0xa3014314u, 0x4e0811a1u,
      0xf7537e82u, 0xbd3af235u, 0x2ad7d2bbu, 0xeb86d391u};
  constexpr int rotations[] = {7, 12, 17, 22, 5, 9,  14, 20,
                               4, 11, 16, 23, 6, 10, 15, 21};
  uint32_t state[] = {0x67452301u, 0xefcdab89u, 0x98badcfeu, 0x10325476u};
  auto blocks = name.size() / 64 + (name.size() % 64 >= 56 ? 2 : 1);
  for (size_t block = 0; block < blocks; ++block) {
    uint32_t words[16]{};
    for (size_t i = 0; i < 64; ++i) {
      size_t pos = block * 64 + i;
      if (pos > name.size())
        break;
      uint32_t byte =
          pos == name.size() ? 0x80u : static_cast<unsigned char>(name[pos]);
      words[i / 4] |= byte << (8 * (i % 4));
    }
    if (block + 1 == blocks) {
      auto bits = uint64_t(name.size()) * 8;
      words[14] = uint32_t(bits);
      words[15] = uint32_t(bits >> 32);
    }
    auto a = state[0], b = state[1], c = state[2], d = state[3];
    for (int i = 0; i < 64; ++i) {
      uint32_t f;
      int j;
      if (i < 16) {
        f = (b & c) | (~b & d);
        j = i;
      } else if (i < 32) {
        f = (d & b) | (~d & c);
        j = (5 * i + 1) % 16;
      } else if (i < 48) {
        f = b ^ c ^ d;
        j = (3 * i + 5) % 16;
      } else {
        f = c ^ (b | ~d);
        j = (7 * i) % 16;
      }
      auto sum = a + f + offsets[i] + words[j];
      auto next = b + std::rotl(sum, rotations[(i / 16) * 4 + i % 4]);
      a = d;
      d = c;
      c = b;
      b = next;
    }
    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
  }
  string bytes;
  for (auto word : state)
    for (int shift = 0; shift < 32; shift += 8)
      bytes += char((word >> shift) & 255);
  return hex_bytes(bytes);
}

namespace {
string decorated_name(string name) {
  if (name.size() >= 4096)
    return "??@" + msvc_name_digest(name) + "@";
  return name;
}

// A decorated name has two independent tables of ten back references.
// A nested function type shares both tables with the enclosing signature.
struct Decoration {
  const Context &ctx;
  string out = "?";
  vector<string> names;
  Types parameters;
  bool valid = true;
  // One symbol can mention records owned by several modules. The
  // outer declaration supplies the default module for its signature.
  const string *home = nullptr;

  const string *attachment(const string &name, bool global) const {
    return ctx.modules ? ctx.modules->module_for(name, global) : nullptr;
  }

  std::optional<string> symbol() {
    if (!valid)
      return std::nullopt;
    if (home)
      out += "::<!" + *home + ">";
    return decorated_name(std::move(out));
  }

  void component(const string &id) {
    auto pos = std::ranges::find(names, id);
    if (pos != names.end()) {
      out += char('0' + (pos - names.begin()));
      return;
    }
    out += id + "@";
    if (names.size() < 10)
      names.push_back(id);
  }

  void identifier(const string &id) {
    if (id.empty() || std::ranges::any_of(id, [](unsigned char c) {
          return c < 128 && c != '_' && !std::isalnum(c);
        })) {
      valid = false;
      return;
    }
    component(id);
  }

  void scope(string name, const string *type_owner = nullptr) {
    while (valid && !name.empty()) {
      // The Microsoft CRT declares type_info in the global namespace
      // and makes the same type available as std::type_info.
      if (name == "std::type_info")
        name = "type_info";
      // Preserve the full lookup key until we resolve a class
      // specialization. The provider prefix is never an identifier.
      if (ctx.modules && name.starts_with("__cf_module_") &&
          !name.contains("::") && ctx.modules->domains.contains(name))
        break;
      auto id = unqualified(name);
      if (id.contains('<')) {
        // Use the folded arguments of the primary, including defaults.
        // The spelling alone cannot distinguish a type from a value.
        auto found = ctx.type_instances.find(name);
        if (found == ctx.type_instances.end() || !found->second->object()) {
          valid = false;
          return;
        }
        auto t = found->second->plain;
        auto instance = ctx.instances.find(t);
        auto primary = t->record->primary_template;
        if (!primary || instance == ctx.instances.end()) {
          valid = false;
          return;
        }
        Decoration inner{ctx, "?$"};
        inner.home = attachment(name, ctx.global_attachment(t));
        inner.identifier(unqualified(instance->second.name));
        inner.template_arguments(*primary, instance->second);
        valid = inner.valid;
        component(inner.out);
      } else
        identifier(id);
      // A foreign type names its primary module immediately after
      // the innermost identifier. The module shares the name table
      // with ordinary components in this signature.
      if (type_owner && type_owner != home) {
        out += "$$_A";
        component(*type_owner);
        out += '@';
        type_owner = nullptr;
      }
      name = scope_of(name);
    }
    out += '@';
  }

  void type_scope(Ty type) {
    auto &name = type->plain->name;
    scope(name, attachment(name, ctx.global_attachment(type)));
  }

  void number(uint64_t n) {
    if (!n) {
      out += "A@";
      return;
    }
    if (n <= 10) {
      out += char('0' + n - 1);
      return;
    }
    string digits;
    while (n) {
      digits += char('A' + n % 16);
      n /= 16;
    }
    out.append(digits.rbegin(), digits.rend());
    out += '@';
  }

  static int cv(Ty t) { return int(t->is_const) + 2 * int(t->is_volatile); }
  // MSVC encodes __unaligned as an extended qualifier before the
  // ordinary A-D (or Q-T) field. Array qualifiers reside on the element.
  void qualifiers(Ty t, char base = 'A') {
    if (t->is_unaligned)
      out += 'F';
    out += char(base + cv(t));
  }

  void this_type(bool is_const, bool is_volatile, K ref) {
    out += 'E';
    if (ref != K::Void)
      out += ref == K::Ref ? 'G' : 'H';
    out += char('A' + int(is_const) + 2 * int(is_volatile));
  }

  void type(Ty t) {
    if (!t || !valid) {
      valid = false;
      return;
    }
    static constexpr string_view builtin[] = {
        "X", "_N", "D", "C", "E", "_Q", "_S", "_U", "_W", "F",
        "G", "H",  "I", "J", "K", "_J", "_K", "M",  "N",  "O"};
    static_assert(std::size(builtin) == int(K::LongDouble) + 1);
    if (t->k <= K::LongDouble) {
      out += builtin[int(t->k)];
      return;
    }
    switch (t->k) {
    case K::Auto:
      out += t->plain == ctx.types.decltype_auto ? "_T" : "_P";
      return;
    case K::Null:
      out += "$$T";
      return;
    case K::Record:
      out += t->record->is_union ? 'T' : t->record->is_class ? 'V' : 'U';
      type_scope(t);
      return;
    case K::Enum:
      out += "W4";
      type_scope(t);
      return;
    case K::Member: {
      if (!t->ms_member) {
        valid = false;
        return;
      }
      out += char('P' + cv(t));
      if (!t->member_function()) {
        out += 'E';
        qualifiers(t->elem, 'Q');
        scope(t->record->name);
        type(t->elem);
        return;
      }
      auto fn = t->elem;
      out += '8';
      scope(t->record->name);
      this_type(fn->function_const, fn->function_volatile, fn->function_ref);
      out += fn->vector_call ? 'Q' : 'A';
      result(fn->elem);
      arguments(fn->params, fn->variadic, fn->no_throw);
      return;
    }
    case K::Ptr:
    case K::Ref:
    case K::RRef:
      if (t->ptr())
        out += char('P' + cv(t));
      else
        out += t->k == K::Ref ? "A" : "$$Q";
      if (auto fn = t->elem; fn->k == K::Fn) {
        out += fn->vector_call ? "6Q" : "6A";
        result(fn->elem);
        arguments(fn->params, fn->variadic, fn->no_throw);
      } else {
        out += 'E';
        if (t->elem->array())
          out += 'A';
        else
          qualifiers(t->elem);
        type(t->elem);
      }
      return;
    case K::Array: {
      Ty elem = t;
      int rank = 0;
      while (elem->array()) {
        ++rank;
        elem = elem->elem;
      }
      out += 'Y';
      number(rank);
      // A zero count denotes an unknown bound and encodes as A@.
      for (; t->array(); t = t->elem)
        number(t->count);
      if (cv(elem) || elem->is_unaligned) {
        out += "$$C";
        qualifiers(elem);
      }
      type(elem);
      return;
    }
    default:
      valid = false;
    }
  }

  void result(Ty t) {
    if (t && (t->object() || t->k == K::Enum || t->k == K::Auto ||
              (cv(t) && !t->ptr() && !t->member()))) {
      out += '?';
      out += char('A' + cv(t));
    }
    type(t);
  }

  void arguments(const Types &types, bool variadic, bool no_throw = false,
                 bool explicit_object = false) {
    if (types.empty() && !variadic)
      out += 'X';
    else {
      for (auto t : types) {
        if (!t->ptr() && !t->member())
          t = t->plain;
        if (explicit_object) {
          // _V is part of the parameter encoding. It consumes a
          // back-reference slot, even for a built-in type, but an
          // ordinary parameter of the same type cannot reuse it.
          out += "_V";
          type(t);
          if (parameters.size() < 10)
            parameters.push_back(nullptr);
          explicit_object = false;
          continue;
        }
        auto pos = std::ranges::find(parameters, t);
        if (pos != parameters.end()) {
          out += char('0' + (pos - parameters.begin()));
          continue;
        }
        auto start = out.size();
        type(t);
        if (out.size() > start + 1 && parameters.size() < 10)
          parameters.push_back(t);
      }
      out += variadic ? 'Z' : '@';
    }
    out += no_throw ? "_E" : "Z";
  }

  void template_type(Ty t) {
    if (t->k == K::Fn) {
      if (t->qualified_function()) {
        valid = false;
        return;
      }
      out += t->vector_call ? "$$A6Q" : "$$A6A";
      result(t->elem);
      arguments(t->params, t->variadic, t->no_throw);
      return;
    }
    if (t->k == K::Deduced && t->deduction && t->deduction->record) {
      auto &body = t->deduction->body;
      if (body.empty() || (!body[0].is("struct") && !body[0].is("class") &&
                           !body[0].is("union"))) {
        valid = false;
        return;
      }
      out += body[0].is("union") ? 'T' : body[0].is("class") ? 'V' : 'U';
      scope(
          t->deduction->name,
          attachment(t->deduction->name, ctx.global_attachment(*t->deduction)));
      return;
    }
    if (t->array())
      out += "$$B";
    else if ((cv(t) || t->is_unaligned) && !t->ptr() && !t->member()) {
      out += "$$C";
      qualifiers(t);
    }
    type(t);
  }

  // A non-virtual base can occur more than once. In a converted
  // member pointer the displacement selects the declaring subobject.
  static bool method_base(const Record *record, const Record *target,
                          int displacement) {
    if (record == target)
      return displacement == 0;
    for (auto edge : record->bases)
      if (!edge->is_virtual_base && displacement >= edge->offset &&
          method_base(edge->type->record, target, displacement - edge->offset))
        return true;
    return false;
  }

  // An address argument contains a nested decorated declaration. Re-emit
  // it with the current tables so repeated names and parameter types can
  // refer back to earlier arguments in the same template-id.
  void template_function(const string &symbol, Record *owner = nullptr,
                         int displacement = 0, bool structural = false) {
    auto f = std::ranges::find(ctx.functions, symbol, &Function::symbol);
    if (f == ctx.functions.end() || f->unit_local() || f->function_template ||
        f->constrained || f->implicit_object() != bool(owner) ||
        (owner &&
         (structural ? owner->offset_to(f->owner, false) != displacement
                     : !method_base(owner, f->owner, displacement))) ||
        (!f->c_link && !symbol.starts_with("?"))) {
      valid = false;
      return;
    }
    function_id(*f);
    function_signature(*f);
  }

  void template_address(Expr value) {
    if (value->kind == N::Deref)
      value = value->arg();
    if (value->kind == N::Literal && !value->bits) {
      out += "0A@";
      return;
    }
    // Subobjects, offsets and erased or bounded relocations require
    // different encodings. Never collapse those to the complete object.
    if (value->kind != N::ConstantAddress || !value->type ||
        !value->type->ptr() || value->bits || value->text.empty()) {
      valid = false;
      return;
    }
    out += "1?";
    template_referent(value->text, value->type->elem->k == K::Fn);
  }

  void template_referent(const string &symbol, bool function) {
    if (function) {
      template_function(symbol);
    } else {
      auto v = std::ranges::find(ctx.variables, symbol, &Variable::symbol);
      if (v == ctx.variables.end() || v->storage != Storage::Global ||
          v->unit_local() || v->block_static || v->thread_storage ||
          (!v->c_link && !symbol.starts_with("?"))) {
        valid = false;
        return;
      }
      data_name(*v);
    }
  }

  void template_member(Ty t, Expr value) {
    if (!t->ms_member) {
      valid = false;
      return;
    }
    if (!t->member_function()) {
      // A null data member pointer and a field at offset zero can have
      // the same external spelling in MSVC. Keep null specializations
      // internal to avoid merging distinct C++ entities.
      if (value->kind != N::Literal || int32_t(value->bits) < 0) {
        valid = false;
        return;
      }
      out += '0';
      number(uint32_t(value->bits));
      return;
    }
    if (value->kind != N::Name || !value->var || !value->var->image ||
        value->var->image->bytes.size() != size_t(t->bytes)) {
      valid = false;
      return;
    }
    method_value(t, *value->var->image, 0, false);
  }

  void method_value(Ty t, const ir::Data &image, int at, bool structural) {
    if (!t->ms_member || size_t(at) + t->bytes > image.bytes.size()) {
      valid = false;
      return;
    }
    // The constant evaluator represents a method as a code relocation
    // followed, under multiple inheritance, by a signed 32-bit adjustment.
    bool multiple = t->bytes == 16;
    uint32_t delta = 0;
    for (int i = 0; i < t->bytes; ++i) {
      auto byte = uint8_t(image.bytes[at + i]);
      if (multiple && i >= 8 && i < 12)
        delta |= uint32_t(byte) << (8 * (i - 8));
      else if (byte) {
        valid = false;
        return;
      }
    }
    const ir::Fixup *code = nullptr;
    for (auto &fix : image.fixups) {
      if (fix.offset >= at + t->bytes || fix.offset + fix.width() <= at)
        continue;
      if (code || fix.offset != at || fix.addend || fix.rva || fix.hi >= 0 ||
          !fix.path.empty() || !fix.erased_type.empty() || int32_t(delta) < 0) {
        valid = false;
        return;
      }
      code = &fix;
    }
    // MSVC 19.52 drops a nonzero base adjustment in a structural
    // parameter object. A null multiple-inheritance method also moves
    // subsequent fields into its tail padding. Do not share either image.
    if (structural && (delta || (multiple && !code))) {
      valid = false;
      return;
    }
    if (!code) {
      if (delta)
        valid = false;
      out += structural ? "N" : "0A@";
      return;
    }
    out += structural ? "E?" : multiple ? "H?" : "1?";
    template_function(code->symbol, t->record, int(delta), structural);
    if (multiple && !structural)
      number(delta);
  }

  // A structural member value names the declaration alone. In contrast
  // to a standalone argument there is no slot for a base adjustment.
  // Repeated declaring bases would therefore lose their identity.
  void structural_field(Ty t, const Record *record, int displacement,
                        bool &found) {
    for (auto f : record->fields) {
      if (f->is_base) {
        if (!f->is_virtual_base && !f->offset)
          structural_field(t, f->type->record, displacement, found);
        continue;
      }
      if (f->is_bit_field() || f->offset != displacement ||
          f->type->plain != t->elem->plain)
        continue;
      if (found || f->name.empty() ||
          t->record->offset_to(record, false) != 0 ||
          std::ranges::count(record->fields, f->name, &Variable::name) != 1) {
        valid = false;
        return;
      }
      found = true;
      out += '8';
      scope(record->name);
      out += f->name + "@@";
    }
  }

  void template_number(Ty t, uint64_t value) {
    // MSVC encodes the IEEE representation, including signed zero.
    if (t->k == K::Float || t->k == K::Double || t->k == K::LongDouble) {
      bool single = t->k == K::Float;
      out += single ? 'A' : 'B';
      number(single ? uint32_t(value) : value);
      return;
    }
    if (!t->integral() && t->k != K::Enum) {
      valid = false;
      return;
    }
    out += '0';
    auto bits = ir::normalize(value, t->ir_type());
    if (int64_t(bits) < 0) {
      out += '?';
      bits = 0 - bits;
    }
    number(bits);
  }

  // A structural argument is encoded from its evaluated subobjects in
  // declaration order. Do not include padding, or the inactive variants
  // of a union. Arrays carry a common element type instead of repeating
  // the type before every scalar.
  void subobject(Ty t, const ir::Data &data, int at, bool typed,
                 const Variable *field = nullptr) {
    if (!valid || t->unit_local || at < 0) {
      valid = false;
      return;
    }
    if (t->object()) {
      auto &r = *t->record;
      if (!r.complete || r.lambda || r.enclosing_function ||
          (r.anonymous_union && !r.enclosing)) {
        valid = false;
        return;
      }
      out += r.is_union ? '7' : '2';
      if (r.anonymous_union) {
        out += 'T';
        component("<unnamed-tag>");
        type_scope(r.enclosing->type);
      } else
        type(t->plain);
      if (r.is_union) {
        auto member = std::ranges::find_if(data.active, [&](const auto &m) {
          return m.offset == at && m.type == r.name;
        });
        if (member == data.active.end() ||
            size_t(member->index) >= r.fields.size()) {
          valid = false;
          return;
        }
        auto f = r.fields[member->index];
        out += f->name + "@";
        subobject(f->type, data, at + f->offset, false, f);
      } else {
        for (auto f : r.fields) {
          if (!valid)
            return;
          subobject(f->type, data, at + f->offset, true, f);
        }
      }
      out += '@';
      return;
    }
    if (t->array()) {
      auto elem = t->elem;
      // A string literal initializer can encode a different type and
      // bound from an equivalent element list. The image has no such
      // provenance. Retain a single internal spelling in that case.
      if (t->count <= 0 || elem->k == K::Char || elem->k == K::Char8 ||
          elem->k == K::Char16 || elem->k == K::Char32 || elem->k == K::WChar) {
        valid = false;
        return;
      }
      out += '3';
      template_type(elem);
      for (int i = 0; valid && i < t->count; ++i) {
        subobject(elem, data, at + i * elem->size(), false);
        out += '@';
      }
      out += '@';
      return;
    }
    if (typed)
      template_type(t);
    if (t->member_function()) {
      method_value(t, data, at, true);
      return;
    }
    int width = t->ref() ? 8 : t->size();
    if (!valid || width <= 0 || width > 8 ||
        size_t(at) + width > data.bytes.size()) {
      valid = false;
      return;
    }
    uint64_t bits = 0;
    for (int i = 0; i < width; ++i)
      bits |= uint64_t(uint8_t(data.bytes[at + i])) << (8 * i);
    if (t->member()) {
      if (!t->ms_data_member()) {
        valid = false;
      } else if (bits == t->zero_bits()) {
        out += 'N';
      } else {
        bool found = false;
        structural_field(t, t->record, int32_t(bits), found);
        if (!found)
          valid = false;
      }
      return;
    }
    if (t->ref() || t->ptr() || t->k == K::Null) {
      auto fix = std::ranges::find(data.fixups, at, &ir::Fixup::offset);
      if (bits || (fix == data.fixups.end() && t->ref())) {
        valid = false;
      } else if (fix == data.fixups.end()) {
        out += "0A@";
      } else if (fix->addend || fix->hi >= 0 || !fix->path.empty() ||
                 !fix->erased_type.empty() || !t->elem) {
        valid = false;
      } else {
        out += "E?";
        template_referent(fix->symbol, t->elem->k == K::Fn);
      }
      return;
    }
    if (field && field->is_bit_field()) {
      int n = field->value_bits();
      if (n <= 0 || n + field->bit_shift > width * 8) {
        valid = false;
        return;
      }
      auto mask = UINT64_MAX >> (64 - n);
      bits = (bits >> field->bit_shift) & mask;
      if (ir::sign(t->ir_type()) && (bits >> (n - 1)))
        bits |= ~mask;
    }
    template_number(t, bits);
  }

  void template_value(const TemplateArgument &arg, bool deduced) {
    if (!arg.value) {
      valid = false;
      return;
    }
    out += '$';
    if (deduced) {
      out += 'M';
      // A class parameter denotes a const object. Its top-level const
      // is not part of the type deduced for a by-value placeholder.
      template_type(arg.type->ref()      ? arg.type->elem
                    : arg.type->object() ? arg.type->plain
                                         : arg.type);
    }
    if (arg.type->ptr() || arg.type->ref() || arg.type->k == K::Null) {
      template_address(arg.value);
      return;
    }
    if (arg.type->member()) {
      template_member(arg.type, arg.value);
      return;
    }
    if (arg.type->object()) {
      if (arg.value->kind != N::Name || !arg.value->var ||
          !arg.value->var->image) {
        valid = false;
        return;
      }
      subobject(arg.type, *arg.value->var->image, 0, false);
    } else if (arg.value->kind == N::Literal)
      template_number(arg.type, arg.value->bits);
    else
      valid = false;
  }

  // The template-id has its own name and parameter tables. In the
  // enclosing table a class specialization occupies one slot, while
  // a function template-id occupies none.
  void template_arguments(const Template &def,
                          const TemplateInstance &instance) {
    auto args = std::span(instance.args);
    auto packs = std::ranges::count(def.params, true, &TemplateParam::pack);
    if (!valid || packs > 1 || args.size() + packs < def.params.size()) {
      valid = false;
      return;
    }
    for (auto &param : def.params) {
      bool deduced = !param.type &&
                     std::ranges::any_of(param.declared, [](const Token &t) {
                       return t.is("auto");
                     });
      auto count =
          param.pack ? instance.args.size() + 1 - def.params.size() : 1;
      if (!count)
        out += param.type ? "$$V" : deduced ? "$M$$VS" : "$S";
      for (auto &arg : args.first(count)) {
        if (!arg.type || arg.type->unit_local ||
            param.type == bool(arg.value)) {
          valid = false;
          return;
        }
        if (param.type)
          template_type(arg.type);
        else
          template_value(arg, deduced);
        if (!valid)
          return;
      }
      args = args.subspan(count);
    }
    valid = args.empty();
  }

  void function_id(const Function &f) {
    static const Map<string> operators = {
        {"operator new", "2"},        {"operator delete", "3"},
        {"operator=", "4"},           {"operator>>", "5"},
        {"operator<<", "6"},          {"operator!", "7"},
        {"operator==", "8"},          {"operator!=", "9"},
        {"operator[]", "A"},          {"operator->", "C"},
        {"operator*", "D"},           {"operator++", "E"},
        {"operator--", "F"},          {"operator-", "G"},
        {"operator+", "H"},           {"operator&", "I"},
        {"operator->*", "J"},         {"operator/", "K"},
        {"operator%", "L"},           {"operator<", "M"},
        {"operator<=", "N"},          {"operator>", "O"},
        {"operator>=", "P"},          {"operator,", "Q"},
        {"operator()", "R"},          {"operator~", "S"},
        {"operator^", "T"},           {"operator|", "U"},
        {"operator&&", "V"},          {"operator||", "W"},
        {"operator*=", "X"},          {"operator+=", "Y"},
        {"operator-=", "Z"},          {"operator/=", "_0"},
        {"operator%=", "_1"},         {"operator>>=", "_2"},
        {"operator<<=", "_3"},        {"operator&=", "_4"},
        {"operator|=", "_5"},         {"operator^=", "_6"},
        {"operator new[]", "_U"},     {"operator delete[]", "_V"},
        {"operator co_await", "__L"}, {"operator<=>", "__M"}};
    auto id = unqualified(f.name);
    if (f.ctor || f.dtor)
      out += f.ctor ? "?0" : "?1";
    else if (auto it = operators.find(id); it != operators.end())
      out += "?" + it->second;
    else if (f.owner && id.starts_with("operator "))
      out += "?B";
    else
      identifier(id);
  }

  void function_signature(const Function &f, bool vbase_destructor = false) {
    scope(f.owner ? f.owner->name : scope_of(f.name));
    if (!f.owner)
      out += 'Y';
    else {
      char access = f.access == Access::Public      ? 'Q'
                    : f.access == Access::Protected ? 'I'
                                                    : 'A';
      // An explicit object is a regular first argument in the x64 ABI.
      out += char(access + (!f.implicit_object()                ? 2
                            : f.is_virtual && !vbase_destructor ? 4
                                                                : 0));
      if (f.implicit_object())
        this_type(f.is_const, f.is_volatile, f.ref_qualifier);
    }
    out += f.vector_call ? 'Q' : 'A';
    // Only a function template spells a deduced return pattern in the
    // name. An ordinary member of a class template omits it too.
    auto return_type = f.return_pattern ? f.return_pattern : f.result;
    if (f.ctor || (f.dtor && !vbase_destructor) ||
        (!f.function_template && return_type && return_type->placeholder()))
      out += '@';
    else
      result(return_type);
    Types params;
    for (auto v : f.params)
      params.push_back(v->type);
    arguments(params, f.variadic, false, f.explicit_object());
  }

  void data_name(const Variable &v) {
    if (auto it = ctx.variable_instances.find(v.name);
        it != ctx.variable_instances.end()) {
      const auto &binding = it->second;
      Decoration inner{ctx, "?$"};
      inner.home = home;
      inner.identifier(unqualified(binding.primary->name));
      inner.template_arguments(*binding.primary, binding.instance);
      valid &= inner.valid;
      component(inner.out);
      scope(scope_of(v.name));
    } else
      scope(v.name);
    out += !v.owner                        ? '3'
           : v.access == Access::Public    ? '2'
           : v.access == Access::Protected ? '1'
                                           : '0';
    auto t = v.type;
    if (t->array()) {
      t = t->elem;
      auto item = t->array() ? t->plain : t;
      out += char('P' + cv(item));
      qualifiers(item);
      type(t);
    } else {
      type(t);
      if (t->ptr() || t->ref()) {
        out += 'E';
        t = t->elem;
      }
    }
    if (v.type->ms_member) {
      out += 'E';
      qualifiers(v.type->elem, 'Q');
      scope(v.type->record->name);
    } else
      qualifiers(t->array() ? t->plain : t);
  }
};
} // namespace

// Keep internal names for signatures without a supported representation.
std::optional<string> msvc_symbol(const Context &ctx, const Function &f,
                                  const Template *pattern, const Scope *binding,
                                  bool global) {
  if (f.constrained || (f.owner && f.owner->lambda))
    return std::nullopt;
  Decoration d{ctx};
  d.home = d.attachment(f.name, global);
  if (f.function_template) {
    if (!pattern || !binding || !pattern->constraint.empty() ||
        !pattern->trailing.empty() || binding->local_arguments)
      return std::nullopt;
    Decoration inner{ctx, "?$"};
    inner.home = d.home;
    inner.function_id(f);
    inner.template_arguments(*pattern, template_instance(*pattern, *binding));
    if (!inner.valid)
      return std::nullopt;
    d.out += inner.out + '@';
  } else
    d.function_id(f);
  d.function_signature(f);
  return d.symbol();
}

std::optional<string> msvc_vbase_destructor(const Context &ctx,
                                            const Function &f) {
  if (!f.dtor || !f.symbol.starts_with("??1") ||
      !CallingConvention{ctx.opt.target}.microsoft_vbases(*f.owner))
    return std::nullopt;
  // A DLL class exports the complete entry. With ordinary objects the
  // client can emit its own ??_D COMDAT. Use a distinct strong name for
  // the defining unit's complete body so that a foreign COMDAT cannot
  // discard its handlers or postconditions.
  if (f.owner->dll == DllStorage::None)
    return f.symbol + ".complete";
  // ??_D is a non-virtual, void-returning member with the destructor's
  // access, even when the ordinary destructor is virtual.
  Decoration d{ctx, "??_D"};
  d.home = d.attachment(f.name, ctx.global_attachment(f));
  d.function_signature(f, true);
  return d.symbol();
}

std::optional<string> msvc_symbol(const Context &ctx, const Variable &v) {
  Decoration d{ctx};
  d.home = d.attachment(v.name, ctx.global_attachment(v));
  d.data_name(v);
  return d.symbol();
}

string msvc_type_name(const Context &ctx, Ty type) {
  Decoration name{ctx, "."};
  type = type->plain;
  if (type->object() || type->k == K::Enum)
    name.out += "?A";
  // At outermost scope an array or function type needs the same
  // disambiguating prefix as a type template argument.
  name.template_type(type);
  if (!name.valid)
    return ".__cf." + hex_bytes(type->name);
  return std::move(name.out);
}

std::optional<string> msvc_parameter_object(const Context &ctx, Ty type,
                                            const ir::Data &image) {
  Decoration d{ctx, "??__N"};
  d.subobject(type, image, 0, false);
  if (!d.valid)
    return std::nullopt;
  d.out += '@';
  return decorated_name(std::move(d.out));
}
} // namespace cf::front
