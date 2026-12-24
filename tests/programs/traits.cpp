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
// Reducing is_same<A, B> to a bool_constant alias loses both arguments.
template <class A, class B>
constexpr bool deduce_trait(std::is_same<A, B>) {
    return std::is_same_v<A, int> && std::is_same_v<B, const int>;
}
static_assert(deduce_trait(std::is_same<int, const int>{}));
static_assert(!deduce_trait(std::is_same<const int, int>{}));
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

template <class T> int call(T x) { return via_adl(x); }
namespace scopes {
struct Tag {};
using Outer = Tag;
template <class T> int via_adl(T) { return 2; }
int probe() {
    struct Tag *outer = nullptr;
    static_assert(std::is_same_v<decltype(outer), Outer*>);
    static_assert(std::is_same_v<Tag, Outer>);
    struct Tag;
    using Inner = Tag;
    static_assert(!std::is_same_v<Tag, Outer>);
    struct Tag {
        Tag() : value(40) {}
        int value;
        int read() { return value; }
    };
    static_assert(std::is_same_v<Tag, Inner>);
    Tag local;
    {
        struct Tag { int read() { return 3; } };
        static_assert(!std::is_same_v<Tag, Inner>);
        if (Tag{}.read() != 3) return 0;
    }
    return local.read() + call(local);
}
}
int main() {
    return std::is_constant_evaluated() ? 1 : scopes::probe();
}
