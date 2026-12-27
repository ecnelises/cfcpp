/* cf-test
purpose = "Array construction traits use the known bound and distinguish copy-initialized elements from the value-initialized tail."
clauses = ["meta.unary.prop", "dcl.init", "dcl.array"]
mode = "constexpr"
*/
#include <type_traits>
struct Item { Item(int) noexcept; };
struct Explicit { explicit Explicit(int) noexcept; };
struct Risk { Risk(int); Risk() noexcept; };
static_assert(std::is_constructible_v<int[2], int, double>);
static_assert(!std::is_constructible_v<int[2], int, int, int>);
static_assert(std::is_trivially_constructible_v<int[3], int, int>);
static_assert(std::is_nothrow_constructible_v<int[2], long>);
static_assert(!std::is_constructible_v<int[], int>);
static_assert(!std::is_constructible_v<Item[2], int>);
static_assert(std::is_nothrow_constructible_v<Item[2], int, int>);
static_assert(!std::is_constructible_v<Explicit[2], int, int>);
static_assert(std::is_constructible_v<Risk[3], int>);
static_assert(!std::is_nothrow_constructible_v<Risk[3], int>);
