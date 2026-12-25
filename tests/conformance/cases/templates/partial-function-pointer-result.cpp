/* cf-test
purpose = "Binding the operand of a function pointer to the result type narrows the pattern."
clauses = ["temp.spec.partial.order", "temp.deduct.type"]
mode = "constexpr"
[cxx20]
clauses = ["temp.class.order", "temp.deduct.type"]
*/
template<class> struct Trait { static constexpr int n = 0; };
template<class T, class R> struct Trait<R(*)(T)> { static constexpr int n = 1; };
template<class R> struct Trait<R(*)(R)> { static constexpr int n = 42; };
static_assert(Trait<int(*)(int)>::n == 42);
