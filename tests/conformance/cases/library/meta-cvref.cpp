/* cf-test
purpose = "Reference collapsing and removal of top-level cv and reference qualifiers preserve the expected types."
clauses = ["meta.trans.cv","meta.trans.ref","meta.trans.other","meta.rel"]
mode = "constexpr"
*/
#include <type_traits>
static_assert(std::is_same_v<std::remove_cvref_t<const volatile int&>, int>);
static_assert(std::is_same_v<typename std::remove_reference<int&&>::type, int>);
static_assert(std::is_same_v<std::add_rvalue_reference_t<int&>, int&>);
