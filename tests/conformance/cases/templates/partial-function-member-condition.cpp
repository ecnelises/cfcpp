/* cf-test
purpose = "A fixed nonthrowing specification is more specialized than a deduced exception specification."
clauses = ["temp.spec.partial.order", "temp.deduct.type"]
mode = "constexpr"
[cxx20]
clauses = ["temp.class.order", "temp.deduct.type"]
*/
struct X {};
template<class> struct Trait { static constexpr int n = 0; };
template<class T, class R, class C> struct Trait<R (C::*)(T) noexcept> { static constexpr int n = 42; };
template<class R, class C, class T, bool B> struct Trait<R (C::*)(T) noexcept(B)> { static constexpr int n = 1; };
static_assert(Trait<int (X::*)(bool) noexcept>::n == 42);
