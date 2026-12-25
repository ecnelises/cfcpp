/* cf-test
purpose = "Matching two independently invented arguments against one repeated parameter tests both deductions"
clauses = ["temp.spec.partial.order", "temp.deduct.type"]
mode = "constexpr"
[cxx20]
clauses = ["temp.class.order", "temp.deduct.type"]
*/
template<class...> struct Pair;
template<class A, class B> struct Pair<A, B> {static constexpr int n = 0;};
template<class A> struct Pair<A, A> {static constexpr int n = 1;};
static_assert(Pair<long, long>::n == 1 && Pair<int, long>::n == 0);
