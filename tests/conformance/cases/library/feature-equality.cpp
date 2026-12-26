/* cf-test
purpose = "Reject equality proxies with only an explicit conversion to bool in constraints on the standard wrappers."
clauses = ["optional.relops", "optional.comp.with.t", "tuple.rel", "variant.relops", "expected.object.eq"]
mode = "constexpr"
years = [26]
reference_requires = {__cpp_lib_constrained_equality = 202411}
*/
#include <expected>
#include <optional>
#include <tuple>
#include <utility>
#include <variant>
static_assert(__cpp_lib_constrained_equality >= 202411L);

struct NotBoolean {
  explicit operator bool() const;
};
struct Wrong {
  NotBoolean operator==(const Wrong &) const;
  NotBoolean operator<(const Wrong &) const;
};
template <class T, class U = T>
concept CanEqual = requires(const T &x, const U &y) { x == y; };
template <class T>
concept CanOrder = requires(const T &x, const T &y) { x < y; };
static_assert(!CanEqual<std::pair<Wrong, int>>);
static_assert(!CanEqual<std::tuple<Wrong>>);
static_assert(!CanEqual<std::expected<Wrong, int>>);
static_assert(!CanEqual<std::variant<Wrong>>);
static_assert(!CanEqual<std::optional<Wrong>>);
static_assert(!CanEqual<std::optional<Wrong>, Wrong>);
static_assert(!CanOrder<std::optional<Wrong>>);
static_assert(CanEqual<std::optional<int>, long>);
static_assert(CanOrder<std::optional<int>>);
