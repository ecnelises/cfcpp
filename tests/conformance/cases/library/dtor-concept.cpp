/* cf-test
purpose = "The destructible concept requires a nonthrowing destructor."
clauses = ["meta.unary.prop","concept.destructible"]
mode = "constexpr"
*/
#include <concepts>
struct T {
  ~T() noexcept(false) {}
};
static_assert(std::is_destructible_v<T>);
static_assert(!std::destructible<T>);
static_assert(!std::constructible_from<T>);
static_assert(std::destructible<T &>);
