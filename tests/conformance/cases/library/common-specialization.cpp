/* cf-test
purpose = "A pair of user specializations applies after decay and as common_reference fallback"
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
template <> struct common_type<A, B> {
  using type = C;
};
template <> struct common_type<B, A> {
  using type = C;
};
} // namespace std
static_assert(std::is_same_v<std::common_type_t<const A &, B>, C>);
static_assert(std::is_same_v<std::common_reference_t<A, B>, C>);
