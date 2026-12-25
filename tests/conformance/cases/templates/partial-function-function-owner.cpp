/* cf-test
purpose = "A general member pattern can bind a qualified function type independently of its class."
clauses = ["temp.spec.partial.order", "temp.deduct.type"]
mode = "constexpr"
[cxx20]
clauses = ["temp.class.order", "temp.deduct.type"]
*/
struct X {};
template<class> struct Trait { static constexpr int n = 0; };
template<class R, class C> struct Trait<R C::*> { static constexpr int n = 1; };
template<class R> struct Trait<R X::*> { static constexpr int n = 42; };
static_assert(Trait<int (X::*)(char)>::n == 42);
