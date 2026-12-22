/* cf-test
purpose = "Only the transparent specializations expose is_transparent along with identity and ranges predicates"
clauses = ["func.identity","comparisons","arithmetic.operations"]
mode = "constexpr"
*/
#include <functional>
template <class F>
concept Transparent = requires { typename F::is_transparent; };
static_assert(Transparent<std::identity> && Transparent<std::plus<>>);
static_assert(Transparent<std::ranges::less> && Transparent<std::less<void>>);
static_assert(!Transparent<std::plus<int>> && !Transparent<std::less<int>>);
