/* cf-test
purpose = "Model input iteration and compare with a default sentinel."
clauses = ["re.regiter.comp", "re.tokiter.comp", "re.regiter.general", "re.tokiter.general"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <concepts>
#include <iterator>
#include <regex>
using I = std::cregex_iterator;
using T = std::cregex_token_iterator;
static_assert(std::input_iterator<I> && !std::forward_iterator<I>);
static_assert(std::input_iterator<T> && !std::forward_iterator<T>);
static_assert(std::sentinel_for<std::default_sentinel_t, I>);
static_assert(std::sentinel_for<std::default_sentinel_t, T>);
int main() {
  const char *s = "a,b";
  std::regex comma(",");
  I i(s, s + 3, comma);
  T t(s, s + 3, comma, -1);
  if (i == std::default_sentinel || *t != "a")
    return 1;
  if (!(++i == std::default_sentinel) || *++t != "b")
    return 2;
  return std::default_sentinel == ++t ? 42 : 3;
}
