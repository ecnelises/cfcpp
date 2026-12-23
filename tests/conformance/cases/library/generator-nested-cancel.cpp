/* cf-test
purpose = "Destroy an active child before the parent on early loop exit."
clauses = ["coro.generator.promise","range.elementsof"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <generator>
int n;
struct Guard {
  int v;
  ~Guard() { n = n * 10 + v; }
};
std::generator<int> f() {
  Guard a{4};
  co_yield 1;
}
std::generator<int> g() {
  Guard b{2};
  co_yield std::ranges::elements_of(f());
}
int main() {
  for (auto x : g())
    break;
  return n;
}
