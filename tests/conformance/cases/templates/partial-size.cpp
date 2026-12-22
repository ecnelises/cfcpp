/* cf-test
purpose = "Partial specialization on an array type recovers the bound from the array argument."
clauses = ["temp.class.spec.match"]
mode = "constexpr"
[cxx23]
clauses = ["temp.spec.partial.match"]
[cxx26]
clauses = ["temp.spec.partial.match"]
*/
#include <cstddef>
template<class T> struct Length { static constexpr int value = -1; };
template<class T, std::size_t N> struct Length<T[N]> { static constexpr int value = N; };
static_assert(Length<int>::value == -1);
static_assert(Length<int[42]>::value == 42);
