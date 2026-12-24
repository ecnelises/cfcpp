/* cf-test
purpose = "Capture the active resumer of a suspended generator without retaining prior resume calls."
clauses = ["stacktrace.basic.cons", "coro.generator"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <generator>
#include <stacktrace>
std::stacktrace first, second;
std::generator<int> sequence() {
  first = std::stacktrace::current();
  co_yield 1;
  second = std::stacktrace::current();
  co_yield 42;
}
template <class I> void advance(I &it) { ++it; }
int main() {
  auto g = sequence();
  auto i = g.begin();
  if (*i != 1 || first.size() != 2 || first[0].description() != "sequence" ||
      first[1].description() != "main")
    return 1;
  advance(i);
  if (second.size() != 3 || second[0].description() != "sequence" ||
      second[1].description().find("advance") != 0)
    return 2;
  return *i;
}
