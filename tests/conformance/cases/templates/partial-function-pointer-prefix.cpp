/* cf-test
purpose = "An initial operand restricts a function pointer taking a trailing pack."
clauses = ["temp.spec.partial.order", "temp.deduct.type"]
mode = "constexpr"
[cxx20]
clauses = ["temp.class.order", "temp.deduct.type"]
*/
template<class> struct Trait { static constexpr int n = 0; };
template<class T, class R, class... A> struct Trait<R(*)(T, A...)> { static constexpr int n = 42; };
template<class R, class... A> struct Trait<R(*)(A...)> { static constexpr int n = 1; };
static_assert(Trait<int(*)(int,int)>::n == 42);
