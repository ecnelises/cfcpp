#pragma once
#include "tools/options.hpp"

namespace cf::front {
// Failure to form the immediate signature can remove an overload or
// deduction guide. Errors in a nested instantiation retain their notes
// and must propagate to the user.
inline bool invalid_signature(const Error &e) {
  return e.notes.empty() &&
         (e.code == "E.template.disabled" || e.code == "E.template" ||
          e.code == "E.lookup.type" || e.code == "E.type.array" ||
          e.code == "E.type.reference" || e.code == "E.type.conversion" ||
          e.code == "E.member.access" || e.code == "E.trait");
}
// Both resource trees can contain C++ function templates, including
// the global checked arithmetic functions in <stdckdint.h>.
inline bool is_library_location(const Loc &where, const Options &options) {
  if (options.resources.empty())
    return false;
  auto in = [&](const char *directory) {
    auto prefix =
        (options.resources / directory).lexically_normal().string() + "/";
    return where.file.starts_with(prefix);
  };
  return in("c++/include") || in("runtime/include");
}

// Library mandates are often expressed as dependent static_asserts. Point
// at the requesting declaration or call and keep the exact header location.
// An assertion in the user's own template remains the primary diagnostic.
inline void note_instantiation(Error &error, const Options &options,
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
