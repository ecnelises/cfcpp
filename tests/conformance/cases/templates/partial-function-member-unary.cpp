/* cf-test
purpose = "A fixed unary const member function is more specialized than an arbitrary parameter pack."
clauses = ["temp.spec.partial.order", "temp.deduct.type"]
mode = "constexpr"
[cxx20]
clauses = ["temp.class.order", "temp.deduct.type"]
*/
struct X {};
template<class> struct Trait { static constexpr int n = 0; };
template<class R, class C, class... A> struct Trait<R (C::*)(A...) const> { static constexpr int n = 1; };
template<class T, class R, class C> struct Trait<R (C::*)(T) const> { static constexpr int n = 42; };
static_assert(Trait<int (X::*)(bool) const>::n == 42);
