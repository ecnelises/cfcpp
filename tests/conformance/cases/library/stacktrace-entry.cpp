/* cf-test
purpose = "Model a regular entry, a stable empty native handle and three-way comparison."
clauses = ["stacktrace.entry.overview", "stacktrace.entry.cons", "stacktrace.entry.obs", "stacktrace.entry.cmp", "stacktrace.entry.query"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <concepts>
#include <stacktrace>
#include <type_traits>
using E = std::stacktrace_entry;
static_assert(std::regular<E>);
static_assert(std::three_way_comparable<E, std::strong_ordering>);
constexpr E value;
static_assert(!value && value == E{} && (value <=> value) == 0);
static_assert(value.native_handle() == E{}.native_handle());
static_assert(
    std::is_same_v<decltype(value.source_line()), std::uint_least32_t>);
int main() {
  E x;
  x = value;
  return x.description().empty() && x.source_file().empty() &&
                 !x.source_line() && std::hash<E>()(x) == std::hash<E>()(value)
             ? 42
             : 1;
}
