/* cf-test
purpose = "A repeated inner parameter is more specialized than two unrelated types."
clauses = ["temp.spec.partial.order", "temp.deduct.type"]
mode = "constexpr"
[cxx20]
clauses = ["temp.class.order", "temp.deduct.type"]
*/
struct X {};
template<class> struct Trait { static constexpr int n = 0; };
template<class T, class U, class R, class C> struct Trait<R (C::*)(T, U)> { static constexpr int n = 1; };
template<class T, class R, class C> struct Trait<R (C::*)(T, T)> { static constexpr int n = 42; };
static_assert(Trait<int (X::*)(long, long)>::n == 42);
