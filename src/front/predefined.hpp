#pragma once
#include "front/token.hpp"

namespace cf::front {
// [cpp.predefined] Keep the draft revisions independent. A zero means
// that the corresponding edition has no entry for this identifier.
struct LanguageFeature {
  const char *name;
  int cpp20, cpp23, cpp26;
  constexpr int value(int year) const {
    return year >= 26 ? cpp26 : year >= 23 ? cpp23 : cpp20;
  }
};

inline constexpr LanguageFeature language_features[] = {
    {"__cpp_aggregate_bases", 201603, 201603, 201603},
    {"__cpp_aggregate_nsdmi", 201304, 201304, 201304},
    {"__cpp_aggregate_paren_init", 201902, 201902, 201902},
    {"__cpp_alias_templates", 200704, 200704, 200704},
    {"__cpp_aligned_new", 201606, 201606, 201606},
    {"__cpp_attributes", 200809, 200809, 200809},
    {"__cpp_auto_cast", 0, 202110, 202110},
    {"__cpp_binary_literals", 201304, 201304, 201304},
    {"__cpp_capture_star_this", 201603, 201603, 201603},
    {"__cpp_char8_t", 201811, 202207, 202207},
    {"__cpp_concepts", 201907, 202002, 202002},
    {"__cpp_conditional_explicit", 201806, 201806, 201806},
    {"__cpp_consteval", 201811, 202211, 202211},
    {"__cpp_constexpr", 201907, 202211, 202406},
    {"__cpp_constexpr_dynamic_alloc", 201907, 201907, 201907},
    {"__cpp_constexpr_exceptions", 0, 0, 202411},
    {"__cpp_constexpr_in_decltype", 201711, 201711, 201711},
    {"__cpp_constexpr_virtual_inheritance", 0, 0, 202506},
    {"__cpp_constinit", 201907, 201907, 201907},
    {"__cpp_contracts", 0, 0, 202502},
    {"__cpp_decltype", 200707, 200707, 200707},
    {"__cpp_decltype_auto", 201304, 201304, 201304},
    {"__cpp_deduction_guides", 201907, 201907, 202207},
    {"__cpp_delegating_constructors", 200604, 200604, 200604},
    {"__cpp_deleted_function", 0, 0, 202403},
    {"__cpp_designated_initializers", 201707, 201707, 201707},
    {"__cpp_enumerator_attributes", 201411, 201411, 201411},
    {"__cpp_expansion_statements", 0, 0, 202506},
    {"__cpp_explicit_this_parameter", 0, 202110, 202110},
    {"__cpp_fold_expressions", 201603, 201603, 201603},
    {"__cpp_generic_lambdas", 201707, 201707, 201707},
    {"__cpp_guaranteed_copy_elision", 201606, 201606, 201606},
    {"__cpp_hex_float", 201603, 201603, 201603},
    {"__cpp_if_consteval", 0, 202106, 202106},
    {"__cpp_if_constexpr", 201606, 201606, 201606},
    {"__cpp_impl_coroutine", 201902, 201902, 201902},
    {"__cpp_impl_destroying_delete", 201806, 201806, 201806},
    {"__cpp_impl_reflection", 0, 0, 202603},
    {"__cpp_impl_three_way_comparison", 201907, 201907, 201907},
    {"__cpp_implicit_move", 0, 202207, 202207},
    {"__cpp_inheriting_constructors", 201511, 201511, 201511},
    {"__cpp_init_captures", 201803, 201803, 201803},
    {"__cpp_initializer_lists", 200806, 200806, 200806},
    {"__cpp_inline_variables", 201606, 201606, 201606},
    {"__cpp_lambdas", 200907, 200907, 200907},
    {"__cpp_modules", 201907, 201907, 201907},
    {"__cpp_multidimensional_subscript", 0, 202211, 202211},
    {"__cpp_named_character_escapes", 0, 202207, 202207},
    {"__cpp_namespace_attributes", 201411, 201411, 201411},
    {"__cpp_noexcept_function_type", 201510, 201510, 201510},
    {"__cpp_nontype_template_args", 201911, 201911, 201911},
    {"__cpp_nontype_template_parameter_auto", 201606, 201606, 201606},
    {"__cpp_nsdmi", 200809, 200809, 200809},
    {"__cpp_pack_indexing", 0, 0, 202311},
    {"__cpp_placeholder_variables", 0, 0, 202306},
    {"__cpp_pp_embed", 0, 0, 202502},
    {"__cpp_range_based_for", 201603, 202211, 202211},
    {"__cpp_raw_strings", 200710, 200710, 200710},
    {"__cpp_ref_qualifiers", 200710, 200710, 200710},
    {"__cpp_return_type_deduction", 201304, 201304, 201304},
    {"__cpp_rvalue_references", 200610, 200610, 200610},
    {"__cpp_size_t_suffix", 0, 202011, 202011},
    {"__cpp_sized_deallocation", 201309, 201309, 201309},
    {"__cpp_static_assert", 201411, 201411, 202306},
    {"__cpp_static_call_operator", 0, 202207, 202207},
    {"__cpp_structured_bindings", 201606, 201606, 202411},
    {"__cpp_template_parameters", 0, 0, 202502},
    {"__cpp_template_template_args", 201611, 201611, 201611},
    {"__cpp_threadsafe_static_init", 200806, 200806, 200806},
    {"__cpp_trivial_union", 0, 0, 202603},
    {"__cpp_unicode_characters", 200704, 200704, 200704},
    {"__cpp_unicode_literals", 200710, 200710, 200710},
    {"__cpp_user_defined_literals", 200809, 200809, 200809},
    {"__cpp_using_enum", 201907, 201907, 201907},
    {"__cpp_variable_templates", 201304, 201304, 201304},
    {"__cpp_variadic_friend", 0, 0, 202403},
    {"__cpp_variadic_templates", 200704, 200704, 200704},
    {"__cpp_variadic_using", 201611, 201611, 201611},
};

inline constexpr LanguageFeature standard_attributes[] = {
    {"assume", 0, 202207, 202207},
    {"carries_dependency", 200809, 200809, 0},
    {"deprecated", 201309, 201309, 201309},
    {"fallthrough", 201603, 201603, 201603},
    {"indeterminate", 0, 0, 202403},
    {"likely", 201803, 201803, 201803},
    {"maybe_unused", 201603, 201603, 201603},
    {"no_unique_address", 201803, 201803, 201803},
    {"nodiscard", 201907, 201907, 201907},
    {"noreturn", 200809, 200809, 200809},
    {"unlikely", 201803, 201803, 201803}};
inline int attribute_version(string_view name, int year) {
  for (auto &a : standard_attributes)
    if (name == a.name)
      return a.value(year);
  return 0;
}
// The parser and __has_builtin must recognize the same GNU atomic
// spellings. Only advertise operations backed by the target-independent IR.
inline string_view sync_update(string_view name) {
  constexpr string_view prefix = "__sync_", before = "fetch_and_",
                        after = "_and_fetch";
  if (!name.starts_with(prefix))
    return {};
  name.remove_prefix(prefix.size());
  if (name.starts_with(before))
    name.remove_prefix(before.size());
  else if (name.ends_with(after))
    name.remove_suffix(after.size());
  else
    return {};
  if (name == "add" || name == "sub" || name == "and" || name == "or" ||
      name == "xor" || name == "nand")
    return name;
  return {};
}
inline bool sync_builtin(string_view name) {
  return !sync_update(name).empty() || name == "__sync_synchronize" ||
         name == "__sync_val_compare_and_swap" ||
         name == "__sync_bool_compare_and_swap" ||
         name == "__sync_lock_test_and_set" || name == "__sync_lock_release";
}
void check_macro_name(const Token &origin, int year, bool object_like);
} // namespace cf::front
