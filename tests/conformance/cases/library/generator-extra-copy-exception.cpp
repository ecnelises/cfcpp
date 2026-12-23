/* cf-test
purpose = "Propagate an exception while copying the yielded element."
clauses = ["coro.generator.promise"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <generator>
struct X {
  X() {}
  X(const X &) { throw 42; }
};
std::generator<X> f() {
  X a;
  co_yield a;
}
int main() {
  auto x = f();
  try {
    x.begin();
  } catch (int n) {
    return n;
  }
  return 1;
}
