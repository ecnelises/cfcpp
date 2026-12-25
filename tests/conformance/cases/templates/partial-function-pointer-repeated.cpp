/* cf-test
purpose = "Repeated function pointer operands impose a single consistent deduction."
clauses = ["temp.spec.partial.order", "temp.deduct.type"]
mode = "constexpr"
[cxx20]
clauses = ["temp.class.order", "temp.deduct.type"]
*/
template<class> struct Trait { static constexpr int n = 0; };
template<class T, class R> struct Trait<R(*)(T,T)> { static constexpr int n = 42; };
template<class T, class U, class R> struct Trait<R(*)(T,U)> { static constexpr int n = 1; };
static_assert(Trait<int(*)(int,int)>::n == 42);
