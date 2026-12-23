/* cf-test
purpose = "Yield an immovable temporary without requiring its copy operation."
clauses = ["coro.generator.promise"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <generator>
struct M {
  int n;
  M(int v) : n(v) {}
  M(const M &) = delete;
  M(M &&) = delete;
};
std::generator<M> f() { co_yield M(42); }
int main() {
  auto g = f();
  auto i = g.begin();
  return (*i).n;
}
