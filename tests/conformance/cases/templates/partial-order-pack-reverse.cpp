/* cf-test
purpose = "The fixed pattern wins independently of declaration order"
clauses = ["temp.spec.partial.order", "temp.deduct.type"]
mode = "constexpr"
[cxx20]
clauses = ["temp.class.order", "temp.deduct.type"]
*/
template<class... T> inline constexpr int rank = 0;
template<class A, class... R> inline constexpr int rank<A, R...> = 1;
template<class B> inline constexpr int rank<B> = 2;
static_assert(rank<> == 0 && rank<int> == 2 && rank<int, short> == 1);
