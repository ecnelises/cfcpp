#pragma once
#include "engine/options.hpp"

namespace cf::front {
string diagnostic_text(string_view bytes);

// Failure to form the immediate signature can remove an overload or
// deduction guide. Errors in a nested instantiation retain their notes
// and must propagate to the user.
inline bool invalid_signature(const Error &e) {
  if (!e.notes.empty())
    return false;
  return e.code == "E.sema" || e.code == "E.trait" || e.code == "E.template" ||
         e.code == "E.template.pack.index" || e.code == "E.template.fold" ||
         e.code == "E.template.pack" || e.code.starts_with("E.type.") ||
         e.code.starts_with("E.cast.") || e.code == "E.delete.type" ||
         e.code == "E.delete.incomplete" || e.code == "E.bitfield.address" ||
         e.code == "E.bitfield.reference" || e.code == "E.bitfield.sizeof" ||
         e.code == "E.subscript.arity" || e.code == "E.typeid.incomplete" ||
         e.code == "E.typeid.function" || e.code == "E.throw.type" ||
         e.code == "E.new.placement" || e.code == "E.object.address" ||
         e.code == "E.object.field" || e.code == "E.object.missing" ||
         e.code == "E.ctor.ambiguous" || e.code == "E.copy.arguments" ||
         e.code == "E.align.operand" || e.code == "E.reflect.name" ||
         e.code == "E.reflect.overload" || e.code == "E.reflect.parameter" ||
         e.code.starts_with("E.splice.") || e.code.starts_with("E.lookup.") ||
         e.code.starts_with("E.overload.") || e.code == "E.class.ambiguous" ||
         e.code == "E.class.conversion" || e.code == "E.class.abstract" ||
         e.code == "E.new.type" || e.code == "E.new.bound" ||
         e.code == "E.init.aggregate" || e.code == "E.init.narrowing" ||
         e.code == "E.init.explicit" || e.code == "E.ctor.deleted" ||
         e.code == "E.copy.deleted" || e.code == "E.assign.deleted" ||
         e.code.starts_with("E.dtor.") || e.code.starts_with("E.member.") ||
         e.code == "E.compare.operands" || e.code == "E.compare.equality";
}
// Both resource trees can contain C++ function templates, including
// the global checked arithmetic functions in <stdckdint.h>.
inline bool is_library_location(const Loc &where,
                                const CompileRequest &options) {
  if (options.resources.empty())
    return false;
  auto in = [&](const char *directory) {
    auto prefix =
        (options.resources / directory).lexically_normal().generic_string() +
        "/";
    return fs::path(where.file.str()).generic_string().starts_with(prefix);
  };
  return in("c++/include") || in("runtime/include");
}

// Library mandates are often expressed as dependent static_asserts. Point
// at the requesting declaration or call and keep the exact header location.
// An assertion in the user's own template remains the primary diagnostic.
inline void note_instantiation(Error &error, const CompileRequest &options,
                               const Loc &use, const string &name) {
  if (!use || error.notes.size() >= 24)
    return;
  if (error.code == "E.static_assert" &&
      is_library_location(error.loc, options) &&
      !is_library_location(use, options)) {
    error.notes.emplace_back(error.loc,
                             "library requirement for '" + name + "'");
    error.loc = use;
    return;
  }
  error.notes.emplace_back(use, "in instantiation of '" + name + "'");
}
} // namespace cf::front
