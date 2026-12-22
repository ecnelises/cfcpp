/* cf-test
purpose = "User specializations receive the cvref copier for each operand via template parameters"
clauses = ["meta.trans.other"]
mode = "constexpr"
*/
#include <type_traits>
struct A {};
struct B {};
struct C {
  C(A);
  C(B);
};
namespace std {
template <template <class> class T, template <class> class U>
struct basic_common_reference<A, B, T, U> {
  using type = T<C>;
};
template <template <class> class T, template <class> class U>
struct basic_common_reference<B, A, T, U> {
  using type = U<C>;
};
} // namespace std
static_assert(std::is_same_v<std::common_reference_t<const A &, B>, const C &>);
