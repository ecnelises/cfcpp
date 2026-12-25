/* cf-test
purpose = "Ordering data member patterns also compares the pointed-to member type."
clauses = ["temp.spec.partial.order", "temp.deduct.type"]
mode = "constexpr"
[cxx20]
clauses = ["temp.class.order", "temp.deduct.type"]
*/
struct X {};
template<class> struct Trait { static constexpr int n = 0; };
template<class R, class C> struct Trait<R C::*> { static constexpr int n = 1; };
template<class R, class C> struct Trait<R * C::*> { static constexpr int n = 42; };
static_assert(Trait<int * X::*>::n == 42);
