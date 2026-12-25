/* cf-test
purpose = "A fixed first operand restricts an otherwise unbounded member signature."
clauses = ["temp.spec.partial.order", "temp.deduct.type"]
mode = "constexpr"
[cxx20]
clauses = ["temp.class.order", "temp.deduct.type"]
*/
struct X {};
template<class> struct Trait { static constexpr int n = 0; };
template<class T, class R, class C, class... A> struct Trait<R (C::*)(T, A...)> { static constexpr int n = 42; };
template<class R, class C, class... A> struct Trait<R (C::*)(A...)> { static constexpr int n = 1; };
static_assert(Trait<short (X::*)(int, char)>::n == 42);
