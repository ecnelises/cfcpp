/* cf-test
purpose = "The wrapper can copy a view of a target with deleted copy construction"
clauses = ["func.wrap.ref.ctor","func.wrap.ref.inv"]
mode = "run"
result = 42
years = [26]
*/
#include <functional>
struct X {
  int n;
  X(int i) : n(i) {}
  X(const X &) = delete;
  int operator()() { return n; }
};
int main() {
  X x(42);
  std::function_ref<int()> g = x;
  auto h = g;
  return h();
}
