/* cf-test
purpose = "A pointer operand wins over a pack inside the same nonthrowing member function."
clauses = ["temp.spec.partial.order", "temp.deduct.type"]
mode = "constexpr"
[cxx20]
clauses = ["temp.class.order", "temp.deduct.type"]
*/
struct X {};
template<class> struct Trait { static constexpr int n = 0; };
template<class T, class R, class C> struct Trait<R (C::*)(T *) const noexcept> { static constexpr int n = 42; };
template<class R, class C, class... A> struct Trait<R (C::*)(A...) const noexcept> { static constexpr int n = 1; };
static_assert(Trait<void (X::*)(int *) const noexcept>::n == 42);
