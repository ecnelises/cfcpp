// Compile with the installed Microsoft headers and UCRT include paths.
// Exercise their actual definitions and vendor-specific type queries.
#include <concepts>
#include <type_traits>

struct Item {
  int value;
  int __vectorcall add(int x) const noexcept { return x + value; }
};
struct Prefix {
  int key;
  double more;
};
struct Derived : Item {};
using Function = int __vectorcall(int, float);
using Method = decltype(&Item::add);

static_assert(std::is_function_v<Function>);
static_assert(std::is_same_v<std::remove_pointer_t<Function *>, Function>);
static_assert(!std::is_same_v<Function *, int (*)(int, float)>);
static_assert(std::is_member_function_pointer_v<Method>);
static_assert(std::is_invocable_r_v<int, Method, Item, int>);
static_assert(!std::is_invocable_v<Method, int>);
static_assert(std::is_same_v<std::invoke_result_t<Method, Item, int>, int>);
static_assert(std::is_constructible_v<Item, int>);
static_assert(std::is_trivially_copyable_v<Item> &&
              std::is_standard_layout_v<Item>);
static_assert(std::is_assignable_v<Item &, Item>);
static_assert(std::is_nothrow_assignable_v<Item &, Item>);
static_assert(std::is_trivially_default_constructible_v<Item>);
static_assert(std::is_nothrow_destructible_v<Item>);
static_assert(std::is_base_of_v<Item, Derived>);
static_assert(std::is_pointer_interconvertible_base_of_v<Item, Derived>);
static_assert(std::is_pointer_interconvertible_with_class(&Item::value));
static_assert(!std::is_pointer_interconvertible_with_class(&Prefix::more));
static_assert(std::is_corresponding_member(&Item::value, &Prefix::key));
static_assert(!std::is_corresponding_member(&Item::value, &Prefix::more));
static_assert(std::rank_v<int[2][3]> == 2 && std::extent_v<int[2][3], 1> == 3);
static_assert(std::same_as<std::remove_cvref_t<const int &>, int>);
static_assert(std::convertible_to<int, double>);
static_assert(std::regular<int> && std::totally_ordered<int>);

template <std::integral T> constexpr T sum(T a, T b) { return a + b; }
template <class T, std::enable_if_t<std::is_integral_v<T>, int> = 0>
int twice(T x) {
  return sum(x, x);
}

int main() {
  Item item{2};
  Method m = &Item::add;
  return (item.*m)(twice(20));
}
