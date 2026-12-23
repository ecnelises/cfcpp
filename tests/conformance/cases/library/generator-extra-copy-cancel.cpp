/* cf-test
purpose = "Destroy both the stored copy and original on cancellation."
clauses = ["coro.generator.promise"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <generator>
int n = 0;
struct X {
  X() {}
  X(const X &) { n += 20; }
  ~X() { n += 11; }
};
std::generator<X> f() {
  X a;
  co_yield a;
}
int main() {
  {
    auto x = f();
    x.begin();
  }
  return n;
}
