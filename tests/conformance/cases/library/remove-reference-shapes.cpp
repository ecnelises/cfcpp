/* cf-test
purpose = "Strip references while preserving array bounds, cv qualifiers and function types"
clauses = ["meta.trans.ref", "meta.trans.other", "meta.rel"]
mode = "constexpr"
*/
#include <type_traits>
using A = const volatile int[3];
using F = int(double) noexcept;
struct Incomplete;
static_assert(std::is_same_v<std::remove_reference_t<A &>, A>);
static_assert(std::is_same_v<std::remove_reference_t<A &&>, A>);
static_assert(std::is_same_v<std::remove_cvref_t<A &&>, int[3]>);
static_assert(std::is_same_v<std::remove_reference_t<F &>, F>);
static_assert(!std::is_same_v<F, int(double)>);
static_assert(std::is_same_v<std::remove_reference_t<void>, void>);
static_assert(std::is_same_v<std::remove_reference_t<Incomplete &&>, Incomplete>);
static_assert(std::is_same_v<std::type_identity_t<const int &>, const int &>);
static_assert(!std::is_same_v<const int, int>);
static_assert(!std::is_same_v<int &, int &&>);
