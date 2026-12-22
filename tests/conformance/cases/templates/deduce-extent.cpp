/* cf-test
purpose = "An array reference retains its bound and element type in function template argument deduction."
clauses = ["temp.deduct.type","temp.deduct.call"]
mode = "constexpr"
*/
#include <cstddef>
template<class T, std::size_t N> constexpr int size_of(const T (&x)[N]) {
    return N * sizeof(T);
}
static_assert(size_of("abc") == 4);
constexpr int data[2]{};
static_assert(size_of(data) == sizeof(data));
