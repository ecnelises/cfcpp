/* cf-test
purpose = "Combine and clear launch policies with bitmask operations."
clauses = ["future.syn", "futures.errors"]
mode = "run"
result = 42
hosted = true
*/
#include <future>
#include <type_traits>

static_assert(std::is_error_code_enum_v<std::future_errc>);
static_assert(!std::is_error_condition_enum_v<std::future_errc>);
static_assert((std::launch::async | std::launch::deferred) !=
              std::launch::deferred);
static_assert((std::launch::async & std::launch::deferred) == std::launch{});
static_assert((std::launch::async ^ std::launch::deferred) ==
              (std::launch::async | std::launch::deferred));
int main() {
  auto flags = std::launch::async;
  flags |= std::launch::deferred;
  flags &= ~std::launch::deferred;
  flags ^= std::launch::async;
  return flags == std::launch{} ? 42 : 0;
}
