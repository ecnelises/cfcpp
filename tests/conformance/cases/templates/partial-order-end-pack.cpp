/* cf-test
purpose = "A single argument selects the fixed specialization ahead of an otherwise identical variadic pattern"
clauses = ["temp.spec.partial.order", "temp.deduct.type"]
mode = "constexpr"
[cxx20]
clauses = ["temp.class.order", "temp.deduct.type"]
*/
template<class...> struct Chain { static constexpr int n = 0; };
template<class T> struct Chain<T> { static constexpr int n = 42; };
template<class T, class... Tail> struct Chain<T, Tail...> {
  static constexpr int n = Chain<Tail...>::n + 1;
};
static_assert(Chain<>::n == 0);
static_assert(Chain<int>::n == 42);
static_assert(Chain<char, int, double>::n == 44);
