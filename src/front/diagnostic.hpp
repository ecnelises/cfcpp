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
// Library mandates are often expressed as dependent static_asserts. Point
// at the requesting declaration or call and keep the exact header location.
// An assertion in the user's own template remains the primary diagnostic.
inline void note_instantiation(Error &error, const Options &options,
                               const Loc &use, const string &name) {
  if (!use || error.notes.size() >= 24)
    return;
  if (error.code == "E.static_assert" && !options.resources.empty()) {
    auto prefix =
        (options.resources / "c++/include").lexically_normal().string() + "/";
    if (error.loc.file.starts_with(prefix) && !use.file.starts_with(prefix)) {
      error.notes.emplace_back(error.loc,
                               "library requirement for '" + name + "'");
      error.loc = use;
      return;
    }
  }
  error.notes.emplace_back(use, "in instantiation of '" + name + "'");
}
} // namespace cf::front
