/* cf-test
purpose = "Compare fixed and variadic operand lists within an lvalue-qualified member pointer."
clauses = ["temp.spec.partial.order", "temp.deduct.type"]
mode = "constexpr"
[cxx20]
clauses = ["temp.class.order", "temp.deduct.type"]
*/
struct X {};
template<class> struct Trait { static constexpr int n = 0; };
template<class R, class C, class... A> struct Trait<R (C::*)(A...) &> { static constexpr int n = 1; };
template<class T, class U, class R, class C> struct Trait<R (C::*)(T, U) &> { static constexpr int n = 42; };
static_assert(Trait<void (X::*)(char, int) &>::n == 42);
