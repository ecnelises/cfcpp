/* cf-test
purpose = "An integral first operand restricts a function pointer pattern."
clauses = ["temp.spec.partial.order", "temp.deduct.type"]
mode = "constexpr"
[cxx20]
clauses = ["temp.class.order", "temp.deduct.type"]
*/
template<class> struct Trait { static constexpr int n = 0; };
template<class T, class U, class R> struct Trait<R(*)(T,U)> { static constexpr int n = 1; };
template<class U, class R> struct Trait<R(*)(int,U)> { static constexpr int n = 42; };
static_assert(Trait<int(*)(int,char)>::n == 42);
