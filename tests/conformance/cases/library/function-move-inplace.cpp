/* cf-test
purpose = "In-place construction can hold an immovable target"
clauses = ["func.wrap.move.ctor","func.wrap.move.inv"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <functional>
struct X {
  int n;
  X(int x) : n(x) {}
  X(const X &) = delete;
  int operator()() { return n; }
};
int main() {
  std::move_only_function<int()> f(std::in_place_type<X>, 42);
  return f();
}
