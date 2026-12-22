/* cf-test
purpose = "A class template-id in a function parameter deduces a type and a non-type argument independently."
clauses = ["temp.deduct.type","temp.deduct.call"]
mode = "constexpr"
*/
#include <array>
template<class T, std::size_t N> constexpr T last(const std::array<T,N>& a) {
    return a[N - 1];
}
constexpr std::array<int,3> a{1,2,42};
static_assert(last(a)==42);
