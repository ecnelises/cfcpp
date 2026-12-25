/* cf-test
purpose = "A member function with no parameters wins over a pack that can be empty."
clauses = ["temp.spec.partial.order", "temp.deduct.type"]
mode = "constexpr"
[cxx20]
clauses = ["temp.class.order", "temp.deduct.type"]
*/
struct X {};
template<class> struct Trait { static constexpr int n = 0; };
template<class R, class C> struct Trait<R (C::*)()> { static constexpr int n = 42; };
template<class R, class C, class... A> struct Trait<R (C::*)(A...)> { static constexpr int n = 1; };
static_assert(Trait<int (X::*)()>::n == 42);
