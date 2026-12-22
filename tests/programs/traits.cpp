#include <array>
#include <type_traits>
enum class Status : unsigned short { ok = 42 };
struct Test {
    int a;
    double b;
};
static_assert(std::is_same_v<std::underlying_type_t<Status>, unsigned short>);
static_assert(std::is_same_v<std::remove_cvref_t<const volatile int&>, int>);
static_assert(std::is_same_v<std::conditional_t<true, int, unsigned>, int>);
static_assert(std::is_same_v<std::add_pointer_t<int&>, int*>);
static_assert(std::is_same_v<std::decay_t<const int[4]>, const int*>);
static_assert(std::is_same_v<std::array<int, 3>::value_type, int>);
static_assert(std::is_same_v<std::common_type_t<int, double>, double>);
static_assert(std::is_integral<int>::value && !std::is_integral_v<double>);
static_assert(std::is_trivially_copyable_v<Test> && std::is_aggregate_v<Test>);
static_assert(std::extent_v<int[2][4], 1> == 4);
static_assert(std::rank_v<double[3][5]> == 2);
static_assert(std::is_lvalue_reference_v<int&> && !std::is_reference_v<int>);
static_assert(std::is_unsigned_v<bool> && std::is_signed_v<float>);
static_assert(std::is_convertible_v<int, long> && !std::is_convertible_v<double*, int*>);
static_assert(std::is_copy_constructible_v<int>);
static_assert(std::is_constant_evaluated());
template <class T>
concept Number = std::is_arithmetic_v<T>;
static_assert(Number<int> && !Number<Test>);
int main() {
    return std::is_constant_evaluated() ? 1 : 42;
}
