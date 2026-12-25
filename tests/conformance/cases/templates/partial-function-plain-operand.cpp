/* cf-test
purpose = "Compare a function operand pointer to an unconstrained operand type."
clauses = ["temp.spec.partial.order", "temp.deduct.type"]
mode = "constexpr"
[cxx20]
clauses = ["temp.class.order", "temp.deduct.type"]
*/
template<class> struct Trait { static constexpr int n = 0; };
template<class T, class R> struct Trait<R(T *)> { static constexpr int n = 42; };
template<class T, class R> struct Trait<R(T)> { static constexpr int n = 1; };
static_assert(Trait<int(char *)>::n == 42);
