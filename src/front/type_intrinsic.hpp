#pragma once
#include "front/token.hpp"

namespace cf::front {
// The public spellings are shared by the preprocessor, declaration
// lookahead and the type-id parser. Keep private library selectors out of
// __has_builtin even if they use the same semantic operation.
enum class IntrinsicForm { None, Unary, Binary, Construction, Transform };

inline IntrinsicForm type_intrinsic(string_view name) {
  if (!name.starts_with("__"))
    return IntrinsicForm::None;
  if (name == "__builtin_is_implicit_lifetime")
    return IntrinsicForm::Unary;
  name.remove_prefix(2);
  constexpr string_view transform[] = {"underlying_type",
                                       "make_signed",
                                       "make_unsigned",
                                       "add_pointer",
                                       "add_lvalue_reference",
                                       "add_rvalue_reference",
                                       "decay",
                                       "remove_const",
                                       "remove_volatile",
                                       "remove_cv",
                                       "remove_cvref",
                                       "remove_pointer",
                                       "remove_reference_t",
                                       "remove_extent",
                                       "remove_all_extents",
                                       "remove_reference"};
  for (auto item : transform)
    if (name == item)
      return IntrinsicForm::Transform;
  constexpr string_view multi[] = {"is_constructible",
                                   "is_trivially_constructible",
                                   "is_nothrow_constructible"};
  for (auto item : multi)
    if (name == item)
      return IntrinsicForm::Construction;
  constexpr string_view two[] = {"is_same",
                                 "is_same_as",
                                 "is_base_of",
                                 "is_layout_compatible",
                                 "is_pointer_interconvertible_base_of",
                                 "is_convertible",
                                 "is_convertible_to",
                                 "is_nothrow_convertible",
                                 "reference_constructs_from_temporary",
                                 "reference_converts_from_temporary",
                                 "is_assignable",
                                 "is_trivially_assignable",
                                 "is_nothrow_assignable"};
  for (auto item : two)
    if (name == item)
      return IntrinsicForm::Binary;
  constexpr string_view one[] = {"is_integral",
                                 "is_floating_point",
                                 "is_enum",
                                 "is_scoped_enum",
                                 "is_union",
                                 "is_class",
                                 "is_arithmetic",
                                 "is_fundamental",
                                 "is_scalar",
                                 "is_compound",
                                 "is_signed",
                                 "is_unsigned",
                                 "is_literal_type",
                                 "is_trivial",
                                 "is_trivially_copyable",
                                 "has_unique_object_representations",
                                 "is_destructible",
                                 "is_nothrow_destructible",
                                 "is_trivially_destructible",
                                 "is_polymorphic",
                                 "is_abstract",
                                 "is_final",
                                 "has_virtual_destructor",
                                 "is_standard_layout",
                                 "is_empty",
                                 "is_aggregate",
                                 "is_void",
                                 "is_nullptr",
                                 "is_array",
                                 "is_bounded_array",
                                 "is_unbounded_array",
                                 "is_pointer",
                                 "is_reference",
                                 "is_lvalue_reference",
                                 "is_rvalue_reference",
                                 "is_member_pointer",
                                 "is_member_function_pointer",
                                 "is_member_object_pointer",
                                 "is_const",
                                 "is_volatile",
                                 "is_function",
                                 "is_object",
                                 "is_pod"};
  for (auto item : one)
    if (name == item)
      return IntrinsicForm::Unary;
  return IntrinsicForm::None;
}

inline bool builtin_type_template(string_view name) {
  if (name.starts_with("::"))
    name.remove_prefix(2);
  return name == "__make_integer_seq" || name == "__type_pack_element";
}

inline bool type_transform(const Token &t) {
  return t.is("__builtin_cfcpp_type") ||
         type_intrinsic(t.text) == IntrinsicForm::Transform;
}
inline bool type_predicate(string_view name) {
  auto form = type_intrinsic(name);
  return form != IntrinsicForm::None && form != IntrinsicForm::Transform;
}
} // namespace cf::front
