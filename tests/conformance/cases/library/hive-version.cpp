/* cf-test
purpose = "Expose the C++26 feature, block limits and allocator-aware types."
clauses = ["hive.syn", "hive.overview", "hive.capacity"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <version>
static_assert(__cpp_lib_hive == 202502L);
#include <hive>
#include <memory>
using namespace std;
using H = hive<long>;
static_assert(is_same_v<H::pointer, long *> &&
              is_same_v<H::const_pointer, const long *>);
static_assert(uses_allocator_v<H, allocator<long>>);
static_assert(is_nothrow_move_constructible_v<H> &&
              is_nothrow_move_assignable_v<H>);
static_assert(is_nothrow_swappable_v<H>);
constexpr auto l = H::block_capacity_hard_limits();
static_assert(H::is_within_hard_limits(H::block_capacity_default_limits()));
static_assert(!H::is_within_hard_limits({l.min + 1, l.min}));
static_assert(H::is_within_hard_limits(l));
static_assert(!H::is_within_hard_limits({0, l.max}));
template <class T>
concept Equal = requires(T x, T y) { x == y; };
static_assert(!Equal<H>);
int main() { return H().empty() ? 42 : 1; }
