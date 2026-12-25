/* cf-test
purpose = "Compare the inner pointer instead of counting the outer member declarator."
clauses = ["temp.spec.partial.order", "temp.deduct.type"]
mode = "constexpr"
[cxx20]
clauses = ["temp.class.order", "temp.deduct.type"]
*/
struct X {};
template<class> struct Trait { static constexpr int n = 0; };
template<class T, class R, class C> struct Trait<R (C::*)(T)> { static constexpr int n = 1; };
template<class T, class R, class C> struct Trait<R (C::*)(T *)> { static constexpr int n = 42; };
static_assert(Trait<long (X::*)(int *)>::n == 42);
