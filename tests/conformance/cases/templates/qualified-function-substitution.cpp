/* cf-test
purpose = "Reject ordinary pointers and references to cv or ref qualified functions during substitution"
clauses = ["dcl.fct", "dcl.ptr", "dcl.ref", "temp.deduct.type"]
mode = "constexpr"
*/
struct C;
template <class T> using Ref = T &;
template <class T> using Ptr = T *;
template <class T> using Member = T C::*;
template <class T>
concept HasRef = requires { typename Ref<T>; };
template <class T>
concept HasPtr = requires { typename Ptr<T>; };
template <class T>
concept HasMember = requires { typename Member<T>; };
using F = int(double) noexcept;
using G = int(double) const volatile;
using H = int(double) &&;
static_assert(HasRef<F> && HasPtr<F> && HasMember<F>);
static_assert(!HasRef<G> && !HasPtr<G> && HasMember<G>);
static_assert(!HasRef<H> && !HasPtr<H> && HasMember<H>);
