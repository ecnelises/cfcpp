/* cf-test
purpose = "The result and operand types of a member function can require the same deduction."
clauses = ["temp.spec.partial.order", "temp.deduct.type"]
mode = "constexpr"
[cxx20]
clauses = ["temp.class.order", "temp.deduct.type"]
*/
struct X {};
template<class> struct Trait { static constexpr int n = 0; };
template<class R, class C> struct Trait<R (C::*)(R)> { static constexpr int n = 42; };
template<class T, class R, class C> struct Trait<R (C::*)(T)> { static constexpr int n = 1; };
static_assert(Trait<int (X::*)(int)>::n == 42);
