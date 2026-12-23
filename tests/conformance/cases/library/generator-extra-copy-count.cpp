/* cf-test
purpose = "Keep exactly one stored copy of a yielded lvalue."
clauses = ["coro.generator.promise"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <generator>
int count;
struct X {
  int n;
  X(int v) : n(v) {}
  X(const X &x) : n(x.n) { ++count; }
};
std::generator<X> f() {
  X a(41);
  co_yield a;
}
int main() {
  auto g = f();
  auto i = g.begin();
  return (*i).n + count;
}
