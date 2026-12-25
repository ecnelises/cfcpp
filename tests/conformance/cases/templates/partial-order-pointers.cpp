/* cf-test
purpose = "More restrictive element type at a fixed position wins over fixed arity"
clauses = ["temp.spec.partial.order", "temp.deduct.type"]
mode = "constexpr"
[cxx20]
clauses = ["temp.class.order", "temp.deduct.type"]
*/
template<class T, class... U> struct Pick;
template<class T, class V, class... R> struct Pick<T,V*,R...> { static constexpr int n = 1; };
template<class T, class V> struct Pick<T,V> { static constexpr int n = 2; };
static_assert(Pick<int, int*>::n == 1);
static_assert(Pick<int, int>::n == 2);
