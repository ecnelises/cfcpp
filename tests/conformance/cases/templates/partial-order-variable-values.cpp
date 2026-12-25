/* cf-test
purpose = "A trailing non-type parameter pack can be empty when ordering variable template specializations"
clauses = ["temp.spec.partial.order", "temp.deduct.type"]
mode = "constexpr"
[cxx20]
clauses = ["temp.class.order", "temp.deduct.type"]
*/
template<int...> inline constexpr int value = 0;
template<int N> inline constexpr int value<N> = N;
template<int N, int... Tail> inline constexpr int value<N, Tail...> = N + value<Tail...>;
static_assert(value<40, 2> == 42);
