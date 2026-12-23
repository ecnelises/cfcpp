/* cf-test
purpose = "Read a generator element repeatedly without advancing the coroutine."
clauses = ["range.cache.latest.iterator","coro.generator"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
#include <type_traits>
#include <generator>
std::generator<int> g() {
  co_yield 20;
  co_yield 22;
}
int main() {
  auto v = g() | std::views::cache_latest;
  auto i = v.begin();
  int n = *i;
  if (*i != 20)
    return 1;
  ++i;
  return n + *i;
}
