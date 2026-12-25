/* cf-test
purpose = "A precise member function signature beats a pattern accepting any data or function member."
clauses = ["temp.spec.partial.order", "temp.deduct.type"]
mode = "constexpr"
[cxx20]
clauses = ["temp.class.order", "temp.deduct.type"]
*/
struct X {};
template<class> struct Trait { static constexpr int n = 0; };
template<class T, class R, class C> struct Trait<R (C::*)(T)> { static constexpr int n = 42; };
template<class R, class C> struct Trait<R C::*> { static constexpr int n = 1; };
static_assert(Trait<int (X::*)(char)>::n == 42);
