/* cf-test
purpose = "A pack may supply distinct types after a fixed integer operand."
clauses = ["temp.spec.partial.order", "temp.deduct.type"]
mode = "constexpr"
[cxx20]
clauses = ["temp.class.order", "temp.deduct.type"]
*/
struct X {};
template<class> struct Trait { static constexpr int n = 0; };
template<class R, class C, class... A> struct Trait<R (C::*)(A...)> { static constexpr int n = 1; };
template<class R, class C, class... A> struct Trait<R (C::*)(int, A...)> { static constexpr int n = 42; };
static_assert(Trait<int (X::*)(int, char, short)>::n == 42);
