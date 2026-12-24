/* cf-test
purpose = "Reference and pointer transformations preserve non-referenceable function types and collapse references"
clauses = ["meta.trans.ref", "meta.trans.ptr", "meta.trans.other", "meta.unary.cat", "meta.unary.comp", "dcl.fct"]
mode = "constexpr"
*/
#include <type_traits>
using F = int(double) noexcept;
using G = int(double) const volatile && noexcept;
using V = const volatile void;
static_assert(std::is_function_v<G> && !std::is_const_v<G> && !std::is_volatile_v<G>);
static_assert(!std::is_object_v<F> && !std::is_function_v<F &>);
static_assert(std::is_same_v<std::add_cv_t<F>, F>);
static_assert(std::is_same_v<std::add_lvalue_reference_t<G>, G>);
static_assert(std::is_same_v<std::add_rvalue_reference_t<G>, G>);
static_assert(std::is_same_v<std::add_pointer_t<G>, G>);
static_assert(std::is_same_v<std::decay_t<G>, G>);
static_assert(std::is_same_v<std::add_lvalue_reference_t<V>, V>);
static_assert(std::is_same_v<std::add_rvalue_reference_t<V>, V>);
static_assert(std::is_same_v<std::add_pointer_t<V>, V *>);
static_assert(std::is_same_v<std::add_lvalue_reference_t<F>, F &>);
static_assert(std::is_same_v<std::add_rvalue_reference_t<F>, F &&>);
static_assert(std::is_same_v<std::decay_t<F &>, F *>);
static_assert(std::is_same_v<std::add_rvalue_reference_t<int &>, int &>);
static_assert(std::is_same_v<std::add_lvalue_reference_t<int &&>, int &>);
static_assert(std::is_same_v<std::add_rvalue_reference_t<int &&>, int &&>);
static_assert(std::is_lvalue_reference_v<F &> && std::is_rvalue_reference_v<F &&>);
static_assert(std::is_reference_v<int &&> && !std::is_reference_v<G>);
