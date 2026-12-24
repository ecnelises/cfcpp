/* cf-test
purpose = "Check the values and long literal types of the C++20 language feature macros."
clauses = ["cpp.predefined"]
mode = "constexpr"
years = [20]
*/
constexpr bool feature(long n, long expected) { return n == expected; }
constexpr bool feature(int, long) { return false; }
static_assert(feature(__cpp_aggregate_bases, 201603L));
static_assert(feature(__cpp_aggregate_nsdmi, 201304L));
static_assert(feature(__cpp_aggregate_paren_init, 201902L));
static_assert(feature(__cpp_alias_templates, 200704L));
static_assert(feature(__cpp_aligned_new, 201606L));
static_assert(feature(__cpp_attributes, 200809L));
static_assert(feature(__cpp_binary_literals, 201304L));
static_assert(feature(__cpp_capture_star_this, 201603L));
static_assert(feature(__cpp_char8_t, 201811L));
static_assert(feature(__cpp_concepts, 201907L));
static_assert(feature(__cpp_conditional_explicit, 201806L));
static_assert(feature(__cpp_consteval, 201811L));
static_assert(feature(__cpp_constexpr, 201907L));
static_assert(feature(__cpp_constexpr_dynamic_alloc, 201907L));
static_assert(feature(__cpp_constexpr_in_decltype, 201711L));
static_assert(feature(__cpp_constinit, 201907L));
static_assert(feature(__cpp_decltype, 200707L));
static_assert(feature(__cpp_decltype_auto, 201304L));
static_assert(feature(__cpp_deduction_guides, 201907L));
static_assert(feature(__cpp_delegating_constructors, 200604L));
static_assert(feature(__cpp_designated_initializers, 201707L));
static_assert(feature(__cpp_enumerator_attributes, 201411L));
static_assert(feature(__cpp_fold_expressions, 201603L));
static_assert(feature(__cpp_generic_lambdas, 201707L));
static_assert(feature(__cpp_guaranteed_copy_elision, 201606L));
static_assert(feature(__cpp_hex_float, 201603L));
static_assert(feature(__cpp_if_constexpr, 201606L));
static_assert(feature(__cpp_impl_coroutine, 201902L));
static_assert(feature(__cpp_impl_destroying_delete, 201806L));
static_assert(feature(__cpp_impl_three_way_comparison, 201907L));
static_assert(feature(__cpp_inheriting_constructors, 201511L));
static_assert(feature(__cpp_init_captures, 201803L));
static_assert(feature(__cpp_initializer_lists, 200806L));
static_assert(feature(__cpp_inline_variables, 201606L));
static_assert(feature(__cpp_lambdas, 200907L));
static_assert(feature(__cpp_modules, 201907L));
static_assert(feature(__cpp_namespace_attributes, 201411L));
static_assert(feature(__cpp_noexcept_function_type, 201510L));
static_assert(feature(__cpp_nontype_template_args, 201911L));
static_assert(feature(__cpp_nontype_template_parameter_auto, 201606L));
static_assert(feature(__cpp_nsdmi, 200809L));
static_assert(feature(__cpp_range_based_for, 201603L));
static_assert(feature(__cpp_raw_strings, 200710L));
static_assert(feature(__cpp_ref_qualifiers, 200710L));
static_assert(feature(__cpp_return_type_deduction, 201304L));
static_assert(feature(__cpp_rvalue_references, 200610L));
static_assert(feature(__cpp_sized_deallocation, 201309L));
static_assert(feature(__cpp_static_assert, 201411L));
static_assert(feature(__cpp_structured_bindings, 201606L));
static_assert(feature(__cpp_template_template_args, 201611L));
static_assert(feature(__cpp_threadsafe_static_init, 200806L));
static_assert(feature(__cpp_unicode_characters, 200704L));
static_assert(feature(__cpp_unicode_literals, 200710L));
static_assert(feature(__cpp_user_defined_literals, 200809L));
static_assert(feature(__cpp_using_enum, 201907L));
static_assert(feature(__cpp_variable_templates, 201304L));
static_assert(feature(__cpp_variadic_templates, 200704L));
static_assert(feature(__cpp_variadic_using, 201611L));

#ifdef __cpp_auto_cast
#error __cpp_auto_cast declared too early
#endif
#ifdef __cpp_constexpr_exceptions
#error __cpp_constexpr_exceptions declared too early
#endif
#ifdef __cpp_constexpr_virtual_inheritance
#error __cpp_constexpr_virtual_inheritance declared too early
#endif
#ifdef __cpp_contracts
#error __cpp_contracts declared too early
#endif
#ifdef __cpp_deleted_function
#error __cpp_deleted_function declared too early
#endif
#ifdef __cpp_expansion_statements
#error __cpp_expansion_statements declared too early
#endif
#ifdef __cpp_explicit_this_parameter
#error __cpp_explicit_this_parameter declared too early
#endif
#ifdef __cpp_if_consteval
#error __cpp_if_consteval declared too early
#endif
#ifdef __cpp_impl_reflection
#error __cpp_impl_reflection declared too early
#endif
#ifdef __cpp_implicit_move
#error __cpp_implicit_move declared too early
#endif
#ifdef __cpp_multidimensional_subscript
#error __cpp_multidimensional_subscript declared too early
#endif
#ifdef __cpp_named_character_escapes
#error __cpp_named_character_escapes declared too early
#endif
#ifdef __cpp_pack_indexing
#error __cpp_pack_indexing declared too early
#endif
#ifdef __cpp_placeholder_variables
#error __cpp_placeholder_variables declared too early
#endif
#ifdef __cpp_pp_embed
#error __cpp_pp_embed declared too early
#endif
#ifdef __cpp_size_t_suffix
#error __cpp_size_t_suffix declared too early
#endif
#ifdef __cpp_static_call_operator
#error __cpp_static_call_operator declared too early
#endif
#ifdef __cpp_template_parameters
#error __cpp_template_parameters declared too early
#endif
#ifdef __cpp_trivial_union
#error __cpp_trivial_union declared too early
#endif
#ifdef __cpp_variadic_friend
#error __cpp_variadic_friend declared too early
#endif
