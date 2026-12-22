/* cf-test
purpose = "Non-empty braced lists can deduce an array bound or the element type of initializer_list."
clauses = ["temp.deduct.call"]
mode = "constexpr"
*/
#include <initializer_list>
#include <cstddef>
template<class T> constexpr int f(std::initializer_list<T> x) { return x.size(); }
template<class T, std::size_t N> constexpr int n(const T(&a)[N]) { return N; }
static_assert(f({1,2,3})==3);
static_assert(n({42})==1);
