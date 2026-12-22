/* cf-test
purpose = "A potentially throwing base determines the implicit exception specification through two derived classes."
clauses = ["meta.unary.prop","class.dtor","except.spec"]
mode = "constexpr"
*/
#include <type_traits>
#include <utility>
struct Base {
  ~Base() noexcept(false) {}
};
struct Middle : Base {
  ~Middle() = default;
};
struct Final : Middle {
  ~Final() {}
};
static_assert(std::is_destructible_v<Final>);
static_assert(!std::is_nothrow_destructible_v<Middle>);
static_assert(!std::is_nothrow_destructible_v<Final>);
static_assert(!noexcept(std::declval<Final &>().~Final()));
