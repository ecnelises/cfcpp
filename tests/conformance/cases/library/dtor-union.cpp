/* cf-test
purpose = "C++26 permits trivial default construction and destruction of an uninitialized union with a non-trivial variant."
clauses = ["meta.unary.prop","class.dtor","except.spec","class.default.ctor"]
mode = "constexpr"
*/
#include <type_traits>
#include <utility>
struct Member {
  Member() {}
  ~Member() {}
};
union U {
  char empty;
  Member value;
};
#if __cplusplus >= 202603L
static_assert(std::is_trivially_destructible_v<U>);
static_assert(std::is_trivially_default_constructible_v<U>);
#else
static_assert(!std::is_destructible_v<U>);
static_assert(!std::is_default_constructible_v<U>);
#endif
