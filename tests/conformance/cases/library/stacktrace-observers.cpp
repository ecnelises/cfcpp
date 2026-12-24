/* cf-test
purpose = "Expose random access to immutable entries and throw out of range for checked access."
clauses = ["stacktrace.basic.overview", "stacktrace.basic.obs"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <concepts>
#include <stacktrace>
#include <stdexcept>
using S = std::stacktrace;
static_assert(std::random_access_iterator<S::const_iterator>);
static_assert(std::same_as<S::iterator, S::const_iterator>);
static_assert(std::same_as<decltype(std::declval<S &>()[0]),
                           const std::stacktrace_entry &>);
static_assert(noexcept(S::current()) && noexcept(S::current(1)) &&
              noexcept(S::current(2, 3)));
int main() {
  S empty;
  if (!empty.empty() || empty.begin() != empty.cend() ||
      empty.rbegin() != empty.rend())
    return 1;
  auto s = S::current();
  if (s.empty() || s.max_size() < s.size() || &s[0] != s.cbegin())
    return 2;
  try {
    s.at(s.size());
  } catch (const std::out_of_range &) {
    return 42;
  }
  return 3;
}
