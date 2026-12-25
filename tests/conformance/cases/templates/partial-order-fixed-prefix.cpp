/* cf-test
purpose = "A longer fixed prefix restricts the length of a trailing pack"
clauses = ["temp.spec.partial.order", "temp.deduct.type"]
mode = "constexpr"
[cxx20]
clauses = ["temp.class.order", "temp.deduct.type"]
*/
template<class...> struct Count { static constexpr int n = 0; };
template<class T, class... U> struct Count<T,U...> { static constexpr int n = 1; };
template<class T, class X, class... U> struct Count<T,X,U...> { static constexpr int n = 2; };
static_assert(Count<int>::n == 1 && Count<int, int>::n == 2);
static_assert(Count<int, int, int>::n == 2);
